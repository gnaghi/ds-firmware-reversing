#---------------------------------------------------------------------------------
# nioufw - Open source Nintendo DS firmware reimplementation
#
# Builds arm9 component only (arm7 is TODO)
# Uses devkitARM toolchain
#---------------------------------------------------------------------------------

ifeq ($(strip $(DEVKITARM)),)
$(error "Please set DEVKITARM in your environment. export DEVKITARM=/c/devkitPro/devkitARM")
endif

include $(DEVKITARM)/base_rules

#---------------------------------------------------------------------------------
# Paths
#---------------------------------------------------------------------------------
TOPDIR      := $(CURDIR)
ARM9_DIR    := $(TOPDIR)/arm9
BUILD       := build
SOURCES     := arm9/source
INCLUDES    := include
OUTPUT      := $(TOPDIR)/$(BUILD)/nioufw

#---------------------------------------------------------------------------------
# Source files (exclude the 43K-line reference decompilation)
#---------------------------------------------------------------------------------
CFILES      := $(filter-out arm9/source/arm9gui_decomp.c, \
                 $(wildcard $(SOURCES)/*.c))

#---------------------------------------------------------------------------------
# Options
#---------------------------------------------------------------------------------
ARCH        := -mthumb -mthumb-interwork -march=armv5te -mtune=arm946e-s

CFLAGS      := -g -Wall -O2 -fomit-frame-pointer -ffast-math \
               $(ARCH) $(INCLUDE)

LDFLAGS     := -specs=ds_arm9.specs -g $(ARCH) -Wl,-Map,$(BUILD)/nioufw.map

INCLUDE     := $(foreach dir,$(INCLUDES),-I$(TOPDIR)/$(dir)) \
               -I$(DEVKITPRO)/libnds/include

LIBS        := -lnds9
LIBDIRS     := $(DEVKITPRO)/libnds/lib

#---------------------------------------------------------------------------------
# Object files
#---------------------------------------------------------------------------------
OFILES      := $(CFILES:.c=.o)
OFILES_ABS  := $(addprefix $(BUILD)/,$(notdir $(OFILES)))

DEPENDS     := $(OFILES_ABS:.o=.d)

#---------------------------------------------------------------------------------
# Rules
#---------------------------------------------------------------------------------

.PHONY: all clean check

all: $(BUILD) $(OUTPUT).elf

$(BUILD):
	@mkdir -p $(BUILD)

# Compile each .c to .o in build dir
$(BUILD)/%.o: $(SOURCES)/%.c
	@echo "  CC    $<"
	@$(CC) -MMD -MP -MF $(BUILD)/$*.d $(CFLAGS) -c $< -o $@

# Link
$(OUTPUT).elf: $(OFILES_ABS)
	@echo "  LINK  $@"
	@$(CC) $(LDFLAGS) $(OFILES_ABS) -L$(LIBDIRS) $(LIBS) -o $@

# Syntax check only (no link, just compile)
check: $(BUILD)
	@echo "Checking $(words $(CFILES)) source files..."
	@for f in $(CFILES); do \
		echo "  CHECK $$f"; \
		$(CC) $(CFLAGS) -fsyntax-only $$f || exit 1; \
	done
	@echo "All files pass syntax check."

clean:
	@echo "  CLEAN"
	@rm -rf $(BUILD)

# Include dependency files
-include $(DEPENDS)

#---------------------------------------------------------------------------------
# Info
#---------------------------------------------------------------------------------
info:
	@echo "Sources: $(CFILES)"
	@echo "Objects: $(OFILES_ABS)"
	@echo "CC:      $(CC)"
	@echo "CFLAGS:  $(CFLAGS)"
