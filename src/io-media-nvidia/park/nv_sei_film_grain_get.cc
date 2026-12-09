/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-rerun-cse-after-loop */
#include "../nv_sei_film_grain.h"

struct hf_film_grain {
    int x0;
    unsigned int b0 : 7;
    unsigned int present : 1;
    unsigned int b8 : 7;
    unsigned int x_a38 : 1;
    int x8[2];
    unsigned char model_id;
    unsigned char colour_desc;
    unsigned char depth_luma;
    unsigned char depth_chroma;
    unsigned char full_range;
    unsigned char primaries;
    unsigned char transfer;
    unsigned char matrix;
    unsigned char blending_mode;
    unsigned char log2_scale;
    unsigned char comp_present[4];
    unsigned char num_intervals[4];
    unsigned char num_values[4];
    unsigned char lower[3][16];
    unsigned char upper[3][16];
    short comp_value[3][16][8];
};

extern "C" int hf_sei_get_film_grain(hf_sei *t, hf_film_grain *o) __asm__("FUN_08258460");

int hf_sei_get_film_grain(hf_sei *t, hf_film_grain *o)
{
    if (!o || !t->done)
        { return 0; }
    unsigned char p = t->fg_x_a74 && t->fg_x_bac;
    o->present = p;
    o->x_a38 = t->fg_x_a38;
    o->model_id = t->model_id;
    o->colour_desc = t->fg_colour_desc;
    o->depth_luma = t->depth_luma;
    o->depth_chroma = t->depth_chroma;
    o->full_range = t->fg_full_range;
    o->primaries = t->fg_primaries;
    o->transfer = t->fg_transfer;
    o->matrix = t->fg_matrix;
    o->blending_mode = t->blending_mode;
    o->log2_scale = t->log2_scale;
    __asm__ volatile ("" : : "r" (t));
    for (int c = 0; c < 4; c++) {
        o->num_intervals[c] = t->num_intervals[c];
        o->comp_present[c] = t->comp_present[c];
        o->num_values[c] = t->num_values[c];
        __asm__ volatile ("" : : "r" (c));
    }
    for (int c = 0; c < 3; c++) {
        { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
        for (int i = 0; i < 16; i++) {
            o->lower[c][i] = t->lower[c][i];
            o->upper[c][i] = t->upper[c][i];
            for (int j = 0; j < 4; j++)
                { o->comp_value[c][i][j] = t->comp_value[c][i][j]; }
        }
    }
    t->done = 0;
    return 0;
}
