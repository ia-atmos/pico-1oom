/* The oracle of tst/gfx.atm: c/src/lbxpal.c, lbxgfx.c and lbxfont.c
   drawing into a buffer of 320x200, one line per step with a sum of the
   pixels it touched (and of the palette). Not part of the port.
   usage: gfx DATADIR */
#include <stdio.h>
#include <string.h>
#include "lbx.h"
#include "lbxfont.h"
#include "lbxgfx.h"
#include "lbxpal.h"
#include "os.h"
#include "types.h"

#define W 320
#define H 200

static uint8_t buf[W * H];
static uint8_t hwpal[256 * 3];

void hw_log_message(const char *msg) { fputs(msg, stdout); }
void hw_log_warning(const char *msg) { fputs(msg, stdout); }
void hw_log_error(const char *msg) { fputs(msg, stdout); }
uint8_t *hw_video_get_buf(void) { return buf; }
void hw_video_set_palette(const uint8_t *pal, int first, int num) { memcpy(&hwpal[first * 3], pal, num * 3); }

static unsigned sum_bytes(const uint8_t *p, int n)
{
    unsigned sum = 0;
    for (int i = 0; i < n; ++i) {
        sum = (sum * 31 + p[i]) & 0xffffff;
    }
    return sum;
}

/* the pixels of the rectangle x0..x1, y0..y1 (inclusive, clamped) */
static unsigned sum_rect(int x0, int y0, int x1, int y1)
{
    unsigned sum = 0;
    if (x0 < 0) { x0 = 0; }
    if (y0 < 0) { y0 = 0; }
    if (x1 > (W - 1)) { x1 = W - 1; }
    if (y1 > (H - 1)) { y1 = H - 1; }
    for (int y = y0; y <= y1; ++y) {
        for (int x = x0; x <= x1; ++x) {
            sum = (sum * 31 + buf[y * W + x]) & 0xffffff;
        }
    }
    return sum;
}

static void fill(int k)
{
    for (int i = 0; i < W * H; ++i) {
        buf[i] = (i * 7 + k) & 0xff;
    }
}

static unsigned sum_pal(void)
{
    return sum_bytes(lbxpal_palette, sizeof(lbxpal_palette)) ^ (sum_bytes(lbxpal_update_flag, sizeof(lbxpal_update_flag)) << 1);
}

/* an item that has the header of an image whose frames lie in it */
static int is_image(const uint8_t *p, uint32_t len)
{
    if (len < 0x16) {
        return 0;
    }
    int w = lbxgfx_get_w(p), h = lbxgfx_get_h(p), n = lbxgfx_get_frames(p), n2 = lbxgfx_get_frames2(p);
    if ((w < 1) || (w > W) || (h < 1) || (h > H) || (n < 1) || (n > 200) || (n2 >= n) || (lbxgfx_get_format(p) > 1)) {
        return 0;
    }
    if ((0x16 + 4 * n) > len) {
        return 0;
    }
    for (int f = 0; f <= n; ++f) {
        uint32_t o = lbxgfx_get_frameoffs0(p, f);
        if ((o < (0x12 + 4 * (uint32_t)n)) || (o > len)) {
            return 0;
        }
        if ((f > 0) && (o < lbxgfx_get_frameoffs0(p, f - 1))) {
            return 0;
        }
    }
    if (lbxgfx_has_palette(p)) {
        uint32_t po = lbxgfx_get_paloffs(p);
        if ((po + 8) > len) {
            return 0;
        }
        uint32_t d = lbxgfx_get_paldataoffs(p), first = lbxgfx_get_palfirst(p), num = lbxgfx_get_palnum(p);
        if (((first + num) > 256) || ((d + num * 3) > len)) {
            return 0;
        }
    }
    return 1;
}

static void palettes(void)
{
    for (int i = 0; i < LBXPAL_NUM_PALETTES; ++i) {
        lbxpal_select(i, -1, 0);
        lbxpal_build_colortables();
        printf("pal %i sum %u ctbl %u\n", i, sum_pal(), sum_bytes(&lbxpal_colortable[0][0], sizeof(lbxpal_colortable)));
        lbxpal_update();
        printf("  update %u hw %u\n", sum_pal(), sum_bytes(hwpal, sizeof(hwpal)));
        lbxpal_select((i + 3) % LBXPAL_NUM_PALETTES, i * 20, i * 20 + 30);
        printf("  part %u\n", sum_pal());
        lbxpal_set_update_range(i * 7, i * 7 + 5);
        printf("  range %u closest %i %i %i\n", sum_pal(), lbxpal_find_closest(i * 6, 63 - i * 6, 20), lbxpal_find_closest(0, 0, 0), lbxpal_find_closest(63, 63, 63));
    }
    lbxpal_select(0, -1, 0);
    lbxpal_build_colortables();
    lbxpal_update();
}

