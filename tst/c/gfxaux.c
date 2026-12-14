/* The oracle of tst/gfxaux.atm: c/src/gfxaux.c on the small images of the
   LBX files of MOO1: drawn off the screen, changed, and drawn to a screen
   of 320x200, straight, cut and rotated, one line per step with a sum of
   the pixels. Not part of the port.
   usage: gfxaux DATADIR */
#include <stdio.h>
#include <string.h>
#include "gfxaux.h"
#include "lbx.h"
#include "lbxfont.h"
#include "lbxgfx.h"
#include "lbxpal.h"
#include "os.h"
#include "types.h"

#define W 320
#define H 200

static uint8_t buf[W * H];

void hw_log_message(const char *msg) { fputs(msg, stdout); }
void hw_log_warning(const char *msg) { fputs(msg, stdout); }
void hw_log_error(const char *msg) { fputs(msg, stdout); }
uint8_t *hw_video_get_buf(void) { return buf; }
void hw_video_set_palette(const uint8_t *pal, int first, int num) { }
int64_t hw_get_time_us(void) { return 0; }

static unsigned sum_bytes(const uint8_t *p, int n)
{
    unsigned sum = 0;
    for (int i = 0; i < n; ++i) {
        sum = (sum * 31 + p[i]) & 0xffffff;
    }
    return sum;
}

static unsigned sum_aux(const struct gfx_aux_s *a)
{
    return sum_bytes(a->data, a->w * a->h);
}

static void fill(int k)
{
    for (int i = 0; i < W * H; ++i) {
        buf[i] = (i * 7 + k) & 0xff;
    }
}

/* the same test of tst/c/gfx.c, for an image that fits the screen */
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

static const int scales[][2] = { { 50, 50 }, { 150, 120 }, { 80, 130 }, { 200, 50 }, { 0, 100 }, { 33, 250 } };
static const uint8_t ctbl[5] = { 0x10, 0x20, 0x30, 0x40, 0x50 };
/* lines of the rotation: from the centre, to an end */
static const int rot[][2] = { { 40, 0 }, { 40, 7 }, { 30, 30 }, { 7, 40 }, { 0, 40 }, { -20, 35 }, { -40, 3 }, { -30, -30 }, { 10, -40 }, { 45, -12 } };

int main(int argc, char **argv)
{
    struct gfx_aux_s a = { 0 }, b = { 0 }, c = { 0 };
    int k = 0;
    setvbuf(stdout, NULL, _IOLBF, 0);
    os_set_path_data(argv[1]);
    lbxfile_init();
    lbxpal_init();
    lbxfont_init();
    lbxpal_select(0, -1, 0);
    lbxpal_build_colortables();
    for (lbxfile_e f = 0; f < LBXFILE_NUM; ++f) {
        if (lbxfile_type(f) != 0) {
            continue;
        }
        int n = lbxfile_num_items(f);
        for (int i = 0; i < n; ++i) {
            uint32_t len;
            uint8_t *p = lbxfile_item_get_with_len(f, i, &len);
            if (!is_image(p, len) || ((lbxgfx_get_w(p) * lbxgfx_get_h(p)) > 3000)) {
                lbxfile_item_release(f, p);
                continue;
            }
            int w = lbxgfx_get_w(p), h = lbxgfx_get_h(p), frames = lbxgfx_get_frames(p);
            lbxgfx_set_new_frame(p, (k * 3) % frames);
            gfx_aux_draw_frame_to(p, &a);
            printf("%s %i w %i h %i indep %i frame %i/%i: %u next %i\n", lbxfile_name(f), i, w, h, lbxgfx_get_indep(p), a.frame, frames, sum_aux(&a), lbxgfx_get_frame(p));
            gfx_aux_copy(&b, &a);
            gfx_aux_flipx(&b);
            printf("  flip %u\n", sum_aux(&b));
            for (int s = 0; s < 6; ++s) {
                gfx_aux_copy(&b, &a);
                gfx_aux_scale(&b, scales[s][0], scales[s][1]);
                printf("  scale %i %i: %ix%i %u\n", scales[s][0], scales[s][1], b.w, b.h, sum_aux(&b));
            }
            gfx_aux_copy(&b, &a);
            gfx_aux_color_replace(&b, b.data[(b.w * b.h) / 2], 0x77);
            printf("  replace %u\n", sum_aux(&b));
            gfx_aux_color_non0(&b, 0x33);
            printf("  non0 %u\n", sum_aux(&b));
            gfx_aux_copy(&b, &a);
            gfx_aux_recolor_ctbl(&b, ctbl, 1 + k % 5);
            printf("  recolor %u\n", sum_aux(&b));
            gfx_aux_copy(&c, &a);
            gfx_aux_scale(&c, 70, 60);
            gfx_aux_flipx(&c);
            gfx_aux_overlay(3, 4, &b, &c);
            printf("  overlay %u\n", sum_aux(&b));
            gfx_aux_overlay(-5, -3, &b, &c);
            printf("  overlay neg %u\n", sum_aux(&b));
            gfx_aux_overlay_clear_unused(w / 3, -1, &b, &c);
            printf("  clear %u\n", sum_aux(&b));
            gfx_aux_draw_cloak(&b, (k * 17) % 101, k * 1234);
            printf("  cloak %u\n", sum_aux(&b));
            fill(k);
            int x = (k * 37) % (W - w + 1), y = (k * 23) % (H - h + 1);
            gfx_aux_draw_frame_from(x, y, &a, W, 1);
            printf("  from %u\n", sum_bytes(buf, W * H));
            gfx_aux_draw_frame_from_limit(x - 4, y - 3, &b, x, y, x + w / 2, y + h - 2, W, 1);
            printf("  limit %u\n", sum_bytes(buf, W * H));
            gfx_aux_draw_frame_from_limit(310, 190, &a, 0, 0, W - 1, H - 1, W, 1);
            printf("  limit corner %u\n", sum_bytes(buf, W * H));
            /* C clips the rotation by lx0 * pitch, not by the rows: kept
               to images whose rotation stays in the screen; a tiny image
               stretched over a long line writes out of it too */
            for (int r = 0; (r < 10) && (h <= 30) && (w >= 20) && (w <= 60); ++r) {
                int x0 = 160 - rot[r][0] / 2, y0 = 100 - rot[r][1] / 2;
                fill(k + r);
                gfx_aux_draw_frame_from_rotate_limit(x0, y0, x0 + rot[r][0], y0 + rot[r][1], &a, 20, 20, 300, 180, W, 1);
                printf("  rot %i %u\n", r, sum_bytes(buf, W * H));
            }
            ++k;
            lbxfile_item_release(f, p);
        }
        lbxfile_item_release_file(f);
    }
    gfx_aux_setup_wh(&a, 10, 7);
    printf("setup %ix%i %u\n", a.w, a.h, sum_aux(&a));
    gfx_aux_free(&a);
    gfx_aux_free(&b);
    gfx_aux_free(&c);
    lbxfont_shutdown();
    lbxpal_shutdown();
    lbxfile_shutdown();
    return 0;
}
