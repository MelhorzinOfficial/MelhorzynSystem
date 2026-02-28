#!/bin/bash
# ============================================================================
# MelhorzynSystem - Setup & Build Script for WSL
# Installs dependencies, compiles the kernel, and runs in QEMU
# ============================================================================

set -e

CYAN='\033[0;36m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
RED='\033[0;31m'
NC='\033[0m'
BOLD='\033[1m'

echo ""
echo -e "${CYAN}  ╔═══════════════════════════════════════════════════╗${NC}"
echo -e "${CYAN}  ║     MelhorzynSystem - Setup & Build               ║${NC}"
echo -e "${CYAN}  ╚═══════════════════════════════════════════════════╝${NC}"
echo ""

# ---- Step 1: Install dependencies ----
echo -e "${YELLOW}[1/4] Installing dependencies...${NC}"

sudo apt-get update -qq
sudo apt-get install -y -qq \
    build-essential \
    nasm \
    gcc-multilib \
    qemu-system-x86 \
    grub-pc-bin \
    grub-common \
    xorriso \
    mtools \
    2>/dev/null

echo -e "${GREEN}  ✓ Dependencies installed${NC}"

# ---- Step 2: Build ----
echo ""
echo -e "${YELLOW}[2/4] Building MelhorzynSystem...${NC}"

# Get the Windows path and convert to WSL path
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
cd "$SCRIPT_DIR"

make clean 2>/dev/null || true
make all

echo -e "${GREEN}  ✓ Kernel compiled${NC}"

# ---- Step 3: Create ISO ----
echo ""
echo -e "${YELLOW}[3/4] Creating bootable ISO...${NC}"

make iso 2>/dev/null && {
    echo -e "${GREEN}  ✓ ISO created: build/melhorzynsystem.iso${NC}"
} || {
    echo -e "${YELLOW}  ⚠ ISO creation skipped (grub-mkrescue not available)${NC}"
    echo -e "${CYAN}  Will use direct kernel boot instead${NC}"
}

# ---- Step 4: Run ----
echo ""
echo -e "${YELLOW}[4/4] Ready to run!${NC}"
echo ""
echo -e "${CYAN}  ═══════════════════════════════════════════════════${NC}"
echo -e "${BOLD}  Choose how to run:${NC}"
echo ""
echo -e "  ${GREEN}1)${NC} QEMU (direct kernel boot - recommended):"
echo -e "     ${CYAN}make run${NC}"
echo ""
echo -e "  ${GREEN}2)${NC} QEMU with ISO (like a real CD):"
echo -e "     ${CYAN}make run-iso${NC}"
echo ""
echo -e "  ${GREEN}3)${NC} VirtualBox/VMware (use the ISO file):"
echo -e "     ${CYAN}build/melhorzynsystem.iso${NC}"
echo ""
echo -e "  ${GREEN}4)${NC} Debug with GDB:"
echo -e "     ${CYAN}make debug${NC}"
echo -e "${CYAN}  ═══════════════════════════════════════════════════${NC}"
echo ""

# Ask to run
read -p "  Run now in QEMU? [Y/n] " -n 1 -r
echo ""
if [[ $REPLY =~ ^[Yy]$ ]] || [[ -z $REPLY ]]; then
    echo -e "${GREEN}  Starting QEMU...${NC}"
    make run
fi
