# Build volatile 5-core ARC HS38 ZNS NVMe + N48R QLC/SLC NAND firmware

REPO_ROOT := $(CURDIR)
BUILD_DIR := build
FW_DIR    := firmware

# Auto-detect Synopsys ARC GNU elf32 toolchain prefix (override with ARC_PREFIX=...)
ifeq ($(ARC_PREFIX),)
  ifneq ($(wildcard $(REPO_ROOT)/tools/arc/bin/arc-elf32-gcc),)
    ARC_PREFIX := $(REPO_ROOT)/tools/arc/bin/arc-elf32-
  else
    ARC_PREFIX := arc-elf32-
  endif
endif

CC      := $(ARC_PREFIX)gcc
OBJCOPY := $(ARC_PREFIX)objcopy
SIZE    := $(ARC_PREFIX)size
NM      := $(ARC_PREFIX)nm

CFLAGS := -mcpu=archs -mno-ll64 -mno-unaligned-access -Os -ffreestanding -fno-builtin -fno-pic -Wall -Wextra
LDFLAGS := -T $(FW_DIR)/zns_stage1.ld -nostdlib

ELF     := $(BUILD_DIR)/zns_stage1.elf
BIN     := $(BUILD_DIR)/zns_stage1.bin
HS3_ELF := $(BUILD_DIR)/zns_hs3.elf
HS3_BIN := $(BUILD_DIR)/zns_hs3.bin
HS2_ELF := $(BUILD_DIR)/zns_hs2.elf
HS2_BIN := $(BUILD_DIR)/zns_hs2.bin
EM1_ELF := $(BUILD_DIR)/zns_em1.elf
EM1_BIN := $(BUILD_DIR)/zns_em1.bin
HS1_ELF := $(BUILD_DIR)/zns_hs1.elf
HS1_BIN := $(BUILD_DIR)/zns_hs1.bin

TOOLCHAIN_URL := https://github.com/foss-for-mips-arc-processors/toolchain/releases/download/arc-2026.09-release/arc_gnu_2026.09_prebuilt_elf32_le_linux_install.tar.xz

.PHONY: all clean check symbols test-build install-toolchain

all: $(BIN) $(HS3_BIN) $(HS2_BIN) $(EM1_BIN) $(HS1_BIN)
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(ELF): $(FW_DIR)/zns_stage1.S $(FW_DIR)/zns_stage1.c $(FW_DIR)/zns_stage1.ld | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) $(FW_DIR)/zns_stage1.S $(FW_DIR)/zns_stage1.c -o $@
	$(SIZE) $@

$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@
	ls -lh $@

$(HS3_ELF): $(FW_DIR)/zns_hs3.c $(FW_DIR)/zns_hs3.ld | $(BUILD_DIR)
	$(CC) $(CFLAGS) -T $(FW_DIR)/zns_hs3.ld -nostdlib $(FW_DIR)/zns_hs3.c -o $@
	$(SIZE) $@

$(HS3_BIN): $(HS3_ELF)
	$(OBJCOPY) -O binary $< $@
	ls -lh $@

$(HS2_ELF): $(FW_DIR)/zns_hs2.c $(FW_DIR)/zns_hs2.ld | $(BUILD_DIR)
	$(CC) $(CFLAGS) -T $(FW_DIR)/zns_hs2.ld -nostdlib $(FW_DIR)/zns_hs2.c -o $@
	$(SIZE) $@

$(HS2_BIN): $(HS2_ELF)
	$(OBJCOPY) -O binary $< $@
	ls -lh $@

$(EM1_ELF): $(FW_DIR)/zns_em1.c $(FW_DIR)/zns_em1.ld | $(BUILD_DIR)
	$(CC) $(CFLAGS) -T $(FW_DIR)/zns_em1.ld -nostdlib $(FW_DIR)/zns_em1.c -o $@
	$(SIZE) $@

$(EM1_BIN): $(EM1_ELF)
	$(OBJCOPY) -O binary $< $@
	ls -lh $@

$(HS1_ELF): $(FW_DIR)/zns_hs1.c $(FW_DIR)/zns_hs1.ld | $(BUILD_DIR)
	$(CC) $(CFLAGS) -T $(FW_DIR)/zns_hs1.ld -nostdlib $(FW_DIR)/zns_hs1.c -o $@
	$(SIZE) $@

$(HS1_BIN): $(HS1_ELF)
	$(OBJCOPY) -O binary $< $@
	ls -lh $@

symbols: $(ELF)
	$(NM) -n $(ELF) | grep -E '_post_cqe_hook|_post_cqe_dw1_hook|_get_log_page_lookup|_init_hw_ns1_entry|_poll_rings_entry|_unhook_entry|_aux_kick_entry|zns_io_dispatch|zns_q2_io_handler|zns_ipc294_|_text_end|__bss_'

test-build: tests/zns_qual.c | $(BUILD_DIR)
	gcc -O3 -Wall -Wextra -Werror -pthread tests/zns_qual.c -o $(BUILD_DIR)/zns_qual

check: $(BIN) $(HS3_BIN) $(HS2_BIN) $(EM1_BIN) $(HS1_BIN) test-build symbols
	python3 -m py_compile scripts/load_zns_stage1.py tests/test_conformance.py tests/test_spor.py tests/run_suite.py
	python3 -c 'import sys; sys.path.insert(0, "scripts"); import load_zns_stage1 as L; syms = L.load_elf_symbols("$(ELF)"); req = ("_post_cqe_hook", "_post_cqe_dw1_hook", "_init_hw_ns1_entry", "_get_log_page_lookup", "_poll_rings_entry", "_unhook_entry", "_aux_kick_entry", "zns_q2_io_handler", "zns_ipc294_set_msg", "zns_ipc294_signal", "_text_end", "__bss_start", "__bss_end"); code = open("$(BIN)", "rb").read(); pad = len(code) + ((4 - len(code) % 4) % 4); assert pad == syms["_text_end"] - L.CODE_BASE <= L.HS0_ARENA_SIZE, (pad, syms["_text_end"] - L.CODE_BASE); assert 0x1006A000 <= syms["__bss_start"] <= syms["__bss_end"] <= 0x10070000, (hex(syms["__bss_start"]), hex(syms["__bss_end"])); hs3 = open("$(HS3_BIN)", "rb").read(); hs2 = open("$(HS2_BIN)", "rb").read(); em1 = open("$(EM1_BIN)", "rb").read(); hs1 = open("$(HS1_BIN)", "rb").read(); assert 0 < len(hs3) <= L.HS3_ARENA_SIZE and 0 < len(hs2) <= L.HS2_ARENA_SIZE and 0 < len(em1) <= L.EM1_ARENA_SIZE and 0 < len(hs1) <= L.HS1_ARENA_SIZE, (len(hs3), len(hs2), len(em1), len(hs1)); print("Verified 5-core SRAM+DRAM layout:", {s: hex(syms[s]) for s in req}, "hs3:", len(hs3), "hs2:", len(hs2), "em1:", len(em1), "hs1:", len(hs1))'

install-toolchain:
	@echo "Downloading Synopsys ARC GNU elf32 (little-endian Linux x86_64) toolchain..."
	mkdir -p tools/arc
	curl -fL "$(TOOLCHAIN_URL)" | tar -xJ --strip-components=1 -C tools/arc
	./tools/arc/bin/arc-elf32-gcc --version | head -n 2

clean:
	rm -rf $(BUILD_DIR)
