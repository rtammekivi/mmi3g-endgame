/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fy_bits;

unsigned int fy_u1(fy_bits *b) __asm__("FUN_081dada0");
unsigned int fy_ue(fy_bits *b) __asm__("FUN_081db060");

struct fy_reorder {
    unsigned int idc;
    unsigned int abs_diff_pic_num_minus1;
    unsigned int long_term_pic_num;
};

struct fy_slice {
    int x0;
    int x4;
    int slice_type;
    char pad0[100 - 12];
    int reorder_l0;
    int reorder_l1;
    fy_reorder l0[32];
    fy_reorder l1[32];
};

struct fy_parser;

static inline fy_bits *fy_bs(fy_parser *p)
{
    return (fy_bits *)((char *)p + 0x7e0c);
}

void fy_ref_pic_list_reordering(fy_parser *p, fy_slice *s) __asm__("FUN_081d03c0");

void fy_ref_pic_list_reordering(fy_parser *p, fy_slice *s)
{
    if (s->slice_type != 2 && s->slice_type != 4) {
        s->reorder_l0 = fy_u1(fy_bs(p));
        if (s->reorder_l0) {
            int i = 0;
            do {
                s->l0[i].idc = fy_ue(fy_bs(p));
                if (s->l0[i].idc == 0 || s->l0[i].idc == 1)
                    s->l0[i].abs_diff_pic_num_minus1 = fy_ue(fy_bs(p));
                else if (s->l0[i].idc == 2)
                    s->l0[i].long_term_pic_num = fy_ue(fy_bs(p));
            } while (s->l0[i++].idc != 3);
        }
    }
    if (s->slice_type == 1) {
        s->reorder_l1 = fy_u1(fy_bs(p));
        if (s->reorder_l1) {
            int i = 0;
            do {
                s->l1[i].idc = fy_ue(fy_bs(p));
                if (s->l1[i].idc == 0 || s->l1[i].idc == 1)
                    s->l1[i].abs_diff_pic_num_minus1 = fy_ue(fy_bs(p));
                else if (s->l1[i].idc == 2)
                    s->l1[i].long_term_pic_num = fy_ue(fy_bs(p));
            } while (s->l1[i].idc != 3);
        }
    }
}
