// The test platform: video and input. It takes the place of
// engine/src/i_video.c.
//
// - No window: the engine draws into I_VideoBuffer (320x200, 8 bits per
//   pixel), and nothing shows it.
// - One tic per frame: `singletics` of the engine is set, and the clock
//   advances by one tic per frame (see i_timer.c).
// - Input comes from a script (`-tst-script <file>`): events posted at
//   given frames.
// - Output is a trace (`-tst-trace <file>`): one line per frame, with a
//   checksum of the simulation and a checksum of the screen.
//
// A frame is one call to I_FinishUpdate. Frames are counted from 0.
//
// `-tst-tics <n>` (n > 1) advances the clock by n tics per frame, and
// turns `singletics` off, so the engine runs as with a window on a slow
// machine: as many tics as the clock gives at each frame, and the screen
// wipe takes n steps per frame.
//
// The script, one command per line (`#` starts a comment):
//
//     <frame> down  <key>      the key goes down
//     <frame> up    <key>      the key goes up
//     <frame> press <key>      down at <frame>, up at <frame>+1
//     <frame> mouse <b> <x> <y>  the mouse: the bits of its buttons, and
//                              its move since the last event
//     <frame> joy <b> <x> <y> <s>  the stick: the bits of its buttons, and
//                              its axes (turn, move, strafe), which last
//     <frame> shot  <file>     writes the screen of <frame> (a PPM file)
//     <frame> quit             ends the run after <frame>
//     <frame> call <f> <line> [<n>]  after <frame>, inside a level: calls
//                              what a line with that special would, on
//                              the line <line> (its tag) of the map: <f>
//                              is ceiling (EV_DoCeiling, type <n>),
//                              ceilstop (EV_CeilingCrushStop), plat
//                              (EV_DoPlat, type <n>), platstop
//                              (EV_StopPlat), door (EV_DoDoor, type <n>),
//                              floor (EV_DoFloor, type <n>), stairs
//                              (EV_BuildStairs, type <n>), tele
//                              (EV_Teleport of the player, from the
//                              side <n> of the line): for the
//                              specials that no map of the shareware WAD
//                              has
//     <frame> use <line> <n>   after <frame>, inside a level: the line
//                              <line> takes the special <n>, and the
//                              player uses it (P_UseSpecialLine), as
//                              from its front: the switches and the
//                              buttons that the shareware maps lack
//     <frame> dump <file>      after <frame>, inside a level: the program
//                              writes its save as data (game/save.atm)
//     <frame> here <n>         after <frame>, inside a level: the sector
//                              under the player takes the special <n>
//     <frame> frags <n>        after <frame>, inside a level: the frags of
//                              the player over the player 1 (below 0, too)
//     <frame> hurt <type> <n>  after <frame>, inside a level: the player
//                              hurts by <n> each living thing of the type
//                              <type>
//     <frame> wake <type>      after <frame>, inside a level: a noise of
//                              the player where each living thing of the
//                              type <type> is
//     <frame> spawn <type> <d> after <frame>, inside a level: a thing of
//                              the type <type> (its number, mobjtype_t)
//                              on the floor, <d> units in front of the
//                              player: the monsters that the shareware
//                              maps keep far away (the baron)
//     <frame> chat <n> <text>  after <frame>, inside a net level: the
//                              characters that the player 1, in no game,
//                              would type in a line to <n> (5: to all; 1:
//                              to the player 0), a tic of the messages
//                              each; `_` is a blank, `<` a backspace, and
//                              the line ends at the end
//     <frame> reload           after <frame>, inside a level: saves the
//                              game and loads it at once (the test of
//                              the save: a run with reloads must have
//                              the trace of the run with none)
//
// A key is a name of the table below, or a single character.
//
// The trace, one line per frame:
//
//     <frame> <gametic> <gamestate> <rndindex> <prndindex> <sim> <screen> <x> <y> <angle> <sound>
//
// <sim> covers the objects (position, momentum, health, row, tics), the
// sectors (heights, light, special, flat of the floor), the sides
// (textures, offsets), the specials of the lines, and the players (health, armor,
// ammo, weapons, rows of the weapon sprites). <screen> covers the 64000
// pixels and the palette in use. <x> <y> <angle> are the position of the
// player (map units, degrees) inside a level, for who reads the trace:
// <sim> already covers them. <sound> covers what the game asked of the
// sound device in the frame (a sound started, its channel, volume,
// separation, pitch; a channel moved or stopped; a music), which a test
// runs with none (i_sound.c calls TST_Sound).

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"
#include "doomtype.h"
#include "doomkeys.h"
#include "doom/hu_stuff.h"
#include "d_event.h"
#include "d_loop.h"
#include "i_system.h"
#include "i_video.h"
#include "m_argv.h"
#include "doom/m_random.h"
#include "z_zone.h"

