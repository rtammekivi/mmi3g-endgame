/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fy_bits;

unsigned int fy_u1(fy_bits *b) __asm__("FUN_081dada0");
unsigned int fy_ue(fy_bits *b) __asm__("FUN_081db060");

struct fy_mmco {
    unsigned int op;
    unsigned int diff_pic_nums_minus1;
    unsigned int long_term_pic_num;
    unsigned int long_term_frame_idx;
    unsigned int max_long_term_frame_idx_plus1;
};

struct fy_slice {
    char pad0[0x984];
    int no_output_of_prior_pics;
    int long_term_reference;
    int adaptive_marking;
    fy_mmco mmco[32];
    int has_mmco5;
    int nal_ref_idc;
    int nal_unit_type;
};

struct fy_parser;

static inline fy_bits *fy_bs(fy_parser *p)
{
    return (fy_bits *)((char *)p + 0x7e0c);
}

void fy_dec_ref_pic_marking(fy_parser *p, fy_slice *s) __asm__("FUN_081d0800");

void fy_dec_ref_pic_marking(fy_parser *p, fy_slice *s)
{
    if (s->nal_unit_type == 5) {
        s->no_output_of_prior_pics = fy_u1(fy_bs(p));
        s->long_term_reference = fy_u1(fy_bs(p));
    } else {
        s->adaptive_marking = fy_u1(fy_bs(p));
        if (s->adaptive_marking) {
            int i = 0;
            do {
                s->mmco[i].op = fy_ue(fy_bs(p));
                if (s->mmco[i].op == 1 || s->mmco[i].op == 3)
                    s->mmco[i].diff_pic_nums_minus1 = fy_ue(fy_bs(p));
                if (s->mmco[i].op == 2)
                    s->mmco[i].long_term_pic_num = fy_ue(fy_bs(p));
                if (s->mmco[i].op == 3 || s->mmco[i].op == 6)
                    s->mmco[i].long_term_frame_idx = fy_ue(fy_bs(p));
                if (s->mmco[i].op == 4)
                    s->mmco[i].max_long_term_frame_idx_plus1 = fy_ue(fy_bs(p));
                if (s->mmco[i].op == 5)
                    s->has_mmco5 = 1;
            } while (s->mmco[i++].op != 0);
        }
    }
}
