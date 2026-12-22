# Builds the game: the program in Atmos (doom.atm) over the engine (a
# copy of Chocolate Doom, in engine/).
#
#   out/doom        the game, with a window
#   out/doom-tst    the game over the test platform (tst/): no window,
#                   no real time, input from a script
#
#   out/doom-c      the engine all in C (c/main.c in the place of the
#   out/doom-c-tst  program in Atmos), to compare
#
# `make test` compares the runs of tst/ with their expected outputs, and
# `make test-c` does the same for the engine all in C.
#
# ATMOS is a checkout of the compiler (ia-atmos/lang), built at the
# commit of tools/lang.pin (tools/setup.sh does it).

ATMOS  ?= ../lang

# the commit of the compiler that the expected outputs are made with
LANG_PIN  := $(shell cat tools/lang.pin)
LANG_HEAD := $(shell git -C $(ATMOS) rev-parse HEAD 2>/dev/null)
ifneq ($(LANG_PIN),$(LANG_HEAD))
$(warning $(ATMOS) is at $(LANG_HEAD), not at tools/lang.pin $(LANG_PIN): run tools/setup.sh)
endif
CC     ?= cc
OUT    := out
SDL_C  := $(shell sdl2-config --cflags)
SDL_L  := $(shell sdl2-config --libs)

CFLAGS := -std=gnu99 -O2 -g -w \
          -DDISABLE_SDL2MIXER=1 -DDISABLE_SDL2NET=1 \
          -Icfg -Iengine/src -Iengine/src/doom -Iengine/textscreen -Iengine/pcsound -Iengine/opl \
          $(SDL_C)