#include "doom/doomstat.h"
#include "doom/p_local.h"
#include "doom/p_saveg.h"
#include "doom/g_game.h"
#include "doom/am_map.h"
#include "doom/r_state.h"

extern int tst_clock;
static int tst_tics = 1;  // tics of the clock per frame (-tst-tics)
extern int rndindex, prndindex;     // m_random.c

// What the rest of the engine expects from i_video.c.

pixel_t *I_VideoBuffer = NULL;
boolean screenvisible = true;
boolean screensaver_mode = false;
char *video_driver = "";
char *window_position = "";
int usegamma = 0;
int screen_width = SCREENWIDTH;
int screen_height = SCREENHEIGHT;
int fullscreen = false;
int aspect_ratio_correct = false;
int integer_scaling = false;
int smooth_pixel_scaling = false;
int vga_porch_flash = false;
int force_software_renderer = false;
int png_screenshots = false;
int usemouse = 0;
unsigned int joywait = 0;

void I_GraphicsCheckCommandLine (void) {}
void I_ShutdownGraphics (void) {}
void I_UpdateNoBlit (void) {}
void I_BeginRead (void) {}
void I_SetWindowTitle (const char *title) {}
void I_CheckIsScreensaver (void) {}
void I_SetGrabMouseCallback (grabmouse_callback_t func) {}
void I_DisplayFPSDots (boolean dots_on) {}
void I_BindVideoVariables (void) {}
void I_InitWindowTitle (void) {}
void I_RegisterWindowIcon (const unsigned int *icon, int width, int height) {}
void I_InitWindowIcon (void) {}
void I_StartFrame (void) {}
void I_EnableLoadingDisk (int xoffs, int yoffs) {}

void I_GetWindowPosition (int *x, int *y, int w, int h)
{
    *x = 0;
    *y = 0;
}

// The palette.

static byte tst_palette[768];

void I_SetPalette (byte *palette)
{
    memcpy(tst_palette, palette, 768);
}

int I_GetPaletteIndex (int r, int g, int b)
{
    int best = 0;
    int best_diff = INT_MAX;
    int i;

    for (i = 0; i < 256; i++)
    {
        int dr = r - tst_palette[3*i];
        int dg = g - tst_palette[3*i+1];
        int db = b - tst_palette[3*i+2];
        int diff = dr*dr + dg*dg + db*db;

        if (diff < best_diff)
        {
            best = i;
            best_diff = diff;
        }
    }

    return best;
}

void I_ReadScreen (pixel_t *scr)
{
    memcpy(scr, I_VideoBuffer, SCREENWIDTH * SCREENHEIGHT * sizeof(*scr));
}

// The script.

typedef enum { TST_DOWN, TST_UP, TST_SHOT, TST_QUIT, TST_RELOAD, TST_CALL,
               TST_MOUSE, TST_JOY } tst_kind_t;

typedef struct
{
    int frame;
    tst_kind_t kind;
    int key;
    char file[256];
    int line, n, s;             // TST_CALL: the line and the number; the
                                // axes of the mouse and of the stick
} tst_cmd_t;

static tst_cmd_t *tst_cmds = NULL;
static int tst_ncmds = 0;
static int tst_frame = 0;
static FILE *tst_trace = NULL;

