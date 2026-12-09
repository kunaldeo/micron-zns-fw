/*
 * zns_qual.c — High-entropy NVMe ZNS data-integrity, boundary, Zone Append,
 *              concurrent R/W, full-zone-close, and read-disturb verifier.
 *
 * Build: gcc -O3 -Wall -Wextra -Werror -pthread tests/zns_qual.c -o build/zns_qual
 */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <linux/aio_abi.h>
#include <linux/nvme_ioctl.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

#define LBA_SIZE       4096ULL
#define ZONE_SHIFT     22u
#define ZONE_LBAS      (1u << ZONE_SHIFT)   /* 4,194,304 LBAs = 16 GiB */
#define ZONE_SWLS      (ZONE_LBAS >> 6)     /* 65,536 x 256 KiB super-WLs */
#define SWL_LBAS       64u
#define SWL_BYTES      (SWL_LBAS * LBA_SIZE)
#define FINE_LAG_SWLS  512u

static int sys_io_setup(unsigned nr, aio_context_t *ctx) { return (int)syscall(__NR_io_setup, nr, ctx); }
static int sys_io_destroy(aio_context_t ctx) { return (int)syscall(__NR_io_destroy, ctx); }
static int sys_io_submit(aio_context_t ctx, long nr, struct iocb **iocbpp) { return (int)syscall(__NR_io_submit, ctx, nr, iocbpp); }
static int sys_io_getevents(aio_context_t ctx, long min_nr, long nr, struct io_event *ev, struct timespec *to) {
    return (int)syscall(__NR_io_getevents, ctx, min_nr, nr, ev, to);
}

