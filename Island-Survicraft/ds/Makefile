TARGET      := Island_Survicraft_DS
BUILD       := build
SOURCES     := source
INCLUDES    := include
GRAPHICS    := graphics
AUDIO       := audio

ARCH        := -mthumb -mthumb-interwork
CFLAGS      := -g -Wall -O2 -march=armv5te -mtune=arm946e-s $(ARCH)
CFLAGS      += -I$(CURDIR)/$(BUILD) -I$(LIBNDS)/include -DARM9
CXXFLAGS    := $(CFLAGS) -fno-rtti -fno-exceptions
ASFLAGS     := -g $(ARCH)
LDFLAGS     := -specs=ds_arm9.specs -g $(ARCH) -Wl,-Map,$(notdir $*.map)

LIBS        := -lfat -lnds9 -lmm9
LIBDIRS     := $(LIBNDS)

export OUTPUT   := $(CURDIR)/$(TARGET)
export TOPDIR   := $(CURDIR)

export VPATH    := $(foreach dir,$(SOURCES),$(CURDIR)/$(dir)) \
                   $(foreach dir,$(GRAPHICS),$(CURDIR)/$(dir)) \
                   $(foreach dir,$(AUDIO),$(CURDIR)/$(dir))

export DEPSDIR  := $(CURDIR)/$(BUILD)

CFILES      := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
PNGFILES    := $(foreach dir,$(GRAPHICS),$(notdir $(wildcard $(dir)/*.png)))
WAVFILES    := $(foreach dir,$(AUDIO),$(notdir $(wildcard $(dir)/*.wav)))

export OFILES_BIN := $(addsuffix .o,$(PNGFILES))
export OFILES_SRC := $(CFILES:.c=.o)
export OFILES     := $(OFILES_BIN) $(OFILES_SRC)

export INCLUDE    := $(foreach dir,$(INCLUDES),-I$(CURDIR)/$(dir)) \
                     $(foreach dir,$(LIBDIRS),-I$(dir)/include) \
                     -I$(CURDIR)/$(BUILD)

export LIBPATHS   := $(foreach dir,$(LIBDIRS),-L$(dir)/lib)

.PHONY: $(BUILD) clean all

all: $(BUILD)

$(BUILD):
	@[ -d $@ ] || mkdir -p $@
	@$(MAKE) --no-print-directory -C $(BUILD) -f $(CURDIR)/Makefile

clean:
	@rm -fr $(BUILD) $(TARGET).elf $(TARGET).nds

ifneq ($(BUILD),$(notdir $(CURDIR)))

$(OUTPUT).nds : $(OUTPUT).elf
	@ndstool -c $@ -9 $<
	@echo "¡ROM de DS construida con éxito!"

$(OUTPUT).elf : $(OFILES)
	@$(CC) $(LDFLAGS) $(OFILES) $(LIBPATHS) $(LIBS) -o $@

%.png.o : %.png
	@grit $< -ftc -fh! -o$(notdir $*.c)
	@$(CC) $(CFLAGS) -c $(notdir $*.c) -o $@

else
all: $(OUTPUT).nds
endif