static const struct { const char *name; int key; } tst_keys[] =
{
    { "enter",     KEY_ENTER      },
    { "escape",    KEY_ESCAPE     },
    { "tab",       KEY_TAB        },
    { "space",     ' '            },
    { "backspace", KEY_BACKSPACE  },
    { "up",        KEY_UPARROW    },
    { "down",      KEY_DOWNARROW  },
    { "left",      KEY_LEFTARROW  },
    { "right",     KEY_RIGHTARROW },
    { "ctrl",      KEY_RCTRL      },
    { "shift",     KEY_RSHIFT     },
    { "alt",       KEY_RALT       },
    { "pause",     KEY_PAUSE      },
    { "f1",        KEY_F1         },
    { "f2",        KEY_F2         },
    { "f3",        KEY_F3         },
    { "f4",        KEY_F4         },
    { "f5",        KEY_F5         },
    { "f6",        KEY_F6         },
    { "f7",        KEY_F7         },
    { "f8",        KEY_F8         },
    { "f9",        KEY_F9         },
    { "f10",       KEY_F10        },
    { "f11",       KEY_F11        },
    { "minus",     KEY_MINUS      },
    { "equals",    KEY_EQUALS     },
};

static int TST_Key (const char *name, const char *file, int line)
{
    int i;

    for (i = 0; i < arrlen(tst_keys); i++)
    {
        if (!strcmp(name, tst_keys[i].name))
        {
            return tst_keys[i].key;
        }
    }

    if (strlen(name) == 1)
    {
        return name[0];
    }

    I_Error("%s:%d: unknown key '%s'", file, line, name);
    return 0;
}

static void TST_Add (int frame, tst_kind_t kind, int key, const char *file)
{
    tst_cmd_t *cmd;

    tst_cmds = realloc(tst_cmds, (tst_ncmds + 1) * sizeof(*tst_cmds));
    cmd = &tst_cmds[tst_ncmds++];
    cmd->frame = frame;
    cmd->kind = kind;
    cmd->key = key;
    cmd->file[0] = '\0';

    if (file != NULL)
    {
        snprintf(cmd->file, sizeof(cmd->file), "%s", file);
    }
}

