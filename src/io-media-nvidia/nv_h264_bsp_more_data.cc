/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-gcse */
struct gb_bits {
    unsigned char *data;
    unsigned int size;
    unsigned int pos;
};

struct gb_mmco {
    int op;
    int diff;
    int lt_pic_num;
    int lt_frame_idx;
    int max_lt_idx;
};

struct gb_sh {
    int x0;
    int x4;
    int x8;
    int frame_num;
    int pps_id;
    int field;
    int bottom;
    int idr_pic_id;
    int poc_lsb;
    int delta_bottom;
    int delta_poc[2];
    char pad48[0x97c + 8 - 48];
    int no_output;
    int long_term;
    int adaptive;
    gb_mmco mmco[32];
    char pada10[0xc10 - 0x990 - 32 * 20];
    int has_mmco5;
    int nal_ref_idc;
    int nal_type;
};

struct gb_sps {
    char pad0[0x144];
    int poc_type;
};

struct gb_sub {
    char pad0[0xfe0];
    gb_sps *active_sps;
    char padfe4[0x1068 - 0xfe4];
    gb_sh *sh;
};

struct gb_b0 {
    void *vt;
    gb_bits bits;
};

struct gb_bsp : gb_b0, gb_sub {
    int MoreData() __asm__("FUN_081dddc0");
};

unsigned int gb_u1(gb_bits *b) __asm__("FUN_081dada0");
unsigned int gb_ue(gb_bits *b) __asm__("FUN_081db060");

int gb_bsp::MoreData()
{
    gb_bits *b = &bits;
    unsigned int pos = b->pos + 1;
    unsigned int i = pos >> 3;
    unsigned long d;
    if (i >= b->size)
        return 0;
    int sh = pos & 7;
    int n = 8 - sh;
    if (n < 8) {
        d = (unsigned long)bits.data;
        unsigned int v = (unsigned int)((unsigned char *)d)[i] << 24 | ((unsigned char *)d)[i + 1] << 16 | ((unsigned char *)d)[i + 2] << 8 | ((unsigned char *)d)[i + 3];
        v = v << sh >> (32 - n);
        if (v)
            return 1;
        i++;
    }
    while (i < b->size) {
        d = (unsigned long)bits.data;
        if (((unsigned char *)d)[i++])
            return 1;
    }
    return 0;
}
