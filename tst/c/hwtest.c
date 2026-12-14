/* A hardware for the interface of 1993 (ui/classic) with no screen, the
   oracle of step g2: what the port must draw, frame by frame. Not part of
   the port.

   - The screen: 4 buffers of 320x200, as hw/sdl. Each frame shown
     (hw_video_draw_buf, hw_video_redraw_front) prints a line: its number,
     the clock, and sums of the pixels shown and of the palette.
   - The clock: fake, so the run is the same every time: only a poll
     (hw_event_handle) moves it, by POLL_US, so that the time, and a seed
     taken from it, depend on the polls and not on how often a loop reads
     the clock. POLL_US is the 12.5 ms that ui_delay_us_or_click waits
     before it polls, so that its wait goes on with no time read. The
     clock is not printed: how often the C polls is the busy wait of its
     loops, not what it shows.
   - The input: a script on the standard input, one event a line, given
     to the game by the first hw_event_handle once GAP frames were shown
     since the last event (2 by default), or once it polled IDLE_POLLS
     times with no frame shown (a screen that waits without drawing):
         key NAME [shift] [ctrl] [alt]   a key (pressed, released at the next poll)
         text C                          the keys of the characters of C
         move X Y                        the mouse to X, Y
         down [right] / up               a button pressed / released
         click X Y [right]               move, down, and up at the next event
         scroll N                        the wheel
         gap N                           the frames before each next event
         wait N                          N more frames before the next event
     NAME: a character (a, 7, /), or Return, Escape, Space, Backspace, Tab,
     Delete, Up, Down, Left, Right, Home, End, PageUp, PageDown, Insert,
     F1..F12, KP0..KP9. At the end of the script, END_FRAMES more frames
     (or IDLE_POLLS * 3 polls with no frame), then the run ends (exit 0).
   With HWTEST_SHOT=FILE, the last frame shown is written to FILE (PPM),
   to see what a script reached.

   Build: linked with the objects of a build of the C with the classic
   interface (c/build-classic), see tst/classic.sh. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cfg.h"
#include "hw.h"
#include "kbd.h"
#include "main.h"
#include "mouse.h"
#include "options.h"
#include "palette.h"
#include "types.h"

#define NUM_VIDEOBUF 4
#define END_FRAMES 30
#define IDLE_POLLS 100

const char *idstr_hw = "test";

const struct cmdline_options_s hw_cmdline_options[] = {
    { NULL, 0, NULL, NULL, NULL, NULL }
};

const struct cmdline_options_s hw_cmdline_options_extra[] = {
    { NULL, 0, NULL, NULL, NULL, NULL }
};

const struct cfg_items_s hw_cfg_items[] = {
    CFG_ITEM_END
};

const struct cfg_items_s hw_cfg_items_extra[] = {
    CFG_ITEM_END
};

#define POLL_US 12500

static int64_t now_us = 0;
static uint8_t *buf[NUM_VIDEOBUF];
static int bufi = 0;
static int bufw = 0, bufh = 0;
static int frame = 0;
static long frames_since = 0;   /* frames shown since the last event */
static long polls_idle = 0;     /* polls with no frame shown */
static long gap = 2;
static long extra_wait = 0;
static bool script_end = false;
static mookey_t key_up = MOO_KEY_UNKNOWN;   /* a key to release at the next poll */
static uint32_t key_up_mod = 0;
static bool click_up = false;               /* the button of a click to release */
static const char *text_rest = NULL;        /* the characters of `text` left */
static char text_buf[256];

/* -------------------------------------------------------------------------- */

static unsigned sum_bytes(const uint8_t *p, int n)
{
    unsigned sum = 0;
    for (int i = 0; i < n; ++i) {
        sum = (sum * 31 + p[i]) & 0xffffff;
    }
    return sum;
}

static int last_shown = 0;

static void shot(void)
{
    const char *fname = getenv("HWTEST_SHOT");
    FILE *f;
    if ((fname == NULL) || (buf[0] == NULL) || ((f = fopen(fname, "wb")) == NULL)) {
        return;
    }
    fprintf(f, "P6\n%i %i\n255\n", bufw, bufh);
    for (int i = 0; i < bufw * bufh; ++i) {
        const uint8_t *c = &ui_palette[buf[last_shown][i] * 3];
        for (int k = 0; k < 3; ++k) {
            fputc(palette_6bit_to_8bit(c[k]), f);
        }
    }
    fclose(f);
}

static void show(int bi, const char *what)
{
    last_shown = bi;
    ++frame;
    ++frames_since;
    polls_idle = 0;
    printf("%s %i: %u pal %u\n", what, frame, sum_bytes(buf[bi], bufw * bufh), sum_bytes(ui_palette, 256 * 3));
}