static void TST_Load (const char *file)
{
    char buf[512];
    int line = 0;
    FILE *f = fopen(file, "r");

    if (f == NULL)
    {
        I_Error("%s: cannot open the script", file);
    }

    while (fgets(buf, sizeof(buf), f) != NULL)
    {
        int frame;
        char cmd[32], arg[256];
        char *hash = strchr(buf, '#');
        int n;

        line++;

        if (hash != NULL)
        {
            *hash = '\0';
        }

        arg[0] = '\0';
        n = sscanf(buf, "%d %31s %255s", &frame, cmd, arg);

        if (n <= 0)
        {
            continue;       // an empty line
        }

        if (n >= 3 && !strcmp(cmd, "down"))
        {
            TST_Add(frame, TST_DOWN, TST_Key(arg, file, line), NULL);
        }
        else if (n >= 3 && !strcmp(cmd, "up"))
        {
            TST_Add(frame, TST_UP, TST_Key(arg, file, line), NULL);
        }
        else if (n >= 3 && !strcmp(cmd, "press"))
        {
            TST_Add(frame,     TST_DOWN, TST_Key(arg, file, line), NULL);
            TST_Add(frame + 1, TST_UP,   TST_Key(arg, file, line), NULL);
        }
        else if (n >= 3 && !strcmp(cmd, "shot"))
        {
            TST_Add(frame, TST_SHOT, 0, arg);
        }
        else if (n >= 2 && !strcmp(cmd, "quit"))
        {
            TST_Add(frame, TST_QUIT, 0, NULL);
        }
        else if (n >= 2 && !strcmp(cmd, "reload"))
        {
            TST_Add(frame, TST_RELOAD, 0, NULL);
        }
        else if (n >= 3 && !strcmp(cmd, "dump"))
        {
            char what[300];
            snprintf(what, sizeof(what), "dump %s", arg);
            TST_Add(frame, TST_CALL, 0, what);
        }
        else if (n >= 3 && !strcmp(cmd, "here"))
        {
            TST_Add(frame, TST_CALL, 0, "here");
            tst_cmds[tst_ncmds - 1].n = atoi(arg);
        }
        else if (n >= 3 && (!strcmp(cmd, "mouse") || !strcmp(cmd, "joy")))
        {
            tst_cmd_t *c;
            TST_Add(frame, cmd[0] == 'm' ? TST_MOUSE : TST_JOY, atoi(arg), NULL);
            c = &tst_cmds[tst_ncmds - 1];
            c->line = c->n = c->s = 0;
            sscanf(buf, "%*d %*s %*s %d %d %d", &c->line, &c->n, &c->s);
        }
        else if (n >= 3 && !strcmp(cmd, "chat"))
        {
            char text[200], what[300];
            if (sscanf(buf, "%*d %*s %*d %199s", text) != 1)
                I_Error("chat: no text");
            snprintf(what, sizeof(what), "chat %s", text);
            TST_Add(frame, TST_CALL, 0, what);
            tst_cmds[tst_ncmds - 1].n = atoi(arg);
        }
        else if (n >= 3 && !strcmp(cmd, "frags"))
        {
            TST_Add(frame, TST_CALL, 0, "frags");
            tst_cmds[tst_ncmds - 1].n = atoi(arg);
        }
        else if (n >= 3 && (!strcmp(cmd, "hurt") || !strcmp(cmd, "wake")))
        {
            tst_cmd_t *c;
            TST_Add(frame, TST_CALL, 0, cmd);
            c = &tst_cmds[tst_ncmds - 1];
            c->line = atoi(arg);
            c->n = 0;
            sscanf(buf, "%*d %*s %*s %d", &c->n);
        }
        else if (n >= 3 && !strcmp(cmd, "spawn"))
        {
            int t = 0, d = 0;
            if (sscanf(buf, "%*d %*s %d %d", &t, &d) < 2)
            {
                I_Error("%s:%d: spawn: expected a type and a distance", file, line);
            }
            TST_Add(frame, TST_CALL, 0, "spawn");
            tst_cmds[tst_ncmds - 1].n = t;
            tst_cmds[tst_ncmds - 1].line = d;
        }
        else if (n >= 3 && !strcmp(cmd, "use"))
        {
            int l = 0, k = 0;
            if (sscanf(buf, "%*d %*s %d %d", &l, &k) < 2)
            {
                I_Error("%s:%d: use: expected a line and a special", file, line);
            }
            TST_Add(frame, TST_CALL, 0, "use");
            tst_cmds[tst_ncmds - 1].line = l;
            tst_cmds[tst_ncmds - 1].n = k;
        }
        else if (n >= 3 && !strcmp(cmd, "call"))
        {
            int l = 0, k = 0;
            if (sscanf(buf, "%*d %*s %*s %d %d", &l, &k) < 1)
            {
                I_Error("%s:%d: call: expected a line", file, line);
            }
            TST_Add(frame, TST_CALL, 0, arg);
            tst_cmds[tst_ncmds - 1].line = l;
            tst_cmds[tst_ncmds - 1].n = k;
        }
        else
        {
            I_Error("%s:%d: invalid command", file, line);
        }
    }

    fclose(f);
}

// The keys that the script holds down, posted again after a reload:
// loading a level forgets them (G_DoLoadLevel), as a load from the menu
// does, and the test of the save is about the game, not the input.

static boolean tst_held[256];
static boolean tst_repost = false;

// Input: the events of the script whose frame is the current one.
// The engine calls I_StartTic once per frame, except during a screen
// wipe, when it reads no input: an event that falls in a wipe is posted
// at the first frame after it.

void I_StartTic (void)
{
    int i;

    if (tst_repost)
    {
        tst_repost = false;

        for (i = 0; i < 256; i++)
        {
            if (tst_held[i])
            {
                event_t ev = { ev_keydown, i, i, i, 0, 0 };
                D_PostEvent(&ev);
            }
        }
    }

    for (i = 0; i < tst_ncmds; i++)
    {
        tst_cmd_t *cmd = &tst_cmds[i];

        if (cmd->frame > tst_frame || cmd->frame < 0)
        {
            continue;
        }

        if (cmd->kind == TST_DOWN || cmd->kind == TST_UP)
        {
            event_t ev;

            ev.type = (cmd->kind == TST_DOWN) ? ev_keydown : ev_keyup;
            ev.data1 = cmd->key;    // the key, as the game sees it
            ev.data2 = cmd->key;    // the key, as text typed in a menu
            ev.data3 = cmd->key;
            ev.data4 = 0;
            ev.data5 = 0;
            D_PostEvent(&ev);
            tst_held[cmd->key & 255] = (cmd->kind == TST_DOWN);
            cmd->frame = -1;        // done
        }
        else if (cmd->kind == TST_MOUSE || cmd->kind == TST_JOY)
        {
            event_t ev = { cmd->kind == TST_MOUSE ? ev_mouse : ev_joystick,
                           cmd->key, cmd->line, cmd->n, cmd->s, 0 };
            D_PostEvent(&ev);
            cmd->frame = -1;        // done
        }
    }
}

