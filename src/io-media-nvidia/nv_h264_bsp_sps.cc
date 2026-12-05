/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znwj=0x08045c60 memset=0x08045954 */
extern "C" void *memset(void *, int, unsigned int);

struct gb_bits {
    unsigned char *data;
    unsigned int size;
    unsigned int pos;
};

struct gb_sps {
    int profile;
    int cs[4];
    int level;
    int chroma_format;
    int scaling_present;
    int list_present[8];
    unsigned char list4x4[6][16];
    int use_default4x4[6];
    unsigned char list8x8[2][64];
    int use_default8x8[2];
    int log2_max_frame_num;
    int poc_type;
    int log2_max_poc_lsb;
    int delta_always_zero;
    int num_ref_frames;
    int width;
    int height;
    int frame_mbs_only;
    int mbaff;
    int direct8x8;
};

struct gb_sps2 {
    int offset_non_ref;
    int offset_top_bottom;
    int num_ref_cycle;
    int offset_ref[255];
    int gaps;
    int crop;
    int crop_left;
    int crop_top;
    int crop_right;
    int crop_bottom;
};

struct gb_dev;
struct gb_dev_vt {
    void *v0;
    void *v1;
    void (*vui)(gb_dev *d);
};
struct gb_dev {
    gb_dev_vt *vt;
};

struct gb_sub {
    int x0;
    int x4;
    int x8;
    int x12;
    gb_dev *dev;
    char pad20[0x294 - 20];
    gb_sps2 *sps2[32];
    char pad314[0xfe4 - 0x314];
    gb_sps *sps[32];
    char pad1064[0x1e04 - 0x1064];
    unsigned char profile;
    long cs[4];
    unsigned char level;
};

struct gb_b0 {
    void *vt;
    gb_bits bits;
};

struct gb_bsp : gb_b0, gb_sub {
    void Sps() __asm__("FUN_081dc4a0");
    void ScalingList(unsigned char *list, int size, int *use_default) __asm__("FUN_081dc8a0");
};

unsigned int gb_u1(gb_bits *b) __asm__("FUN_081dada0");
unsigned int gb_u4(gb_bits *b) __asm__("FUN_081dae60");
unsigned int gb_u8(gb_bits *b) __asm__("FUN_081daf60");
unsigned int gb_ue(gb_bits *b) __asm__("FUN_081db060");
int gb_se(gb_bits *b) __asm__("FUN_081db0e0");

void gb_bsp::Sps()
{
    gb_sub *c = this;
    int i;
    unsigned char profile = c->profile = gb_u8(&bits);
    c->cs[0] = gb_u1(&bits) != 0;
    c->cs[1] = gb_u1(&bits) != 0;
    c->cs[2] = gb_u1(&bits) != 0;
    c->cs[3] = gb_u1(&bits) != 0;
    gb_u4(&bits);
    c->level = gb_u8(&bits);
    unsigned int id = gb_ue(&bits);
    gb_sps *s = c->sps[id];
    if (__builtin_expect(!s, 1)) {
        gb_sps *n = (gb_sps *)operator new(sizeof(gb_sps));
        c->sps[id] = n;
        if (!n)
            return;
        s = n;
    }
    memset(s, 0, sizeof(gb_sps));
    s->profile = profile;
    bool z0 = !c->cs[0];
    s->cs[0] = z0 == 0;
    bool z1 = !c->cs[1];
    s->cs[1] = z1 == 0;
    bool z2 = !c->cs[2];
    s->cs[2] = z2 == 0;
    bool z3 = !c->cs[3];
    s->cs[3] = z3 == 0;
    s->level = c->level;
    gb_sps2 *v = c->sps2[id];
    if (__builtin_expect(!v, 1)) {
        gb_sps2 *n = (gb_sps2 *)operator new(sizeof(gb_sps2));
        c->sps2[id] = n;
        if (!n)
            return;
        v = n;
    }
    memset(v, 0, sizeof(gb_sps2));
    s->chroma_format = 1;
    if (profile == 100 || profile == 110 || profile == 122 || profile == 144) {
        s->chroma_format = gb_ue(&bits);
        if (s->chroma_format == 3)
            gb_u1(&bits);
        gb_ue(&bits);
        gb_ue(&bits);
        gb_u1(&bits);
        s->scaling_present = gb_u1(&bits);
        if (s->scaling_present) {
            for (i = 0; i < 8; i++) {
                s->list_present[i] = gb_u1(&bits);
                if (s->list_present[i]) {
                    if (i < 6)
                        ScalingList(s->list4x4[i], 16, &s->use_default4x4[i]);
                    else
                        ScalingList(s->list8x8[i - 6], 64, &s->use_default8x8[i - 6]);
                }
            }
        }
    }
    s->log2_max_frame_num = gb_ue(&bits);
    s->poc_type = gb_ue(&bits);
    if (s->poc_type == 0) {
        s->log2_max_poc_lsb = gb_ue(&bits);
    } else if (s->poc_type == 1) {
        s->delta_always_zero = gb_u1(&bits);
        v->offset_non_ref = gb_se(&bits);
        v->offset_top_bottom = gb_se(&bits);
        v->num_ref_cycle = gb_ue(&bits);
        for (i = 0; i < v->num_ref_cycle; i++)
            v->offset_ref[i] = gb_se(&bits);
    }
    s->num_ref_frames = gb_ue(&bits);
    v->gaps = gb_u1(&bits);
    s->width = gb_ue(&bits);
    s->height = gb_ue(&bits);
    s->frame_mbs_only = gb_u1(&bits);
    if (!s->frame_mbs_only)
        s->mbaff = gb_u1(&bits);
    s->direct8x8 = gb_u1(&bits);
    v->crop = gb_u1(&bits);
    if (v->crop) {
        v->crop_left = gb_ue(&bits);
        v->crop_right = gb_ue(&bits);
        v->crop_top = gb_ue(&bits);
        v->crop_bottom = gb_ue(&bits);
    }
    if (gb_u1(&bits))
        c->dev->vt->vui(c->dev);
}
