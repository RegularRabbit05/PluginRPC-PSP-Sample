EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = PluginRPC Sample

.PHONY: build_and_clean
build_and_clean:
	$(MAKE) all
	rm -f $(OBJS) PARAM.SFO $(TARGET).elf $(TARGET).prx $(PSP_EBOOT_PSAR)

BUILD_PRX = 1
TARGET = Application
OBJS = main.o
INCDIR =
CFLAGS = -Wall -G0
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)

LIBDIR =
LDFLAGS =
LIBS= -lpspsystemctrl_user          -lpspdebug -lpspdisplay -lpspge

PSPSDK=$(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak

EBOOT.PBP: $(PSP_EBOOT_PSAR)

$(PSP_EBOOT_PSAR):

.PHONY: realclean all
realclean:
	rm -f $(PSP_EBOOT_PSAR) $(EXTRA_TARGETS)
	rm -f $(OBJS) PARAM.SFO $(TARGET).elf $(TARGET).prx