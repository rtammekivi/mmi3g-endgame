/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gb_bits {
    unsigned char *data;
    unsigned int size;
    unsigned int pos;
};

struct gb_reord {
    unsigned int op;
    int diff;
    int lt;
};

struct gb_sh {
    int x0;
    int x4;
    int slice_type;
    char pad12[100 - 12];
    int reorder_l0;
    int reorder_l1;
    gb_reord l0[32];
    gb_reord l1[32];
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
    void Reorder() __asm__("FUN_081dd660");
};

unsigned int gb_u1(gb_bits *b) __asm__("FUN_081dada0");
unsigned int gb_ue(gb_bits *b) __asm__("FUN_081db060");

void gb_bsp::Reorder()
{
    gb_sub *c = this;
    if (c->sh->slice_type != 2 && c->sh->slice_type != 4) {
        c->sh->reorder_l0 = gb_u1(&bits);
        if (c->sh->reorder_l0) {
            int i = 0;
            do {
                c->sh->l0[i].op = gb_ue(&bits);
                if (c->sh->l0[i].op <= 1)
                    c->sh->l0[i].diff = gb_ue(&bits);
                else if (c->sh->l0[i].op == 2)
                    c->sh->l0[i].lt = gb_ue(&bits);
            } while (c->sh->l0[i++].op != 3);
        }
    }
    if (c->sh->slice_type == 1) {
        c->sh->reorder_l1 = gb_u1(&bits);
        if (c->sh->reorder_l1) {
            int j = 0;
            do {
                c->sh->l1[j].op = gb_ue(&bits);
                if (c->sh->l1[j].op <= 1)
                    c->sh->l1[j].diff = gb_ue(&bits);
                else if (c->sh->l1[j].op == 2)
                    c->sh->l1[j].lt = gb_ue(&bits);
            } while (c->sh->l1[j].op != 3);
        }
    }
}
