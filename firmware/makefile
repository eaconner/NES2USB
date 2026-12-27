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

CC_FLAGS     = -DUSE_LUFA_CONFIG_HEADER -IConfig/ -DMCU=$(MCU) \
              -DVERSION_MAJOR=$(VERSION_MAJOR) \
              -DVERSION_MINOR=$(VERSION_MINOR) \
              -DVERSION_PATCH=$(VERSION_PATCH)
LD_FLAGS     =

# Default target
all:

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