static void images(void)
{
    int k = 0;
    for (lbxfile_e f = 0; f < LBXFILE_NUM; ++f) {
        if (lbxfile_type(f) != 0) {
            continue;
        }
        int n = lbxfile_num_items(f);
        for (int i = 0; i < n; ++i) {
            uint32_t len;
            uint8_t *p = lbxfile_item_get_with_len(f, i, &len);
            if (!is_image(p, len)) {
                printf("%s %i not an image\n", lbxfile_name(f), i);
                lbxfile_item_release(f, p);
                continue;
            }
            int w = lbxgfx_get_w(p), h = lbxgfx_get_h(p), frames = lbxgfx_get_frames(p);
            int x = ((W - w) / 2) + (k % 3) - 1, y = ((H - h) / 2) + (k % 5) - 2;
            if (x < 0) { x = 0; }
            if (y < 0) { y = 0; }
            if ((x + w) > W) { x = W - w; }
            if ((y + h) > H) { y = H - h; }
            printf("%s %i w %i h %i frames %i/%i fmt %i pal %i at %i,%i\n", lbxfile_name(f), i, w, h, frames, lbxgfx_get_frames2(p), lbxgfx_get_format(p), lbxgfx_has_palette(p), x, y);
            fill(k++);
            for (int fr = 0; fr < frames; ++fr) {
                lbxgfx_draw_frame_pal(x, y, p, W, 1);
                printf("  %i %u next %i pal %u\n", fr, sum_rect(x, y, x + w - 1, y + h - 1), lbxgfx_get_frame(p), sum_pal());
            }
            lbxgfx_set_new_frame(p, frames + k);
            printf("  new %i\n", lbxgfx_get_frame(p));
            if (lbxgfx_get_format(p) == 0) {
                int lx0 = x + w / 4, ly0 = y + h / 4, lx1 = x + (3 * w) / 4, ly1 = y + (3 * h) / 4;
                fill(k);
                lbxgfx_set_epage(p, 0);
                lbxgfx_set_new_frame(p, 0);
                for (int fr = 0; (fr < frames) && (fr < 4); ++fr) {
                    lbxgfx_draw_frame_offs(x, y, p, lx0, ly0, lx1, ly1, W, 1);
                    printf("  offs %i %u next %i\n", fr, sum_rect(x, y, x + w - 1, y + h - 1), lbxgfx_get_frame(p));
                }
                lbxgfx_draw_frame_offs_delay(x - w / 2, y + h / 3, false, p, 0, 0, W - 1, H - 1, W, 1);
                printf("  delay %u next %i\n", sum_rect(x - w / 2, y + h / 3, x + w / 2 - 1, y + h / 3 + h - 1), lbxgfx_get_frame(p));
            }
            lbxgfx_apply_colortable(x, y, x + w / 2, y + h / 2, k % 0x18, W, 1);
            printf("  ctbl %u\n", sum_rect(x, y, x + w - 1, y + h - 1));
            lbxfile_item_release(f, p);
        }
        lbxfile_item_release_file(f);
    }
}

static const char *texts[] = {
    "The quick brown fox jumps over the lazy dog 0123456789",
    " !\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~ ABCDEFGHIJKLMNOPQRSTUVWXYZ",
    "a\x01" "b\x02" "c\x03" "d\x04" "e\x02" "f\x03" "g",
    "cut\x15here",
    "tab\x0d\x28" "x\x14\x50" "y",
    "Moving the pointer over a star system shows its name; a long line of text that must be split into several lines by the width given\x14\x10" "and more after a tab stop, then the end.",
    "",
};

