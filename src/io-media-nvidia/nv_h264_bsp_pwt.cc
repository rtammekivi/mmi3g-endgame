/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gb_bits {
    unsigned char *data;
    unsigned int size;
    unsigned int pos;
};

struct gb_sh {
    int x0;
    int x4;
    int slice_type;
    char pad12[60 - 12];
    int num_ref_l0;
    int num_ref_l1;
    char pad68[0x36c - 68];
    int luma_denom;
    int chroma_denom;
    int luma_flag_l0;
    int luma_flag_l1;
    int luma_w_l0[32];
    int luma_w_l1[32];
    int luma_o_l0[32];
    int luma_o_l1[32];
    int chroma_flag_l0;
    int chroma_flag_l1;
    int chroma_w_l0[32][2];
    int chroma_w_l1[32][2];
    int chroma_o_l0[32][2];
    int chroma_o_l1[32][2];
};

struct gb_sub {
    char pad0[0x1068];
    gb_sh *sh;
};

struct gb_b0 {
    void *vt;
    gb_bits bits;
};

struct gb_bsp : gb_b0, gb_sub {
    void PredWeight() __asm__("FUN_081dd800");
};

unsigned int gb_u1(gb_bits *b) __asm__("FUN_081dada0");
unsigned int gb_ue(gb_bits *b) __asm__("FUN_081db060");
int gb_se(gb_bits *b) __asm__("FUN_081db0e0");

void gb_bsp::PredWeight()
{
    gb_sub *c = this;
    int i, j;
    c->sh->luma_denom = gb_ue(&bits);
    c->sh->chroma_denom = gb_ue(&bits);
    for (i = 0; i <= c->sh->num_ref_l0; i++) {
        c->sh->luma_flag_l0 = gb_u1(&bits);
        if (c->sh->luma_flag_l0) {
            c->sh->luma_w_l0[i] = gb_se(&bits);
            c->sh->luma_o_l0[i] = gb_se(&bits);
        } else {
            c->sh->luma_w_l0[i] = 1 << c->sh->luma_denom;
            c->sh->luma_o_l0[i] = 0;
        }
        c->sh->chroma_flag_l0 = gb_u1(&bits);
        if (c->sh->chroma_flag_l0) {
            for (j = 0; j < 2; j++) {
                c->sh->chroma_w_l0[i][j] = gb_se(&bits);
                c->sh->chroma_o_l0[i][j] = gb_se(&bits);
            }
        } else {
            for (j = 0; j < 2; j++) {
                c->sh->chroma_w_l0[i][j] = 1 << c->sh->chroma_denom;
                c->sh->chroma_o_l0[i][j] = 0;
            }
        }
    }
    if (c->sh->slice_type == 1) {
        for (i = 0; i <= c->sh->num_ref_l1; i++) {
            c->sh->luma_flag_l1 = gb_u1(&bits);
            if (c->sh->luma_flag_l1) {
                c->sh->luma_w_l1[i] = gb_se(&bits);
                c->sh->luma_o_l1[i] = gb_se(&bits);
            } else {
                c->sh->luma_w_l1[i] = 1 << c->sh->luma_denom;
                c->sh->luma_o_l1[i] = 0;
            }
            c->sh->chroma_flag_l1 = gb_u1(&bits);
            if (c->sh->chroma_flag_l1) {
                for (j = 0; j < 2; j++) {
                    c->sh->chroma_w_l1[i][j] = gb_se(&bits);
                    c->sh->chroma_o_l1[i][j] = gb_se(&bits);
                }
            } else {
                for (j = 0; j < 2; j++) {
                    c->sh->chroma_w_l1[i][j] = 1 << c->sh->chroma_denom;
                    c->sh->chroma_o_l1[i][j] = 0;
                }
            }
        }
    }
}
