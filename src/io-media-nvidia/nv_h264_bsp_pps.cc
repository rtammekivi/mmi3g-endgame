/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znwj=0x08045c60 memset=0x08045954 */
extern "C" void *memset(void *, int, unsigned int);

struct gb_bits {
    unsigned char *data;
    unsigned int size;
    unsigned int pos;
};

struct gb_pps {
    int cabac;
    int bottom_field_poc;
    int num_slice_groups;
    int map_type;
    int run_length[8];
    int top_left[8];
    int bottom_right[8];
    int change_dir;
    int change_rate;
    int map_units;
    int num_ref_idx[2];
    int weighted_pred;
    int weighted_bipred;
    int init_qp;
    int chroma_qp;
    int deblock;
    int constrained_intra;
    int redundant_pic_cnt;
    int transform8x8;
    int scaling_present;
    int list_present[8];
    unsigned char list4x4[6][16];
    int use_default4x4[6];
    unsigned char list8x8[2][64];
    int use_default8x8[2];
    int chroma_qp2;
};

struct gb_sub {
    int x0;
    int x4;
    int x8;
    int x12;
    char pad10[0xbe0 - 16];
    gb_pps *pps[256];
    char padfe0[0x1ca6 - 0xfe0];
    unsigned char pps_sps[256];
};

struct gb_b0 {
    void *vt;
    gb_bits bits;
};

struct gb_bsp : gb_b0, gb_sub {
    void Pps() __asm__("FUN_081dc960");
    void ScalingList(unsigned char *list, int size, int *use_default) __asm__("FUN_081dc8a0");
    int MoreData() __asm__("FUN_081dddc0");
};

unsigned int gb_u1(gb_bits *b) __asm__("FUN_081dada0");
unsigned int gb_u2(gb_bits *b) __asm__("FUN_081dade0");
unsigned int gb_un(gb_bits *b, unsigned char n) __asm__("FUN_081dafa0");
unsigned int gb_ue(gb_bits *b) __asm__("FUN_081db060");
int gb_se(gb_bits *b) __asm__("FUN_081db0e0");

void gb_bsp::Pps()
{
    gb_sub *c;
    int i;
    unsigned int id = gb_ue(&bits);
    if (id > 255)
        return;
    c = this;
    gb_pps *p = c->pps[id];
    if (__builtin_expect(!p, 1)) {
        gb_pps *n = (gb_pps *)operator new(sizeof(gb_pps));
        c->pps[id] = n;
        if (!n)
            return;
        p = n;
    }
    memset(p, 0, sizeof(gb_pps));
    c->pps_sps[id] = gb_ue(&bits);
    p->cabac = gb_u1(&bits);
    p->bottom_field_poc = gb_u1(&bits);
    p->num_slice_groups = gb_ue(&bits);
    if (p->num_slice_groups > 0) {
        p->map_type = gb_ue(&bits);
        if (p->map_type == 0) {
            for (int j = 0; j <= p->num_slice_groups; j++)
                p->run_length[j] = gb_ue(&bits);
        } else if (p->map_type == 2) {
            for (int j = 0; j < p->num_slice_groups; j++) {
                p->top_left[j] = gb_ue(&bits);
                p->bottom_right[j] = gb_ue(&bits);
            }
        } else if (p->map_type == 3 || p->map_type == 4 || p->map_type == 5) {
            p->change_dir = gb_u1(&bits);
            p->change_rate = gb_ue(&bits);
        } else if (p->map_type == 6) {
            p->map_units = gb_ue(&bits);
            int n = 0;
            while (p->num_slice_groups >= (1 << n))
                n++;
            for (i = 0; i <= p->map_units; i++)
                gb_un(&bits, n);
        }
    }
    p->num_ref_idx[0] = gb_ue(&bits);
    p->num_ref_idx[1] = gb_ue(&bits);
    p->weighted_pred = gb_u1(&bits);
    p->weighted_bipred = gb_u2(&bits);
    p->init_qp = gb_se(&bits);
    gb_se(&bits);
    p->chroma_qp2 = p->chroma_qp = gb_se(&bits);
    p->deblock = gb_u1(&bits);
    p->constrained_intra = gb_u1(&bits);
    p->redundant_pic_cnt = gb_u1(&bits);
    if (MoreData()) {
        __asm__("" : : "r"(this));
        p->transform8x8 = gb_u1(&bits);
        p->scaling_present = gb_u1(&bits);
        if (p->scaling_present) {
            for (i = 0; i < 6 + 2 * p->transform8x8; i++) {
                p->list_present[i] = gb_u1(&bits);
                if (p->list_present[i]) {
                    if (i < 6)
                        ScalingList(p->list4x4[i], 16, &p->use_default4x4[i]);
                    else
                        ScalingList(p->list8x8[i - 6], 64, &p->use_default8x8[i - 6]);
                }
            }
        }
        p->chroma_qp2 = gb_se(&bits);
    }
}
