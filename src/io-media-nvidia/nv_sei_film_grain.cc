/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#include "nv_sei_film_grain.h"

extern "C" void hf_sei_film_grain(hf_sei *t, int size) __asm__("FUN_08257d00");

void hf_sei_film_grain(hf_sei *t, int size)
{
    t->fg_cancel = hf_bs_un(t->bs, 1);
    if (t->fg_cancel)
        return;
    t->model_id = hf_bs_un(t->bs, 2);
    t->fg_colour_desc = hf_bs_un(t->bs, 1);
    if (t->fg_colour_desc) {
        t->depth_luma = hf_bs_un(t->bs, 3);
        t->depth_chroma = hf_bs_un(t->bs, 3);
        t->fg_full_range = hf_bs_un(t->bs, 1);
        t->fg_primaries = hf_bs_un(t->bs, 8);
        t->fg_transfer = hf_bs_un(t->bs, 8);
        t->fg_matrix = hf_bs_un(t->bs, 8);
    }
    t->blending_mode = hf_bs_un(t->bs, 2);
    t->log2_scale = hf_bs_un(t->bs, 4);
    int i, c;
    for (c = 0; c < 3; c++)
        t->comp_present[c] = hf_bs_un(t->bs, 1);
    for (c = 0; c < 3; c++) {
        if (t->comp_present[c]) {
            t->num_intervals[c] = hf_bs_un(t->bs, 8);
            t->num_values[c] = hf_bs_un(t->bs, 3);
            for (i = 0; i <= t->num_intervals[c]; i++) {
                t->lower[c][i] = hf_bs_un(t->bs, 8);
                t->upper[c][i] = hf_bs_un(t->bs, 8);
                for (int j = 0; j <= t->num_values[c]; j++)
                    t->comp_value[c][i][j] = hf_bs_se(t->bs);
            }
        }
    }
    t->fg_repetition = hf_bs_ue(t->bs);
    t->done = 1;
}