static const struct { const char *name; mookey_t key; } key_names[] = {
    { "Return", MOO_KEY_RETURN }, { "Escape", MOO_KEY_ESCAPE }, { "Space", MOO_KEY_SPACE },
    { "Backspace", MOO_KEY_BACKSPACE }, { "Tab", MOO_KEY_TAB }, { "Delete", MOO_KEY_DELETE },
    { "Up", MOO_KEY_UP }, { "Down", MOO_KEY_DOWN }, { "Left", MOO_KEY_LEFT }, { "Right", MOO_KEY_RIGHT },
    { "Home", MOO_KEY_HOME }, { "End", MOO_KEY_END }, { "PageUp", MOO_KEY_PAGEUP },
    { "PageDown", MOO_KEY_PAGEDOWN }, { "Insert", MOO_KEY_INSERT },
    { NULL, MOO_KEY_UNKNOWN }
};

static void press(mookey_t key, uint32_t mod, char c)
{
    kbd_add_keypress(key, mod, c);
    kbd_set_pressed(key, mod, true);
    key_up = key;
    key_up_mod = mod;
}

/* a character as the key that types it */
static void press_char(char c)
{
    if ((c >= 'A') && (c <= 'Z')) {
        press((mookey_t)(c - 'A' + 'a'), MOO_MOD_SHIFT, c);
    } else if (c == ' ') {
        press(MOO_KEY_SPACE, 0, ' ');
    } else {
        press((mookey_t)(unsigned char)c, 0, c);
    }
}

static void do_key(char *args)
{
    char *name = strtok(args, " \t\n");
    uint32_t mod = 0;
    mookey_t key = MOO_KEY_UNKNOWN;
    char c = 0;
    char *m;
    if (name == NULL) {
        return;
    }
    while ((m = strtok(NULL, " \t\n")) != NULL) {
        if (strcmp(m, "shift") == 0) {
            mod |= MOO_MOD_SHIFT;
        } else if (strcmp(m, "ctrl") == 0) {
            mod |= MOO_MOD_CTRL;
        } else if (strcmp(m, "alt") == 0) {
            mod |= MOO_MOD_ALT;
        }
    }
    if (name[1] == 0) {
        c = name[0];
        key = (mookey_t)(unsigned char)c;
        if ((c >= 'A') && (c <= 'Z')) {
            key = (mookey_t)(c - 'A' + 'a');
            mod |= MOO_MOD_SHIFT;
        }
        if ((mod & (MOO_MOD_CTRL | MOO_MOD_ALT)) != 0) {
            c = 0;
        }
    } else if ((name[0] == 'F') && (atoi(&name[1]) >= 1) && (atoi(&name[1]) <= 12)) {
        key = (mookey_t)(MOO_KEY_F1 + atoi(&name[1]) - 1);
    } else if ((strncmp(name, "KP", 2) == 0) && (name[2] >= '0') && (name[2] <= '9')) {
        key = (mookey_t)(MOO_KEY_KP0 + name[2] - '0');
        c = name[2];
    } else {
        for (int i = 0; key_names[i].name; ++i) {
            if (strcmp(name, key_names[i].name) == 0) {
                key = key_names[i].key;
            }
        }
        if (key == MOO_KEY_UNKNOWN) {
            fprintf(stderr, "hwtest: unknown key '%s'\n", name);
            exit(2);
        }
        if ((key == MOO_KEY_RETURN) || (key == MOO_KEY_ESCAPE) || (key == MOO_KEY_SPACE) || (key == MOO_KEY_BACKSPACE) || (key == MOO_KEY_TAB)) {
            c = (char)key;
        }
    }
    press(key, mod, c);
}

static void buttons(int b)
{
    mouse_set_buttons_from_hw(b);
}

/* the next line of the script; false at its end */
static bool next_event(void)
{
    char line[300];
    while (fgets(line, sizeof(line), stdin)) {
        char *cmd = strtok(line, " \t\n");
        char *rest = strtok(NULL, "\n");
        int x, y;
        if ((cmd == NULL) || (cmd[0] == '#')) {
            continue;
        }
        printf("> %s%s%s\n", cmd, rest ? " " : "", rest ? rest : "");
        if (strcmp(cmd, "key") == 0) {
            do_key(rest);
        } else if (strcmp(cmd, "text") == 0) {
            strncpy(text_buf, rest ? rest : "", sizeof(text_buf) - 1);
            text_rest = text_buf;
            press_char(*text_rest++);
            if (*text_rest == 0) {
                text_rest = NULL;
            }
        } else if (strcmp(cmd, "move") == 0) {
            sscanf(rest, "%i %i", &x, &y);
            mouse_set_xy_from_hw(x, y);
        } else if (strcmp(cmd, "down") == 0) {
            buttons((rest && strstr(rest, "right")) ? MOUSE_BUTTON_MASK_RIGHT : MOUSE_BUTTON_MASK_LEFT);
        } else if (strcmp(cmd, "up") == 0) {
            buttons(0);
        } else if (strcmp(cmd, "click") == 0) {
            sscanf(rest, "%i %i", &x, &y);
            mouse_set_xy_from_hw(x, y);
            buttons((rest && strstr(rest, "right")) ? MOUSE_BUTTON_MASK_RIGHT : MOUSE_BUTTON_MASK_LEFT);
            click_up = true;
        } else if (strcmp(cmd, "scroll") == 0) {
            mouse_set_scroll_from_hw(atoi(rest));
        } else if (strcmp(cmd, "gap") == 0) {
            gap = atol(rest);
            continue;
        } else if (strcmp(cmd, "wait") == 0) {
            extra_wait = atol(rest);
            continue;
        } else {
            fprintf(stderr, "hwtest: unknown event '%s'\n", cmd);
            exit(2);
        }
        return true;
    }
    return false;
}

