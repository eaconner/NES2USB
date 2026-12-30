MCU          = atmega8u2
ARCH         = AVR8
F_CPU        = 16000000
F_USB        = $(F_CPU)
OPTIMIZATION = s
TARGET       = NES2USB
SRC          = $(TARGET).cpp Descriptors.c $(LUFA_SRC_USB)
LUFA_PATH    = LUFA/LUFA

# Version management — read from VERSION file at repo root
VERSION_FILE := $(LUFA_PATH)/../../VERSION
VERSION      := $(shell cat $(VERSION_FILE) 2>/dev/null || echo "0.0.0")
VERSION_MAJOR := $(word 1,$(subst ., ,$(VERSION)))
VERSION_MINOR := $(word 2,$(subst ., ,$(VERSION)))
VERSION_PATCH := $(word 3,$(subst ., ,$(VERSION)))

# Directories for intermediate and final build output
OBJDIR       = obj
BINDIR       = bin

# Default programmer used by the avrdude targets
AVRDUDE_PROGRAMMER = avrispmkii
AVRDUDE_LFUSE = 0xFF
AVRDUDE_HFUSE = 0xDF
AVRDUDE_EFUSE = 0xFC

CC_FLAGS     = -DUSE_LUFA_CONFIG_HEADER -IConfig/ -DMCU=$(MCU) \
              -DVERSION_MAJOR=$(VERSION_MAJOR) \
              -DVERSION_MINOR=$(VERSION_MINOR) \
              -DVERSION_PATCH=$(VERSION_PATCH)
LD_FLAGS     =

# Prefix final output filenames with the output directory (DMBS modules build
# targets in the current directory, so relocate the generated files afterwards)
OUTFILES    := $(TARGET).elf $(TARGET).hex $(TARGET).eep $(TARGET).bin \
               $(TARGET).map $(TARGET).lss $(TARGET).sym

# Default target: run the standard build, then move the outputs to $(BINDIR)
all: build
	@mkdir -p $(BINDIR)
	@for f in $(OUTFILES); do \
	  if [ -f $$f ]; then mv -f $$f $(BINDIR)/; fi; \
	done

# Build, link and generate all output file formats (delegated to the DMBS modules)
build: $(TARGET).elf $(TARGET).hex $(TARGET).eep $(TARGET).bin $(TARGET).lss $(TARGET).sym

# Include LUFA-specific DMBS extension modules
DMBS_LUFA_PATH ?= $(LUFA_PATH)/Build/LUFA
include $(DMBS_LUFA_PATH)/lufa-sources.mk
include $(DMBS_LUFA_PATH)/lufa-gcc.mk

# Include common DMBS build system modules
DMBS_PATH      ?= $(LUFA_PATH)/Build/DMBS/DMBS
include $(DMBS_PATH)/core.mk
include $(DMBS_PATH)/cppcheck.mk
include $(DMBS_PATH)/doxygen.mk
include $(DMBS_PATH)/dfu.mk
include $(DMBS_PATH)/gcc.mk
include $(DMBS_PATH)/hid.mk
include $(DMBS_PATH)/avrdude.mk
include $(DMBS_PATH)/atprogram.mk

# Remove the DMBS build outputs, including the bin/ output directory.
# The stock DMBS clean/mostlyclean rules (defined in the included gcc.mk) only
# delete files from the current directory, so the rules are redefined here to
# also remove $(BINDIR); the redefinition deliberately comes after the includes
# so that it takes precedence over the stock rules.
mostlyclean:
	@echo ' [RM]      : Removing object files of \"$(TARGET)\"'
	@rm -f $(OBJECT_FILES) $(DEPENDENCY_FILES)
	@echo ' [RM]      : Removing output directory "$(BINDIR)"'
	@rm -rf $(BINDIR)

clean: mostlyclean
	@rm -f $(TARGET).elf $(TARGET).hex $(TARGET).eep $(TARGET).bin \
	       $(TARGET).map $(TARGET).lss $(TARGET).sym lib$(TARGET).a
	@rm -rf $(BINDIR)