# doom_icon.c is data, included by i_video.c
ENG_SRCS := $(filter-out engine/src/doom/doom_icon.c, \
              $(wildcard engine/src/*.c engine/src/doom/*.c \
                         engine/textscreen/*.c engine/pcsound/*.c engine/opl/*.c))

# the test platform takes the place of these files of the engine
TST_OUT  := engine/src/i_video.c engine/src/i_timer.c engine/src/z_zone.c
TST_SRCS := $(filter-out $(TST_OUT), $(ENG_SRCS)) $(wildcard tst/*.c)

ENG_OBJS := $(ENG_SRCS:%.c=$(OUT)/%.o)
TST_OBJS := $(TST_SRCS:%.c=$(OUT)/%.o)

# these files of the engine are in the program in Atmos
ATM_OUT  := $(OUT)/engine/src/doom/f_wipe.o $(OUT)/engine/src/doom/wi_stuff.o \
            $(OUT)/engine/src/doom/f_finale.o $(OUT)/engine/src/doom/m_menu.o \
            $(OUT)/engine/src/doom/hu_stuff.o $(OUT)/engine/src/doom/hu_lib.o $(OUT)/engine/src/doom/am_map.o \
            $(OUT)/engine/src/doom/p_tick.o $(OUT)/engine/src/doom/p_saveg.o \
            $(OUT)/engine/src/doom/p_lights.o $(OUT)/engine/src/doom/p_doors.o \
            $(OUT)/engine/src/doom/p_plats.o $(OUT)/engine/src/doom/p_ceilng.o \
            $(OUT)/engine/src/doom/p_floor.o $(OUT)/engine/src/doom/p_switch.o \
            $(OUT)/engine/src/doom/p_spec.o $(OUT)/engine/src/doom/p_telept.o \
            $(OUT)/engine/src/doom/p_user.o \
            $(OUT)/engine/src/doom/p_pspr.o $(OUT)/engine/src/doom/p_mobj.o \
            $(OUT)/engine/src/doom/p_maputl.o $(OUT)/engine/src/doom/p_map.o \
            $(OUT)/engine/src/doom/p_sight.o $(OUT)/engine/src/doom/p_enemy.o \
            $(OUT)/engine/src/doom/p_inter.o $(OUT)/engine/src/doom/p_setup.o \
            $(OUT)/engine/src/doom/info.o $(OUT)/engine/src/doom/d_items.o $(OUT)/engine/src/doom/sounds.o $(OUT)/engine/src/doom/m_random.o $(OUT)/engine/src/m_cheat.o \
            $(OUT)/engine/src/doom/g_game.o \
            $(OUT)/engine/src/doom/st_stuff.o $(OUT)/engine/src/doom/st_lib.o \
            $(OUT)/engine/src/doom/d_main.o \
            $(OUT)/engine/src/doom/s_sound.o
ATM_OBJS := $(OUT)/doom.atm.o
C_OBJS   := $(OUT)/c/main.o
ATM_LIB  := $(ATMOS)/build/libatmos-i32.a
VAR_LIB  := $(ATMOS)/build/libatmos.a

all: $(OUT)/doom $(OUT)/doom-tst $(OUT)/doom-c $(OUT)/doom-c-tst

$(OUT)/doom: $(ATM_OBJS) $(filter-out $(ATM_OUT), $(ENG_OBJS))
	$(CC) -o $@ $^ $(ATM_LIB) $(SDL_L) -lm

$(OUT)/doom-tst: $(ATM_OBJS) $(filter-out $(ATM_OUT), $(TST_OBJS))
	$(CC) -o $@ $^ $(ATM_LIB) $(SDL_L) -lm

$(OUT)/doom-c: $(C_OBJS) $(ENG_OBJS)
	$(CC) -o $@ $^ $(SDL_L) -lm

$(OUT)/doom-c-tst: $(C_OBJS) $(TST_OBJS)
	$(CC) -o $@ $^ $(SDL_L) -lm

# the program in Atmos, through C: one unit per module (main.c, and one
# per file that it imports), each compiled, then joined into one object;
# some include files of the engine
ATM_SRCS := $(wildcard *.atm var/*.atm game/*.atm game/*/*.atm) \
            $(wildcard engine/src/doom/*.c engine/src/doom/*.h) tools/units.sh
# (without -fno-var-tracking the units take a third more to compile)
ATM_CC    = $(CC) $(CFLAGS) -fno-var-tracking -I$(ATMOS)/src/runtime

# $(call atm,<program>,<dir>,<flags>,<cfg>): the units of the program in
# <dir>, built by the configuration <cfg>, compiled with <flags>, joined
# into <dir>.o; tools/units.sh compiles, JOBS at a time, those that
# changed
JOBS ?= $(shell nproc)
define atm
	@mkdir -p $(2)
	@rm -f $(2)/*.c $(2)/*.o
	$(ATMOS)/atmos --cfg=$(4) --emit=c:$(2) $(1) > /dev/null
	tools/units.sh $(2) $(JOBS) $(ATM_CC) $(3)
	$(CC) -r -nostdlib -o $(2).o $$(ls $(2) | sed -n 's|^\(.*\)\.c$$|$(2)/obj/\1.o|p')
endef

$(OUT)/doom.atm.o: $(ATM_SRCS) atm.cfg $(ATMOS)/atmos
	$(call atm,game.atm,$(OUT)/doom.atm,-DATM_INTEGER_32,atm.cfg)

# THE VARIANT of the study (var.atm): the zombieman as a task;
# no saved games
VAR_OUT  := $(ATM_OUT) $(OUT)/engine/src/doom/p_mobj.o

var: $(OUT)/doom-var-tst

$(OUT)/doom-var-tst: $(OUT)/var.atm.o $(filter-out $(VAR_OUT), $(TST_OBJS))
	$(CC) -o $@ $^ $(VAR_LIB) $(SDL_L) -lm

$(OUT)/var.atm.o: $(ATM_SRCS) var.cfg $(ATMOS)/atmos
	$(call atm,var.atm,$(OUT)/var.atm,-DDOOM_VARIANT,var.cfg)

test-fx:
	tst/fx.sh

test: $(OUT)/doom-tst
	tst/run.sh

# all the tests but the two that save, against the outputs of the main
# build
test-var: $(OUT)/doom-var-tst
	SKIP="save menu deh" BIN=$(abspath $(OUT)/doom-var-tst) tst/run.sh

test-c: $(OUT)/doom-c-tst
	C=1 BIN=$(abspath $(OUT)/doom-c-tst) tst/run.sh

$(OUT)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -c $< -o $@

clean:
	rm -rf $(OUT)

.PHONY: all var test test-c test-var clean

-include $(ENG_OBJS:.o=.d) $(TST_OBJS:.o=.d) $(C_OBJS:.o=.d)