static inline uint64_t splitmix64(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

static void fill_lbas(uint64_t *buf, uint64_t base_lba, uint32_t n_lbas, uint64_t salt) {
    for (uint32_t i = 0; i < n_lbas; i++) {
        uint64_t lba = base_lba + i;
        uint64_t s = splitmix64(lba ^ salt);
        uint64_t *p = buf + (size_t)i * 512;
        for (uint32_t w = 0; w < 512; w += 4) {
            s ^= s >> 12; s ^= s << 25; s ^= s >> 27;
            uint64_t v = s * 0x2545F4914F6CDD1DULL;
            p[w]     = v;
            p[w + 1] = v ^ 0x5555555555555555ULL;
            p[w + 2] = v + w;
            p[w + 3] = ~v;
        }
        p[0]   = lba ^ salt;
        p[511] = ~(lba ^ salt);
    }
}

static double now_sec(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

static int verify_zone_range(int fd, uint32_t z, uint32_t swl_start, uint32_t swl_end,
                             uint64_t salt, uint32_t *out_uecc, uint32_t *out_mis) {
    uint64_t *rbuf = NULL, *ebuf = NULL;
    if (posix_memalign((void **)&rbuf, 4096, 16 * SWL_BYTES) != 0 ||
        posix_memalign((void **)&ebuf, 4096, SWL_BYTES) != 0) {
        free(rbuf); free(ebuf);
        return -ENOMEM;
    }
    uint64_t zslba = (uint64_t)z << ZONE_SHIFT;
    uint32_t uecc = 0, mis = 0;
    for (uint32_t s = swl_start; s < swl_end; ) {
        uint32_t cnt = (swl_end - s >= 16u) ? 16u : (swl_end - s);
        size_t len = (size_t)cnt * SWL_BYTES;
        uint64_t lba0 = zslba + ((uint64_t)s << 6);
        ssize_t n = pread(fd, rbuf, len, (off_t)(lba0 * LBA_SIZE));
        if (n == (ssize_t)len) {
            int bad = 0;
            for (uint32_t i = 0; i < cnt * SWL_LBAS; i++) {
                uint64_t tag = (lba0 + i) ^ salt;
                if (rbuf[(size_t)i * 512] != tag || rbuf[(size_t)i * 512 + 511] != ~tag) {
                    bad = 1;
                    break;
                }
            }
            if (!bad) { s += cnt; continue; }
        }
        for (uint32_t k = 0; k < cnt; k++) {
            uint32_t swl = s + k;
            uint64_t slba = zslba + ((uint64_t)swl << 6);
            ssize_t m = pread(fd, rbuf, SWL_BYTES, (off_t)(slba * LBA_SIZE));
            if (m != (ssize_t)SWL_BYTES) {
                uecc++;
                if (uecc <= 8) {
                    char grid[64];
                    char *gp = grid;
                    for (int p = 0; p < 4; p++) {
                        gp += sprintf(gp, "p%d:", p);
                        for (int sp = 0; sp < 4; sp++) {
                            uint64_t plba = slba + (uint64_t)(p * 16 + sp * 4);
                            ssize_t pm = pread(fd, rbuf, 16384, (off_t)(plba * LBA_SIZE));
                            *gp++ = (pm == 16384) ? '.' : 'E';
                        }
                        *gp++ = ' ';
                    }
                    *gp = '\0';
                    fprintf(stderr, "  [FAIL] UECC Z%u swl=%u (wl=%u dig=%u) | %s\n",
                            z, swl, swl / 96u, swl % 96u, grid);
                }
            } else {
                fill_lbas(ebuf, slba, SWL_LBAS, salt);
                if (memcmp(rbuf, ebuf, SWL_BYTES) != 0) {
                    mis++;
                    if (mis <= 8) {
                        for (uint32_t i = 0; i < SWL_LBAS; i++) {
                            if (memcmp(rbuf + (size_t)i * 512, ebuf + (size_t)i * 512, LBA_SIZE) != 0) {
                                uint64_t exp = slba + i;
                                uint64_t got = rbuf[(size_t)i * 512] ^ salt;
                                fprintf(stderr, "  [FAIL] MISMATCH Z%u swl=%u off=%2u: exp=%llu got=%llu (delta=%lld)\n",
                                        z, swl, i, (unsigned long long)exp, (unsigned long long)got,
                                        (long long)(exp - got));
                                break;
                            }
                        }
                    }
                }
            }
        }
        s += cnt;
    }
    free(rbuf);
    free(ebuf);
    *out_uecc = uecc;
    *out_mis  = mis;
    return (uecc || mis) ? 1 : 0;
}

static int nvme_zone_append(int fd, uint32_t nsid, uint64_t zslba, void *buf,
                            uint32_t nlb, int fua, uint64_t *out_lba) {
    struct nvme_passthru_cmd64 cmd;
    memset(&cmd, 0, sizeof(cmd));
    cmd.opcode     = 0x7Du; /* NVMe ZNS Zone Append */
    cmd.nsid       = nsid;
    cmd.addr       = (uint64_t)(uintptr_t)buf;
    cmd.data_len   = nlb * (uint32_t)LBA_SIZE;
    cmd.cdw10      = (uint32_t)(zslba & 0xFFFFFFFFULL);
    cmd.cdw11      = (uint32_t)(zslba >> 32);
    cmd.cdw12      = (nlb - 1u) | (fua ? (1u << 30) : 0u);
    cmd.timeout_ms = 30000u;
    int rc = ioctl(fd, NVME_IOCTL_IO64_CMD, &cmd);
    if (rc != 0) return rc;
    *out_lba = cmd.result;
    return 0;
}

struct rwmix_reader_arg {
    const char *dev;
    uint32_t zone;
    uint64_t salt;
    volatile uint32_t *safe_swls;
    volatile int *stop;
    uint64_t reads_ok;
    uint64_t reads_err;
};

static void *rwmix_reader_fn(void *p) {
    struct rwmix_reader_arg *a = (struct rwmix_reader_arg *)p;
    int rfd = open(a->dev, O_RDONLY | O_DIRECT);
    if (rfd < 0) { a->reads_err = 1; return NULL; }
    uint64_t *rbuf = NULL, *ebuf = NULL;
    if (posix_memalign((void **)&rbuf, 4096, SWL_BYTES) != 0 ||
        posix_memalign((void **)&ebuf, 4096, SWL_BYTES) != 0) {
        free(rbuf); free(ebuf); close(rfd); a->reads_err = 1; return NULL;
    }
    uint64_t zslba = (uint64_t)a->zone << ZONE_SHIFT;
    uint64_t rng = 0xCAFEBABE12345678ULL ^ ((uint64_t)a->zone << 16);
    while (!*a->stop) {
        uint32_t lim = *a->safe_swls;
        if (lim < 64u) { usleep(2000); continue; }
        rng = splitmix64(rng);
        uint32_t swl = (uint32_t)(rng % lim);
        uint32_t off = (uint32_t)((rng >> 20) & 60u); /* 4-LBA aligned inside SWL */
        uint32_t nlb = 4u << ((rng >> 28) & 3u);      /* 4, 8, 16, or 32 LBAs */
        if (off + nlb > 64u) nlb = 64u - off;
        uint64_t lba = zslba + ((uint64_t)swl << 6) + off;
        ssize_t n = pread(rfd, rbuf, (size_t)nlb * LBA_SIZE, (off_t)(lba * LBA_SIZE));
        if (n != (ssize_t)((size_t)nlb * LBA_SIZE)) {
            a->reads_err++;
            fprintf(stderr, "  [FAIL] rwmix concurrent read UECC @ Z%u swl=%u off=%u nlb=%u\n",
                    a->zone, swl, off, nlb);
            break;
        }
        fill_lbas(ebuf, lba, nlb, a->salt);
        if (memcmp(rbuf, ebuf, (size_t)nlb * LBA_SIZE) != 0) {
            a->reads_err++;
            fprintf(stderr, "  [FAIL] rwmix concurrent read MISMATCH @ Z%u swl=%u off=%u nlb=%u\n",
                    a->zone, swl, off, nlb);
            break;
        }
        a->reads_ok++;
    }
    free(rbuf);
    free(ebuf);
    close(rfd);
    return NULL;
}

static int run_aio_write_verify(const char *dev, uint32_t z, uint32_t n_swls,
                                const char *mode, int qd, uint32_t fsync_every,
                                uint64_t salt, int verify_only, int skip_verify) {
    int fd = open(dev, O_RDWR | O_DIRECT);
    if (fd < 0) { perror("open"); return 2; }
    uint64_t zslba   = (uint64_t)z << ZONE_SHIFT;
    uint64_t end_lba = zslba + ((uint64_t)n_swls << 6);

    if (!verify_only) {
        int is_mixed  = (strcmp(mode, "mixed") == 0 || strcmp(mode, "rwmix") == 0);
        int is_clip64 = (strcmp(mode, "clip64") == 0);
        int is_rwmix  = (strcmp(mode, "rwmix") == 0);
        if (qd < 1) qd = 1;
        if (qd > 32) qd = 32;

        volatile uint32_t safe_swls = 0;
        volatile int stop_reader = 0;
        struct rwmix_reader_arg rarg = { dev, z, salt, &safe_swls, &stop_reader, 0, 0 };
        pthread_t rth;
        if (is_rwmix) pthread_create(&rth, NULL, rwmix_reader_fn, &rarg);

        aio_context_t ctx = 0;
        if (sys_io_setup(64, &ctx) < 0) { perror("io_setup"); close(fd); return 2; }
        uint64_t *bufs[32];
        struct iocb cbs[32];
        for (int i = 0; i < qd; i++) {
            if (posix_memalign((void **)&bufs[i], 4096, 128 * 1024) != 0) return 2;
        }
        uint32_t free_bm = (qd == 32) ? 0xFFFFFFFFu : ((1u << qd) - 1u);
        int in_flight = 0, wr_err = 0;
        uint64_t cur = zslba;
        uint64_t rng = 0x123456789ABCDEFULL ^ ((uint64_t)z << 32) ^ salt;
        static const uint32_t sizes[16] = { 1, 2, 3, 4, 5, 7, 8, 12, 16, 19, 24, 29, 32, 32, 32, 32 };
        uint32_t ops = 0;
        double t0 = now_sec();

        while ((cur < end_lba && !wr_err) || in_flight > 0) {
            while (cur < end_lba && !wr_err && free_bm != 0u) {
                int s = __builtin_ctz(free_bm);
                uint32_t nlb = 32u;
                if (is_mixed || is_clip64) {
                    rng = splitmix64(rng);
                    nlb = sizes[rng & 15u];
                    if (is_clip64) {
                        uint32_t off = (uint32_t)(cur & 63ULL);
                        if (off + nlb > 64u) nlb = 64u - off;
                    }
                }
                if (cur + nlb > end_lba) nlb = (uint32_t)(end_lba - cur);
                fill_lbas(bufs[s], cur, nlb, salt);
                memset(&cbs[s], 0, sizeof(cbs[s]));
                cbs[s].aio_fildes     = (uint32_t)fd;
                cbs[s].aio_lio_opcode = IOCB_CMD_PWRITE;
                cbs[s].aio_buf        = (uint64_t)(uintptr_t)bufs[s];
                cbs[s].aio_nbytes     = (uint64_t)nlb * LBA_SIZE;
                cbs[s].aio_offset     = (int64_t)(cur * LBA_SIZE);
                cbs[s].aio_data       = (uint64_t)s;
                struct iocb *p = &cbs[s];
                if (sys_io_submit(ctx, 1, &p) != 1) { perror("io_submit"); wr_err = 1; break; }
                free_bm &= ~(1u << s);
                in_flight++;
                cur += nlb;
                ops++;
                if (fsync_every && (ops % fsync_every) == 0u) break;
            }
            if (in_flight > 0) {
                struct io_event evs[32];
                int min_nr = (fsync_every && (ops % fsync_every) == 0u) ? in_flight : 1;
                int n = sys_io_getevents(ctx, min_nr, in_flight, evs, NULL);
                if (n < 0) { perror("io_getevents"); wr_err = 1; break; }
                for (int i = 0; i < n; i++) {
                    int s = (int)evs[i].data;
                    if (evs[i].res < 0 || (uint64_t)evs[i].res != cbs[s].aio_nbytes) {
                        fprintf(stderr, "  [FAIL] AIO write err slot=%d res=%lld want=%llu\n",
                                s, (long long)evs[i].res, (unsigned long long)cbs[s].aio_nbytes);
                        wr_err = 1;
                    }
                    free_bm |= (1u << s);
                    in_flight--;
                }
                uint32_t done_swl = (uint32_t)((cur - zslba) >> 6);
                if (done_swl > FINE_LAG_SWLS) safe_swls = done_swl - FINE_LAG_SWLS;
                if (fsync_every && in_flight == 0 && (ops % fsync_every) == 0u && !wr_err) {
                    if (fsync(fd) != 0) { perror("fsync"); wr_err = 1; }
                }
            }
        }
        if (!wr_err && fsync(fd) != 0) { perror("fsync final"); wr_err = 1; }
        double dt = now_sec() - t0;
        if (is_rwmix) {
            stop_reader = 1;
            pthread_join(rth, NULL);
        }
        sys_io_destroy(ctx);
        for (int i = 0; i < qd; i++) free(bufs[i]);

        double mib = (double)n_swls * 256.0 / 1024.0;
        printf("[%s] WRITE Z%u qd=%d (%u SWLs = %.2f MiB, %u ops) in %.2fs (%.1f MiB/s) wr_err=%d",
               mode, z, qd, n_swls, mib, ops, dt, mib / dt, wr_err);
        if (is_rwmix) printf(" | conc_reads=%llu err=%llu", (unsigned long long)rarg.reads_ok, (unsigned long long)rarg.reads_err);
        printf("\n");
        fflush(stdout);
        if (wr_err || (is_rwmix && rarg.reads_err)) { close(fd); return 1; }
    }

    if (skip_verify) { close(fd); return 0; }

    uint32_t scan_end = (n_swls == ZONE_SWLS) ? ZONE_SWLS :
                        ((n_swls > FINE_LAG_SWLS) ? (n_swls - FINE_LAG_SWLS) : n_swls);
    uint32_t uecc = 0, mis = 0;
    double vt0 = now_sec();
    int vrc = verify_zone_range(fd, z, 0u, scan_end, salt, &uecc, &mis);
    double vdt = now_sec() - vt0;
    double vmib = (double)scan_end * 256.0 / 1024.0;
    printf("[%s] VERIFY Z%u (0..%u SWLs = %.2f MiB) in %.2fs (%.1f MiB/s): uecc=%u silent_mismatch=%u\n",
           mode, z, scan_end, vmib, vdt, vmib / vdt, uecc, mis);
    fflush(stdout);
    close(fd);
    return vrc;
}

static int run_append_verify(const char *dev, uint32_t z, uint32_t n_swls, uint64_t salt) {
    int fd = open(dev, O_RDWR | O_DIRECT);
    if (fd < 0) { perror("open"); return 2; }
    uint64_t *buf = NULL;
    if (posix_memalign((void **)&buf, 4096, 128 * 1024) != 0) { close(fd); return 2; }
    uint64_t zslba = (uint64_t)z << ZONE_SHIFT;
    uint64_t end_lba = zslba + ((uint64_t)n_swls << 6);
    uint64_t cur = zslba;
    uint64_t rng = 0x55AA12349876FEDCULL ^ ((uint64_t)z << 24) ^ salt;
    static const uint32_t sizes[8] = { 1, 2, 4, 7, 13, 16, 29, 32 };
    uint32_t ops = 0, fua_ops = 0;
    double t0 = now_sec();
    while (cur < end_lba) {
        rng = splitmix64(rng);
        uint32_t nlb = sizes[rng & 7u];
        if (cur + nlb > end_lba) nlb = (uint32_t)(end_lba - cur);
        int fua = ((ops & 63u) == 63u) ? 1 : 0;
        fill_lbas(buf, cur, nlb, salt);
        uint64_t got_lba = 0;
        int rc = nvme_zone_append(fd, 1u, zslba, buf, nlb, fua, &got_lba);
        if (rc != 0) {
            fprintf(stderr, "  [FAIL] Zone Append err rc=0x%x @ Z%u exp_lba=%llu nlb=%u fua=%d\n",
                    rc, z, (unsigned long long)cur, nlb, fua);
            free(buf); close(fd); return 1;
        }
        if (got_lba != cur) {
            fprintf(stderr, "  [FAIL] Zone Append 64-bit CQE SLBA mismatch: got=%llu exp=%llu (Z%u)\n",
                    (unsigned long long)got_lba, (unsigned long long)cur, z);
            free(buf); close(fd); return 1;
        }
        cur += nlb;
        ops++;
        if (fua) fua_ops++;
    }
    if (fsync(fd) != 0) { perror("fsync"); free(buf); close(fd); return 1; }
    double dt = now_sec() - t0;
    free(buf);
    printf("[append] APPEND Z%u (%u SWLs, %u ops, %u FUA, 64-bit SLBA base=0x%llx) in %.2fs\n",
           z, n_swls, ops, fua_ops, (unsigned long long)zslba, dt);

    uint32_t uecc = 0, mis = 0;
    int vrc = verify_zone_range(fd, z, 0u, n_swls, salt, &uecc, &mis);
    printf("[append] VERIFY Z%u (0..%u SWLs): uecc=%u silent_mismatch=%u\n", z, n_swls, uecc, mis);
    close(fd);
    return vrc;
}

static int run_read_disturb(const char *dev, uint32_t z, uint32_t iters, uint64_t salt) {
    /* Write 960 SWLs (10 WLs across all 96 dies -> first 6 WLs fully Fined!),
     * hammer WL 2 on die 0 (swl=192) `iters` times, then verify WLs 0..5 across die 0..7. */
    uint32_t n_swls = 960u;
    if (run_aio_write_verify(dev, z, n_swls, "aligned", 16, 0, salt, 0, 1) != 0) return 1;
    int fd = open(dev, O_RDONLY | O_DIRECT);
    if (fd < 0) { perror("open"); return 2; }
    uint64_t *rbuf = NULL;
    if (posix_memalign((void **)&rbuf, 4096, SWL_BYTES) != 0) { close(fd); return 2; }
    uint64_t zslba = (uint64_t)z << ZONE_SHIFT;
    uint64_t target_off = (zslba + (192ULL << 6)) * LBA_SIZE;
    double t0 = now_sec();
    for (uint32_t i = 0; i < iters; i++) {
        if (pread(fd, rbuf, SWL_BYTES, (off_t)target_off) != (ssize_t)SWL_BYTES) {
            fprintf(stderr, "  [FAIL] read-disturb hammer error at iter %u\n", i);
            free(rbuf); close(fd); return 1;
        }
    }
    double dt = now_sec() - t0;
    free(rbuf);
    uint32_t uecc = 0, mis = 0;
    int vrc = verify_zone_range(fd, z, 0u, 480u, salt, &uecc, &mis);
    printf("[disturb] Z%u hammered swl=192 x %u in %.2fs -> neighbor verify (0..480 SWLs): uecc=%u silent_mismatch=%u\n",
           z, iters, dt, uecc, mis);
    close(fd);
    return vrc;
}

static void usage(const char *prog) {
    fprintf(stderr,
            "Usage: %s --dev /dev/nvme1n1 --zone Z --mode <aligned|mixed|clip64|append|rwmix|disturb>\n"
            "          [--swls N] [--qd Q] [--fsync-every N] [--salt HEX] [--verify-only] [--no-verify] [--iters N]\n",
            prog);
}

int main(int argc, char **argv) {
    const char *dev = NULL;
    const char *mode = "mixed";
    uint32_t zone = 0, n_swls = 2048u, fsync_every = 0u, iters = 20000u;
    int qd = 16, verify_only = 0, skip_verify = 0, have_zone = 0;
    uint64_t salt = 0xA5A55A5A13579BDFULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--dev") == 0 && i + 1 < argc) dev = argv[++i];
        else if (strcmp(argv[i], "--zone") == 0 && i + 1 < argc) { zone = (uint32_t)strtoul(argv[++i], NULL, 0); have_zone = 1; }
        else if (strcmp(argv[i], "--mode") == 0 && i + 1 < argc) mode = argv[++i];
        else if (strcmp(argv[i], "--swls") == 0 && i + 1 < argc) n_swls = (uint32_t)strtoul(argv[++i], NULL, 0);
        else if (strcmp(argv[i], "--qd") == 0 && i + 1 < argc) qd = atoi(argv[++i]);
        else if (strcmp(argv[i], "--fsync-every") == 0 && i + 1 < argc) fsync_every = (uint32_t)strtoul(argv[++i], NULL, 0);
        else if (strcmp(argv[i], "--salt") == 0 && i + 1 < argc) salt = strtoull(argv[++i], NULL, 0);
        else if (strcmp(argv[i], "--iters") == 0 && i + 1 < argc) iters = (uint32_t)strtoul(argv[++i], NULL, 0);
        else if (strcmp(argv[i], "--verify-only") == 0) verify_only = 1;
        else if (strcmp(argv[i], "--no-verify") == 0) skip_verify = 1;
        else { usage(argv[0]); return 2; }
    }
    if (!dev || !have_zone || n_swls == 0 || n_swls > ZONE_SWLS) { usage(argv[0]); return 2; }

    if (strcmp(mode, "append") == 0) return run_append_verify(dev, zone, n_swls, salt);
    if (strcmp(mode, "disturb") == 0) return run_read_disturb(dev, zone, iters, salt);
    if (strcmp(mode, "aligned") == 0 || strcmp(mode, "mixed") == 0 ||
        strcmp(mode, "clip64") == 0 || strcmp(mode, "rwmix") == 0) {
        return run_aio_write_verify(dev, zone, n_swls, mode, qd, fsync_every, salt, verify_only, skip_verify);
    }
    usage(argv[0]);
    return 2;
}
