# ImportDSFirmware.py -- Ghidra script for importing DS firmware binaries
# Place in your Ghidra scripts directory (~/ghidra_scripts/)
# Run from Ghidra's Script Manager (Window -> Script Manager)
#
# This script:
# 1. Asks which firmware part to import
# 2. Loads it at the correct base address
# 3. Sets the correct processor mode (ARM/Thumb)
# 4. Creates NDS memory map regions
# 5. Labels all hardware I/O registers
# 6. Sets the entry point
#
# @category NDS
# @author nioufw

from ghidra.program.model.address import AddressSet
from ghidra.program.model.symbol import SourceType
from ghidra.program.model.mem import MemoryBlockType
from ghidra.app.util.importer import MessageLog
import os

def add_memory_block(name, addr_str, size, read=True, write=True, execute=False, volatile=False, comment=""):
    """Add a memory block if it doesn't already exist."""
    addr = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(addr_str)
    mem = currentProgram.getMemory()
    block = mem.getBlock(addr)
    if block is not None:
        return  # already exists
    try:
        block = mem.createUninitializedBlock(name, addr, size, False)
        block.setRead(read)
        block.setWrite(write)
        block.setExecute(execute)
        block.setVolatile(volatile)
        if comment:
            block.setComment(comment)
    except Exception as e:
        print("  Warning: could not create block '{}': {}".format(name, e))

def label(addr_str, name):
    """Create a label at the given address."""
    addr = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(addr_str)
    createLabel(addr, name, True)

def setup_arm9_memory_map():
    """Create NDS ARM9 memory regions."""
    print("Setting up ARM9 memory map...")
    add_memory_block("ITCM",           "0x01FF8000", 0x8000,  True, True, True,  False, "ARM9 Instruction TCM (32KB)")
    add_memory_block("Main_RAM",       "0x02000000", 0x400000, True, True, True,  False, "Main RAM (4MB)")
    add_memory_block("Shared_WRAM",    "0x03000000", 0x8000,  True, True, True,  False, "Shared WRAM (32KB)")
    add_memory_block("ARM9_IO",        "0x04000000", 0x2000,  True, True, False, True,  "ARM9 I/O Registers")
    add_memory_block("ARM9_IO_3D",     "0x04000300", 0xD00,   True, True, False, True,  "ARM9 3D Engine I/O")
    add_memory_block("Sub_Display_IO", "0x04001000", 0x60,    True, True, False, True,  "Sub Display I/O")
    add_memory_block("Palette_RAM",    "0x05000000", 0x800,   True, True, False, False, "Palette RAM (2KB)")
    add_memory_block("VRAM_BG_A",      "0x06000000", 0x80000, True, True, False, False, "VRAM Engine A BG (512KB)")
    add_memory_block("VRAM_BG_B",      "0x06200000", 0x20000, True, True, False, False, "VRAM Engine B BG (128KB)")
    add_memory_block("VRAM_OBJ_A",     "0x06400000", 0x40000, True, True, False, False, "VRAM Engine A OBJ (256KB)")
    add_memory_block("VRAM_OBJ_B",     "0x06600000", 0x20000, True, True, False, False, "VRAM Engine B OBJ (128KB)")
    add_memory_block("VRAM_LCDC",      "0x06800000", 0xA4000, True, True, False, False, "VRAM LCDC (656KB)")
    add_memory_block("OAM",            "0x07000000", 0x800,   True, True, False, False, "OAM (2KB)")
    add_memory_block("DTCM",           "0x027C0000", 0x4000,  True, True, True,  False, "ARM9 Data TCM (16KB)")

def setup_arm7_memory_map():
    """Create NDS ARM7 memory regions."""
    print("Setting up ARM7 memory map...")
    add_memory_block("Main_RAM",       "0x02000000", 0x400000, True, True, True,  False, "Main RAM (4MB)")
    add_memory_block("Shared_WRAM",    "0x03000000", 0x8000,  True, True, True,  False, "Shared WRAM (32KB)")
    add_memory_block("ARM7_WRAM",      "0x03800000", 0x10000, True, True, True,  False, "ARM7 WRAM (64KB)")
    add_memory_block("ARM7_IO",        "0x04000000", 0x1000,  True, True, False, True,  "ARM7 I/O Registers")
    add_memory_block("WiFi_IO",        "0x04800000", 0x8000,  True, True, False, True,  "WiFi I/O Region")
    add_memory_block("WiFi_RAM",       "0x04808000", 0x8000,  True, True, False, False, "WiFi RAM")
    add_memory_block("VRAM_ARM7",      "0x06000000", 0x40000, True, True, False, False, "VRAM allocated to ARM7")

