TARGET      := Island_Survicraft_GBA
BUILD       := build
SOURCES     := source
INCLUDES    := include
GRAPHICS    := graphics
AUDIO       := audio

ifeq ($(strip $(DEVKITPRO)),)
$(error "Please set DEVKITPRO in your environment.")
endif

include $(DEVKITARM)/gba_rules

ARCH        := -mthumb -mthumb-interwork
CFLAGS      := -g -Wall -O2 -mcpu=arm7tdmi -mtune=arm7tdmi $(ARCH)
CFLAGS      += $(INCLUDE)
CXXFLAGS    := $(CFLAGS) -fno-rtti -fno-exceptions
ASFLAGS     := -g $(ARCH)
LDFLAGS     = -specs=gba.specs -g $(ARCH) -Wl,-Map,$(notdir $*.map)

LIBS        := -lgba
LIBDIRS     := $(LIBGBA)

export OUTPUT   := $(CURDIR)/$(TARGET)
export TOPDIR   := $(CURDIR)
export VPATH    := $(foreach dir,$(SOURCES),$(CURDIR)/$(dir))
export DEPSDIR  := $(CURDIR)/$(BUILD)

CFILES      := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
export OFILES   := $(CFILES:.c=.o)
export INCLUDE  := $(foreach dir,$(INCLUDES),-I$(CURDIR)/$(dir)) $(foreach dir,$(LIBDIRS),-I$(dir)/include) -I$(CURDIR)/$(BUILD)
export LIBPATHS := $(foreach dir,$(LIBDIRS),-L$(dir)/lib)

.PHONY: $(BUILD) clean all

all: $(BUILD)

$(BUILD):
	@[ -d $@ ] || mkdir -p $@
	@$(MAKE) --no-print-directory -C $(BUILD) -f $(CURDIR)/Makefile

clean:
	@rm -fr $(BUILD) $(TARGET).gba $(TARGET).elf

ifneq ($(BUILD),$(notdir $(CURDIR)))

$(OUTPUT).gba : $(OUTPUT).elf
	@$(OBJCOPY) -v -O binary $< $@
	-@gbafix $@
	@echo "¡ROM de GBA construida con éxito!"

$(OUTPUT).elf : $(OFILES)

else
all: $(OUTPUT).gba
endif