// The checksums (FNV-1a, 32 bits).

static unsigned int tst_sum;

static void TST_Sum (const void *data, size_t len)
{
    const byte *p = data;
    size_t i;

    for (i = 0; i < len; i++)
    {
        tst_sum = (tst_sum ^ p[i]) * 16777619u;
    }
}

static void TST_SumInt (int v)
{
    TST_Sum(&v, sizeof(v));
}

// The program in Atmos keeps the players (game/players.atm): it writes
// them whole to C before a sum, and takes what a script sets on them
// (typed: a character of the player 1; else the frags of this one
// against the player 1). The engine all in C has none of these.
extern void TST_Players (void) __attribute__((weak));
extern void TST_Player (int typed, int value) __attribute__((weak));
// The same of the things (game/objs.atm).
extern void TST_Things (void) __attribute__((weak));
// A special that a script gives to a line, or to a sector (game/world.atm).
extern void TST_Special (int line, int sector, int special) __attribute__((weak));
// A special of the program that a line starts, by its name in the script.
extern void TST_Start (const char* f, int line, int n) __attribute__((weak));
#pragma weak EV_BuildStairs
#pragma weak EV_CeilingCrushStop
#pragma weak EV_DoCeiling
#pragma weak EV_DoDoor
#pragma weak EV_DoFloor
#pragma weak EV_DoPlat
#pragma weak EV_StopPlat
#pragma weak EV_Teleport

static void TST_Type (int c)
{
    if (TST_Player != NULL) TST_Player(1, c); else players[1].cmd.chatchar = c;
}

static unsigned int TST_SumSim (void)
{
    thinker_t *th;
    int i, j;

    tst_sum = 2166136261u;

    if (gamestate != GS_LEVEL)
    {
        return tst_sum;
    }

    // TST_THINGS=<frame> in the environment: the things of that frame go to
    // stderr, to find what differs
    const char *log = getenv("TST_THINGS");
    boolean show = log != NULL && atoi(log) == tst_frame;

    if (TST_Things != NULL) TST_Things();
    for (th = P_FirstThinker(); th != NULL; th = P_NextThinker(th))
    {
        if (th->function.acp1 == (actionf_p1) P_MobjThinker)
        {
            mobj_t *mo = (mobj_t *) th;

            if (show)
            {
                fprintf(stderr, "THING %d at %d %d %d angle %x mom %d %d %d health %d flags %x tics %d row %d\n",
                        mo->type, mo->x, mo->y, mo->z, mo->angle, mo->momx, mo->momy, mo->momz,
                        mo->health, mo->flags, mo->tics, (int) (mo->state - states));
            }

            TST_SumInt(mo->type);
            TST_SumInt(mo->x);
            TST_SumInt(mo->y);
            TST_SumInt(mo->z);
            TST_SumInt(mo->angle);
            TST_SumInt(mo->momx);
            TST_SumInt(mo->momy);
            TST_SumInt(mo->momz);
            TST_SumInt(mo->health);
            TST_SumInt(mo->flags);
            TST_SumInt(mo->tics);
            TST_SumInt(mo->state - states);
        }
    }

    for (i = 0; i < numsectors; i++)
    {
        TST_SumInt(sectors[i].floorheight);
        TST_SumInt(sectors[i].ceilingheight);
        TST_SumInt(sectors[i].lightlevel);
        TST_SumInt(sectors[i].special);
        TST_SumInt(sectors[i].floorpic);
    }

    // the walls: what the switches, the buttons and the scrolling walls
    // change, and the specials that a line loses when it is used
    for (i = 0; i < numsides; i++)
    {
        TST_SumInt(sides[i].textureoffset);
        TST_SumInt(sides[i].rowoffset);
        TST_SumInt(sides[i].toptexture);
        TST_SumInt(sides[i].midtexture);
        TST_SumInt(sides[i].bottomtexture);
    }

    for (i = 0; i < numlines; i++)
    {
        TST_SumInt(lines[i].special);
    }

    if (TST_Players != NULL) TST_Players();
    for (i = 0; i < MAXPLAYERS; i++)
    {
        player_t *p = &players[i];

        if (!playeringame[i])
        {
            continue;
        }

        TST_SumInt(p->playerstate);
        TST_SumInt(p->health);
        TST_SumInt(p->armorpoints);
        TST_SumInt(p->armortype);
        TST_SumInt(p->readyweapon);
        TST_SumInt(p->pendingweapon);
        TST_SumInt(p->viewz);
        TST_SumInt(p->killcount);
        TST_SumInt(p->itemcount);
        TST_SumInt(p->secretcount);
        TST_Sum(p->ammo, sizeof(p->ammo));
        TST_Sum(p->weaponowned, sizeof(p->weaponowned));
        TST_Sum(p->cards, sizeof(p->cards));
        TST_Sum(p->powers, sizeof(p->powers));

        for (j = 0; j < NUMPSPRITES; j++)
        {
            pspdef_t *psp = &p->psprites[j];

            TST_SumInt(psp->state ? psp->state - states : -1);
            TST_SumInt(psp->tics);
            TST_SumInt(psp->sx);
            TST_SumInt(psp->sy);
        }
    }

    return tst_sum;
}