static void fonts(void)
{
    int k = 0;
    for (int fnt = 0; fnt < 7; ++fnt) {
        for (int c = 0; c < 0x11; c += 3) {
            int ti = 0;
            for (const char **t = texts; ti < 7; ++t, ++ti) {
                int x = (k * 13) % 60, y = 2 + (k * 7) % 150;
                fill(k);
                switch (k % 4) {
                    case 0: lbxfont_select(fnt, c, (c + 5) & 0xf, (c + 9) & 0xf); break;
                    case 1: lbxfont_select_set_12_1(fnt, c, c + 1, c + 2); break;
                    case 2: lbxfont_select_set_12_4(fnt, c, 2, 3); break;
                    default: lbxfont_select_set_12_5(fnt, c, 0x12, 1); break;
                }
                lbxfont_set_temp_color((k * 11) & 0xff);
                printf("font %i %i text %i h %i gap %i/%i w %i cw %i %i cur %i %i %i %i\n", fnt, c, ti,
                       lbxfont_get_height(), lbxfont_get_gap_h(), lbxfont_get_gap_w(), lbxfont_calc_str_width(*t),
                       lbxfont_get_char_w('W'), lbxfont_get_char_w('\x07'),
                       lbxfont_get_current_fontnum(), lbxfont_get_current_fonta2(), lbxfont_get_current_fonta2b(), lbxfont_get_current_fonta4());
                int r = lbxfont_print_str_normal(x, y, *t, W, 1);
                printf("  normal %i %u\n", r, sum_rect(0, 0, W - 1, H - 1));
                r = lbxfont_print_str_center(160, y + 12, *t, W, 1);
                r += lbxfont_print_str_right(310, y + 24, *t, W, 1);
                printf("  center right %i %u\n", r, sum_rect(0, 0, W - 1, H - 1));
                /* In C the width of a char past the right limit wraps in
                   an int8_t once the text runs 128 pixels beyond it: kept
                   out. */
                {
                    int tw = lbxfont_calc_str_width(*t);
                    r = 0;
                    if (((x - 5) + tw) < (200 + 120)) {
                        r += lbxfont_print_str_normal_limit(x - 5, y + 2, *t, 10, y + 4, 200, y + 9, W, 1);
                    }
                    if ((100 + tw / 2) < (160 + 120)) {
                        r += lbxfont_print_str_center_limit(100, y + 30, *t, 40, 0, 160, H - 1, W, 1);
                    }
                }
                printf("  limit %i %u\n", r, sum_rect(0, 0, W - 1, H - 1));
                /* In C a split text has room for 8 lines and writes past
                   them, and type 3 (justified) divides by zero on a line
                   with no space, and a word wider than the line repeats
                   until the bottom (text 1): kept out. */
                if (ti != 1) {
                    int line_h = lbxfont_get_height() + lbxfont_get_gap_h();
                    int maxw = 150 + k % 50;
                    int type = ((ti == 0) || (ti == 5)) ? (k % 4) : (k % 3);
                    lbxfont_print_str_split(x, 20, maxw, *t, type, W, 20 + 8 * line_h, 1);
                    printf("  split %u\n", sum_rect(0, 0, W - 1, H - 1));
                    /* and the height of an empty text reads s.y[-1] */
                    if ((ti != 5) && (ti != 6)) {
                        printf("  split h %i\n", lbxfont_calc_split_str_h(maxw, *t));
                    }
                }
                r = lbxfont_print_num_normal(5, 5, k * 37 - 50, W, 1);
                r += lbxfont_print_num_center(160, 5, k, W, 1);
                r += lbxfont_print_num_right(300, 5, -k, W, 1);
                r += lbxfont_print_range_right(300, 180, k, k * 3, W, 1);
                printf("  num %i %u\n", r, sum_rect(0, 0, W - 1, H - 1));
                ++k;
            }
        }
    }
    lbxfont_select(0, 0, 0, 0);
    lbxfont_set_gap_h(3);
    lbxfont_set_space_w(9);
    lbxfont_set_14_24(4, 5);
    lbxfont_select_subcolors(1);
    lbxfont_set_color0(7);
    lbxfont_set_color_c_n(9, 3);
    static const uint8_t cols[16] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
    lbxfont_set_colors_n(cols, 5);
    fill(1);
    int gap = lbxfont_get_gap_h(), w = lbxfont_calc_str_width(texts[0]);
    printf("set gap %i w %i %i\n", gap, w, lbxfont_print_str_normal(3, 3, texts[0], W, 1));
    lbxfont_set_colors(cols);
    int r = lbxfont_print_str_normal(3, 30, texts[1], W, 1);
    printf("  %i %u\n", r, sum_rect(0, 0, W - 1, H - 1));
}

int main(int argc, char **argv)
{
    os_set_path_data(argv[1]);
    lbxfile_init();
    lbxpal_init();
    printf("init %u hw %u\n", sum_pal(), sum_bytes(hwpal, sizeof(hwpal)));
    lbxfont_init();
    palettes();
    images();
    fonts();
    lbxfont_shutdown();
    lbxpal_shutdown();
    lbxfile_shutdown();
    return 0;
}