def label_arm9_io_registers():
    """Label ARM9 I/O registers."""
    print("Labeling ARM9 I/O registers...")
    regs = {
        # Display
        "0x04000000": "REG_DISPCNT",
        "0x04000004": "REG_DISPSTAT",
        "0x04000006": "REG_VCOUNT",
        "0x04000008": "REG_BG0CNT",
        "0x0400000A": "REG_BG1CNT",
        "0x0400000C": "REG_BG2CNT",
        "0x0400000E": "REG_BG3CNT",
        "0x04000010": "REG_BG0HOFS",
        "0x04000012": "REG_BG0VOFS",
        "0x04000014": "REG_BG1HOFS",
        "0x04000016": "REG_BG1VOFS",
        "0x04000018": "REG_BG2HOFS",
        "0x0400001A": "REG_BG2VOFS",
        "0x0400001C": "REG_BG3HOFS",
        "0x0400001E": "REG_BG3VOFS",
        "0x04000020": "REG_BG2PA",
        "0x04000022": "REG_BG2PB",
        "0x04000024": "REG_BG2PC",
        "0x04000026": "REG_BG2PD",
        "0x04000028": "REG_BG2X",
        "0x0400002C": "REG_BG2Y",
        "0x04000030": "REG_BG3PA",
        "0x04000032": "REG_BG3PB",
        "0x04000034": "REG_BG3PC",
        "0x04000036": "REG_BG3PD",
        "0x04000038": "REG_BG3X",
        "0x0400003C": "REG_BG3Y",
        "0x04000040": "REG_WIN0H",
        "0x04000042": "REG_WIN1H",
        "0x04000044": "REG_WIN0V",
        "0x04000046": "REG_WIN1V",
        "0x04000048": "REG_WININ",
        "0x0400004A": "REG_WINOUT",
        "0x0400004C": "REG_MOSAIC",
        "0x04000050": "REG_BLDCNT",
        "0x04000052": "REG_BLDALPHA",
        "0x04000054": "REG_BLDY",
        "0x04000060": "REG_DISP3DCNT",
        "0x04000064": "REG_DISPCAPCNT",
        "0x04000068": "REG_DISP_MMEM_FIFO",
        "0x0400006C": "REG_MASTER_BRIGHT",
        # DMA
        "0x040000B0": "REG_DMA0SAD",
        "0x040000B4": "REG_DMA0DAD",
        "0x040000B8": "REG_DMA0CNT",
        "0x040000BC": "REG_DMA1SAD",
        "0x040000C0": "REG_DMA1DAD",
        "0x040000C4": "REG_DMA1CNT",
        "0x040000C8": "REG_DMA2SAD",
        "0x040000CC": "REG_DMA2DAD",
        "0x040000D0": "REG_DMA2CNT",
        "0x040000D4": "REG_DMA3SAD",
        "0x040000D8": "REG_DMA3DAD",
        "0x040000DC": "REG_DMA3CNT",
        "0x040000E0": "REG_DMA0FILL",
        "0x040000E4": "REG_DMA1FILL",
        "0x040000E8": "REG_DMA2FILL",
        "0x040000EC": "REG_DMA3FILL",
        # Timers
        "0x04000100": "REG_TM0CNT_L",
        "0x04000102": "REG_TM0CNT_H",
        "0x04000104": "REG_TM1CNT_L",
        "0x04000106": "REG_TM1CNT_H",
        "0x04000108": "REG_TM2CNT_L",
        "0x0400010A": "REG_TM2CNT_H",
        "0x0400010C": "REG_TM3CNT_L",
        "0x0400010E": "REG_TM3CNT_H",
        # Input
        "0x04000130": "REG_KEYINPUT",
        "0x04000132": "REG_KEYCNT",
        # IPC
        "0x04000180": "REG_IPCSYNC",
        "0x04000184": "REG_IPCFIFOCNT",
        "0x04000188": "REG_IPCFIFOSEND",
        "0x04100000": "REG_IPCFIFORECV",
        # Cartridge
        "0x040001A0": "REG_AUXSPICNT",
        "0x040001A2": "REG_AUXSPIDATA",
        "0x040001A4": "REG_ROMCTRL",
        "0x040001A8": "REG_CARD_COMMAND",
        "0x04100010": "REG_CARD_DATA_RD",
        # Memory control
        "0x04000204": "REG_EXMEMCNT",
        # Interrupts
        "0x04000208": "REG_IME",
        "0x04000210": "REG_IE",
        "0x04000214": "REG_IF",
        # VRAM control
        "0x04000240": "REG_VRAMCNT_A",
        "0x04000241": "REG_VRAMCNT_B",
        "0x04000242": "REG_VRAMCNT_C",
        "0x04000243": "REG_VRAMCNT_D",
        "0x04000244": "REG_VRAMCNT_E",
        "0x04000245": "REG_VRAMCNT_F",
        "0x04000246": "REG_VRAMCNT_G",
        "0x04000248": "REG_VRAMCNT_H",
        "0x04000249": "REG_VRAMCNT_I",
        "0x04000247": "REG_WRAMCNT",
        # Math
        "0x04000280": "REG_DIVCNT",
        "0x04000290": "REG_DIV_NUMER",
        "0x04000298": "REG_DIV_DENOM",
        "0x040002A0": "REG_DIV_RESULT",
        "0x040002A8": "REG_DIVREM_RESULT",
        "0x040002B0": "REG_SQRTCNT",
        "0x040002B4": "REG_SQRT_RESULT",
        "0x040002B8": "REG_SQRT_PARAM",
        # Power
        "0x04000304": "REG_POWCNT1",
        # Sub display
        "0x04001000": "REG_SUB_DISPCNT",
        "0x04001008": "REG_SUB_BG0CNT",
        "0x0400100A": "REG_SUB_BG1CNT",
        "0x0400100C": "REG_SUB_BG2CNT",
        "0x0400100E": "REG_SUB_BG3CNT",
        "0x04001010": "REG_SUB_BG0HOFS",
        "0x04001012": "REG_SUB_BG0VOFS",
        "0x0400106C": "REG_SUB_MASTER_BRIGHT",
    }
    for addr_str, name in regs.items():
        label(addr_str, name)