static unsigned int TST_SumScreen (void)
{
    tst_sum = 2166136261u;
    TST_Sum(I_VideoBuffer, SCREENWIDTH * SCREENHEIGHT);
    TST_Sum(tst_palette, sizeof(tst_palette));
    return tst_sum;
}

static void TST_Shot (const char *file)
{
    FILE *f = fopen(file, "wb");
    int i;

    if (f == NULL)
    {
        I_Error("%s: cannot write the screen", file);
    }

    fprintf(f, "P6\n%d %d\n255\n", SCREENWIDTH, SCREENHEIGHT);

    for (i = 0; i < SCREENWIDTH * SCREENHEIGHT; i++)
    {
        fwrite(&tst_palette[3 * I_VideoBuffer[i]], 1, 3, f);
    }

    fclose(f);
}

// The save of the program as data (game/save.atm), if this is the
// program (the engine all in C has none).
void TST_Dump (const char* file) __attribute__((weak));
void TST_Reload_Data (void) __attribute__((weak));

// The reload: the steps of G_DoSaveGame and G_DoLoadGame, with no
// message, no file of a slot, and no screen wipe.

// The save of C is not in the program, which has TST_Reload_Data.
#pragma weak P_WriteSaveGameHeader
#pragma weak P_ArchivePlayers
#pragma weak P_ArchiveWorld
#pragma weak P_ArchiveThinkers
#pragma weak P_ArchiveSpecials
#pragma weak P_WriteSaveGameEOF
#pragma weak P_ReadSaveGameHeader
#pragma weak P_UnArchivePlayers
#pragma weak P_UnArchiveWorld
#pragma weak P_UnArchiveThinkers
#pragma weak P_UnArchiveSpecials
#pragma weak P_ReadSaveGameEOF
#pragma weak save_stream
#pragma weak savegame_error

static void TST_Reload (void)
{
    char *file = P_TempSaveGameFile();
    gamestate_t wipe = wipegamestate;
    int time;

    if (gamestate != GS_LEVEL)
    {
        return;
    }

    // the program saves as data (game/save.atm): its own reload, which
    // keeps the input and the automap as they are (it loads no level)
    if (TST_Reload_Data != NULL)
    {
        TST_Reload_Data();
        return;
    }

    save_stream = fopen(file, "wb");
    if (save_stream == NULL)
    {
        I_Error("%s: cannot write the save", file);
    }
    savegame_error = false;
    P_WriteSaveGameHeader("reload");
    P_ArchivePlayers();
    P_ArchiveWorld();
    P_ArchiveThinkers();
    P_ArchiveSpecials();
    P_WriteSaveGameEOF();
    fclose(save_stream);

    save_stream = fopen(file, "rb");
    if (save_stream == NULL || !P_ReadSaveGameHeader())
    {
        I_Error("%s: cannot read the save", file);
    }
    time = leveltime;
    G_InitNew(gameskill, gameepisode, gamemap);
    leveltime = time;
    P_UnArchivePlayers();
    P_UnArchiveWorld();
    P_UnArchiveThinkers();
    P_UnArchiveSpecials();
    if (!P_ReadSaveGameEOF())
    {
        I_Error("%s: bad save", file);
    }
    fclose(save_stream);
    remove(file);

    wipegamestate = wipe;
    tst_repost = true;

    // A load of the game happens inside a tic (G_Ticker), whose
    // AM_Ticker then sees the map closed (by G_InitNew) before any more
    // input; this one happens after the tic, so it does the same. In C
    // it does nothing with the map closed.
    AM_Ticker();
}


