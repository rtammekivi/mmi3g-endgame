/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#include "nv_sei_film_grain.h"

struct hf_film_grain {
    int x0;
    unsigned int b0 : 7;
    unsigned char present : 1;
    unsigned int b8 : 7;
    unsigned char x_a38 : 1;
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

int hf_sei::GetFilmGrain(hf_film_grain *o)
{
    int c, i, j;
    if (!o || !done)
        return 0;
    o->present = (fg_x_a74 && fg_x_bac);
    o->x_a38 = fg_x_a38;
    o->model_id = model_id;
    o->colour_desc = fg_colour_desc;
    o->depth_luma = depth_luma;
    o->depth_chroma = depth_chroma;
    o->full_range = fg_full_range;
    o->primaries = fg_primaries;
    o->transfer = fg_transfer;
    o->matrix = fg_matrix;
    o->blending_mode = blending_mode;
    o->log2_scale = log2_scale;
    for (c = 0; c < 4; c++) {
        o->comp_present[c] = comp_present[c];
        o->num_intervals[c] = num_intervals[c];
        o->num_values[c] = num_values[c];
    }
    for (c = 0; c < 3; c++) {
        for (i = 0; i < 16; i++) {
            o->lower[c][i] = lower[c][i];
            o->upper[c][i] = upper[c][i];
            for (j = 0; j < 4; j++)
                o->comp_value[c][i][j] = comp_value[c][i][j];
        }
    }
    done = 0;
    return 0;
}