def label_arm7_io_registers():
    """Label ARM7 I/O registers."""
    print("Labeling ARM7 I/O registers...")
    regs = {
        "0x04000004": "REG_DISPSTAT",
        "0x04000006": "REG_VCOUNT",
        # DMA
        "0x040000B0": "REG_DMA0SAD",
        "0x040000B4": "REG_DMA0DAD",
        "0x040000B8": "REG_DMA0CNT",
        "0x040000BC": "REG_DMA1SAD",
        "0x040000C0": "REG_DMA1DAD",
        "0x040000C4": "REG_DMA1CNT",
        "0x040000C8": "REG_DMA2SAD",
        "0x040000CC": "REG_DMA2DAD",
        "0x040000D0": "REG_DMA2CNT",
        "0x040000D4": "REG_DMA3SAD",
        "0x040000D8": "REG_DMA3DAD",
        "0x040000DC": "REG_DMA3CNT",
        # Timers
        "0x04000100": "REG_TM0CNT_L",
        "0x04000102": "REG_TM0CNT_H",
        "0x04000104": "REG_TM1CNT_L",
        "0x04000106": "REG_TM1CNT_H",
        "0x04000108": "REG_TM2CNT_L",
        "0x0400010A": "REG_TM2CNT_H",
        "0x0400010C": "REG_TM3CNT_L",
        "0x0400010E": "REG_TM3CNT_H",
        # Input
        "0x04000130": "REG_KEYINPUT",
        "0x04000132": "REG_KEYCNT",
        "0x04000136": "REG_EXTKEYIN",
        # RTC
        "0x04000138": "REG_RTC",
        # IPC
        "0x04000180": "REG_IPCSYNC",
        "0x04000184": "REG_IPCFIFOCNT",
        "0x04000188": "REG_IPCFIFOSEND",
        "0x04100000": "REG_IPCFIFORECV",
        # SPI
        "0x040001A0": "REG_AUXSPICNT",
        "0x040001A2": "REG_AUXSPIDATA",
        "0x040001A4": "REG_ROMCTRL",
        "0x040001C0": "REG_SPICNT",
        "0x040001C2": "REG_SPIDATA",
        # Memory
        "0x04000204": "REG_EXMEMSTAT",
        # Interrupts
        "0x04000208": "REG_IME",
        "0x04000210": "REG_IE",
        "0x04000214": "REG_IF",
        # Power
        "0x04000300": "REG_POSTFLG",
        "0x04000301": "REG_HALTCNT",
        "0x04000304": "REG_POWCNT2",
        "0x04000308": "REG_BIOSPROT",
        # Sound channels 0-15 (base + channel*16)
        "0x04000400": "REG_SOUND0CNT",
        "0x04000404": "REG_SOUND0SAD",
        "0x04000408": "REG_SOUND0TMR",
        "0x0400040A": "REG_SOUND0PNT",
        "0x0400040C": "REG_SOUND0LEN",
        "0x04000500": "REG_SOUNDCNT",
        "0x04000504": "REG_SOUNDBIAS",
        "0x04000508": "REG_SNDCAP0CNT",
        "0x04000509": "REG_SNDCAP1CNT",
        "0x04000510": "REG_SNDCAP0DAD",
        "0x04000514": "REG_SNDCAP0LEN",
        "0x04000518": "REG_SNDCAP1DAD",
        "0x0400051C": "REG_SNDCAP1LEN",
    }
    for addr_str, name in regs.items():
        label(addr_str, name)