/* -------------------------------------------------------------------------- */

int main(int argc, char **argv)
{
    setvbuf(stdout, NULL, _IOLBF, 0);
    return main_1oom(argc, argv);
}

int hw_early_init(void) { return 0; }
int hw_init(void) { return 0; }
void hw_shutdown(void) { }
void hw_opt_menu_make_page_video(void) { }
void hw_log_message(const char *msg) { fputs(msg, stdout); }
void hw_log_warning(const char *msg) { fputs(msg, stderr); }
void hw_log_error(const char *msg) { fputs(msg, stderr); }

int64_t hw_get_time_us(void)
{
    return now_us;
}

int hw_event_handle(void)
{
    now_us += POLL_US;
    ++polls_idle;
    if (key_up != MOO_KEY_UNKNOWN) {
        kbd_set_pressed(key_up, key_up_mod, false);
        key_up = MOO_KEY_UNKNOWN;
    }
    if (script_end) {
        if ((frames_since >= END_FRAMES) || (polls_idle >= (IDLE_POLLS * 3))) {
            printf("end\n");
            shot();
            exit(EXIT_SUCCESS);
        }
        return 0;
    }
    if ((frames_since < (gap + extra_wait)) && (polls_idle < IDLE_POLLS)) {
        return 0;
    }
    frames_since = 0;
    polls_idle = 0;
    extra_wait = 0;
    if (click_up) {
        click_up = false;
        printf("> up\n");
        buttons(0);
    } else if (text_rest) {
        press_char(*text_rest++);
        if (*text_rest == 0) {
            text_rest = NULL;
        }
    } else if (!next_event()) {
        script_end = true;
        frames_since = 0;
        printf("> end of script\n");
    }
    return 0;
}

void hw_textinput_start(void) { }
void hw_textinput_stop(void) { }
bool hw_kbd_set_repeat(bool enabled) { return true; }
void hw_mouse_set_xy(int mx, int my) { mouse_set_xy_from_hw(mx, my); }
int hw_icon_set(const uint8_t *data, const uint8_t *pal, int w, int h) { return 0; }

int hw_video_init(int w, int h)
{
    bufw = w;
    bufh = h;
    for (int i = 0; i < NUM_VIDEOBUF; ++i) {
        buf[i] = calloc(w * h, 1);
    }
    return 0;
}

void hw_video_set_palette(const uint8_t *pal, int first, int num) { ui_palette_set(pal, first, num); }
void hw_video_set_palette_color(int i, uint8_t r, uint8_t g, uint8_t b) { ui_palette_set_color(i, r, g, b); }
void hw_video_refresh_palette(void) { }
uint8_t *hw_video_get_buf(void) { return buf[bufi]; }
uint8_t *hw_video_get_buf_front(void) { return buf[bufi ^ 1]; }

uint8_t *hw_video_draw_buf(void)
{
    show(bufi, "frame");
    bufi ^= 1;
    return buf[bufi];
}

void hw_video_redraw_front(void) { show(bufi ^ 1, "front"); }
void hw_video_copy_buf(void) { memcpy(buf[bufi], buf[bufi ^ 1], bufw * bufh); }
void hw_video_copy_buf_out(uint8_t *p) { memcpy(p, buf[bufi], bufw * bufh); }
void hw_video_copy_back_to_page2(void) { memcpy(buf[2], buf[bufi], bufw * bufh); }
void hw_video_copy_back_from_page2(void) { memcpy(buf[bufi], buf[2], bufw * bufh); }
void hw_video_copy_back_to_page3(void) { memcpy(buf[3], buf[bufi], bufw * bufh); }
void hw_video_copy_back_from_page3(void) { memcpy(buf[bufi], buf[3], bufw * bufh); }

int hw_audio_music_init(int mus_index, const uint8_t *data, uint32_t len) { return 0; }
void hw_audio_music_release(int mus_index) { }
void hw_audio_music_play(int mus_index) { }
void hw_audio_music_fadeout(void) { }
void hw_audio_music_stop(void) { }
bool hw_audio_music_volume(int volume) { return true; }
int hw_audio_sfx_batch_start(int sfx_index_max) { return 0; }
int hw_audio_sfx_batch_end(void) { return 0; }
int hw_audio_sfx_init(int sfx_index, const uint8_t *data, uint32_t len) { return 0; }
void hw_audio_sfx_release(int sfx_index) { }
void hw_audio_sfx_play(int sfx_index) { }
void hw_audio_sfx_stop(void) { }
bool hw_audio_sfx_volume(int volume) { return true; }