// A call of the script, as a line with that special would make it.
static void TST_Call (tst_cmd_t* cmd)
{
    line_t* l;

    if (gamestate != GS_LEVEL)
    {
        return;
    }
    if (!strncmp(cmd->file, "dump ", 5))
    {
        if (TST_Dump != NULL) TST_Dump(cmd->file + 5);
        return;
    }
    if (!strncmp(cmd->file, "chat ", 5))
    {
        playeringame[1] = true;
        TST_Type(cmd->n);
        HU_Ticker();
        for (const char* c = cmd->file + 5; ; c++)
        {
            TST_Type(*c == '_' ? ' ' : *c == '<' ? KEY_BACKSPACE
                     : *c == '\0' ? KEY_ENTER : *c);
            HU_Ticker();
            if (*c == '\0') break;
        }
        playeringame[1] = false;
        return;
    }
    if (!strcmp(cmd->file, "hurt") || !strcmp(cmd->file, "wake"))
    {
        // the things of now, and not the ones that a death makes
        static mobj_t* them[1024];
        int n = 0;
        thinker_t* th;
        mobj_t* pmo = players[consoleplayer].mo;
        if (TST_Things != NULL) TST_Things();
        for (th = P_FirstThinker(); th != NULL && n < 1024; th = P_NextThinker(th))
        {
            mobj_t* mo = (mobj_t*) th;
            if (th->function.acp1 == (actionf_p1) P_MobjThinker
                && mo->type == cmd->line && mo->health > 0)
                them[n++] = mo;
        }
        for (int i = 0; i < n; i++)
        {
            if (TST_Things != NULL) TST_Things();
            if (cmd->file[0] == 'w') P_NoiseAlert(pmo, them[i]);
            else if (them[i]->health > 0) P_DamageMobj(them[i], pmo, pmo, cmd->n);
        }
        return;
    }
    if (!strcmp(cmd->file, "frags"))
    {
        if (TST_Player != NULL) TST_Player(0, cmd->n);
        else players[consoleplayer].frags[1] = cmd->n;
        return;
    }
    if (!strcmp(cmd->file, "here"))
    {
        sector_t* sec = players[consoleplayer].mo->subsector->sector;
        if (TST_Special != NULL) TST_Special(-1, sec - sectors, cmd->n);
        else sec->special = cmd->n;
        return;
    }
    if (!strcmp(cmd->file, "spawn"))
    {
        mobj_t* pmo = players[consoleplayer].mo;
        int an = pmo->angle >> ANGLETOFINESHIFT;
        P_SpawnMobj(pmo->x + cmd->line * finecosine[an],
                    pmo->y + cmd->line * finesine[an], ONFLOORZ, cmd->n);
        return;
    }
    if (cmd->line < 0 || cmd->line >= numlines)
    {
        I_Error("call: no line %d", cmd->line);
    }
    l = &lines[cmd->line];

    if (TST_Start != NULL && strcmp(cmd->file, "use")) TST_Start(cmd->file, cmd->line, cmd->n);
    else if (!strcmp(cmd->file, "ceiling"))  EV_DoCeiling(l, cmd->n);
    else if (!strcmp(cmd->file, "ceilstop")) EV_CeilingCrushStop(l);
    else if (!strcmp(cmd->file, "plat"))     EV_DoPlat(l, cmd->n, 0);
    else if (!strcmp(cmd->file, "platstop")) EV_StopPlat(l);
    else if (!strcmp(cmd->file, "door"))     EV_DoDoor(l, cmd->n);
    else if (!strcmp(cmd->file, "floor"))    EV_DoFloor(l, cmd->n);
    else if (!strcmp(cmd->file, "stairs"))   EV_BuildStairs(l, cmd->n);
    else if (!strcmp(cmd->file, "tele"))     EV_Teleport(l, cmd->n, players[consoleplayer].mo);
    else if (!strcmp(cmd->file, "use"))
    {
        if (TST_Special != NULL) TST_Special(cmd->line, -1, cmd->n);
        else l->special = cmd->n;
        P_UseSpecialLine(players[consoleplayer].mo, l, 0);
    }
    else I_Error("call: unknown %s", cmd->file);
}

