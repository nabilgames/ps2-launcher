EE_BIN = launcher.elf
EE_OBJS = main.o logo_data.o
EE_LIBS = -lgskit -ldmakit -lc -lkernel

all: $(EE_BIN)

clean:
	rm -f $(EE_BIN) $(EE_OBJS) logo_data.c

include $(PS2SDK)/samples/Makefile.pref
include $(PS2SDK)/samples/Makefile.eeglobal