def label_ram_structures():
    """Label known RAM structures."""
    print("Labeling known RAM structures...")
    label("0x027FFC80", "UserSettings")
    label("0x027FFE00", "CartridgeHeader")
    label("0x027FFE24", "ARM9_EntryAddress")
    label("0x027FF000", "IPC_SharedMemory")

# ============================================================
# Main script
# ============================================================

PARTS = {
    "1": ("ARM9 Boot Code",   "0x02320000", "ARM",   "ARM:LE:32:v5t",  68420),
    "2": ("ARM7 Boot Code",   "0x037FA800", "ARM",   "ARM:LE:32:v4t",  45744),
    "3": ("ARM9 GUI Code",    "0x02000000", "Thumb", "ARM:LE:32:v5t", 110464),
    "4": ("ARM7 WiFi Code",   "0x03800000", "ARM",   "ARM:LE:32:v4t",  55628),
}

print("=" * 60)
print("DS Firmware Importer for Ghidra")
print("=" * 60)
print("")
print("This script labels I/O registers and sets up memory maps")
print("for an already-imported DS firmware binary.")
print("")
print("Firmware parts and their addresses:")
print("  1: ARM9 Boot  -> 0x02320000 (ARM,   ARM946E-S / v5t)")
print("  2: ARM7 Boot  -> 0x037FA800 (ARM,   ARM7TDMI  / v4t)")
print("  3: ARM9 GUI   -> 0x02000000 (Thumb, ARM946E-S / v5t)")
print("  4: ARM7 WiFi  -> 0x03800000 (ARM,   ARM7TDMI  / v4t)")
print("")

part_id = askString("DS Firmware Part",
    "Which part is loaded? (1=ARM9boot, 2=ARM7boot, 3=ARM9gui, 4=ARM7wifi)")

if part_id not in PARTS:
    print("Invalid part ID: {}".format(part_id))
else:
    desc, base_addr, mode, lang, size = PARTS[part_id]
    print("Part {}: {} at {} ({})".format(part_id, desc, base_addr, mode))

    # Setup memory map based on processor
    if part_id in ("1", "3"):
        setup_arm9_memory_map()
        label_arm9_io_registers()
    else:
        setup_arm7_memory_map()
        label_arm7_io_registers()

    label_ram_structures()

    # Create entry point
    entry = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(base_addr)
    createFunction(entry, "firmware_entry")
    print("")
    print("Done! Entry point set at {} ({})".format(base_addr, mode))
    print("")
    print("Import instructions:")
    print("  1. Import the binary: File -> Import File")
    print("  2. Format: Raw Binary")
    print("  3. Language: {} (Little Endian)".format(lang))
    print("  4. Options -> Base Address: {}".format(base_addr))
    if mode == "Thumb":
        print("  5. IMPORTANT: For Thumb code, after import:")
        print("     Right-click address {} -> Set Register Values".format(base_addr))
        print("     Set TMode = 1")
    print("  6. Then run this script to set up memory map and labels")
    print("  7. Press 'D' at entry point to start disassembly")