// The sound of a frame: what the game asked of the device (i_sound.c),
// summed; the trace shows it, and it starts again at each frame. With
// TST_SOUNDLOG in the environment, each call goes to stderr too.
static unsigned int tst_sound = 2166136261u;

void TST_Sound (int what, int a, int b, int c, int d)
{
    int v[5] = { what, a, b, c, d };
    if (getenv("TST_SOUNDLOG")) fprintf(stderr, "SND %d %d %d %d %d\n", what, a, b, c, d);
    unsigned char *p = (unsigned char *) v;
    for (int i = 0; i < (int) sizeof(v); i++)
    {
        tst_sound = (tst_sound ^ p[i]) * 16777619u;
    }
}

// The end of a frame.

void I_FinishUpdate (void)
{
    boolean quit = false;
    int i;

    if (tst_trace != NULL)
    {
        mobj_t *mo = players[consoleplayer].mo;
        if (TST_Things != NULL) TST_Things();
        boolean in = (gamestate == GS_LEVEL) && (mo != NULL);

        fprintf(tst_trace, "%d %d %d %d %d %08x %08x %d %d %d %08x\n",
                tst_frame, gametic, (int) gamestate,
                rndindex, prndindex, TST_SumSim(), TST_SumScreen(),
                in ? mo->x >> FRACBITS : 0,
                in ? mo->y >> FRACBITS : 0,
                in ? (int) (mo->angle / (ANG90 / 90)) : 0,
                tst_sound);
        tst_sound = 2166136261u;
    }

    for (i = 0; i < tst_ncmds; i++)
    {
        tst_cmd_t *cmd = &tst_cmds[i];

        if (cmd->frame != tst_frame)
        {
            continue;
        }

        if (cmd->kind == TST_SHOT)
        {
            TST_Shot(cmd->file);
        }
        else if (cmd->kind == TST_QUIT)
        {
            quit = true;
        }
        else if (cmd->kind == TST_RELOAD)
        {
            TST_Reload();
        }
        else if (cmd->kind == TST_CALL)
        {
            TST_Call(cmd);
        }
    }

    tst_frame++;
    tst_clock += tst_tics;

    if (quit)
    {
        I_Quit();
    }
}

static void TST_Close (void)
{
    if (tst_trace != NULL)
    {
        fclose(tst_trace);
        tst_trace = NULL;
    }
}

void I_InitGraphics (void)
{
    int p;

    I_VideoBuffer = Z_Malloc(SCREENWIDTH * SCREENHEIGHT * sizeof(*I_VideoBuffer),
                             PU_STATIC, NULL);
    memset(I_VideoBuffer, 0, SCREENWIDTH * SCREENHEIGHT * sizeof(*I_VideoBuffer));
    memset(tst_palette, 0, sizeof(tst_palette));

    singletics = true;

    p = M_CheckParmWithArgs("-tst-tics", 1);

    if (p > 0)
    {
        tst_tics = atoi(myargv[p + 1]);

        if (tst_tics < 1)
        {
            I_Error("-tst-tics: %s: not a number of tics", myargv[p + 1]);
        }

        singletics = tst_tics == 1;
    }

    p = M_CheckParmWithArgs("-tst-script", 1);

    if (p > 0)
    {
        TST_Load(myargv[p + 1]);
    }

    p = M_CheckParmWithArgs("-tst-trace", 1);

    if (p > 0)
    {
        tst_trace = fopen(myargv[p + 1], "w");

        if (tst_trace == NULL)
        {
            I_Error("%s: cannot write the trace", myargv[p + 1]);
        }

        I_AtExit(TST_Close, true);
    }
}
