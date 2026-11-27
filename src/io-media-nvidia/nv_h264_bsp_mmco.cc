/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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
    void RefPicMarking() __asm__("FUN_081ddb00");
    int NewPicture(gb_sh *a, gb_sh *b) __asm__("FUN_081ddcc0");
};

unsigned int gb_u1(gb_bits *b) __asm__("FUN_081dada0");
unsigned int gb_ue(gb_bits *b) __asm__("FUN_081db060");

void gb_bsp::RefPicMarking()
{
    if (sh->nal_type == 5) {
        sh->no_output = gb_u1(&bits);
        sh->long_term = gb_u1(&bits);
        return;
    }
    sh->adaptive = gb_u1(&bits);
    if (sh->adaptive) {
        int i = 0;
        do {
            sh->mmco[i].op = gb_ue(&bits);
            if (sh->mmco[i].op == 1 || sh->mmco[i].op == 3)
                sh->mmco[i].diff = gb_ue(&bits);
            if (sh->mmco[i].op == 2)
                sh->mmco[i].lt_pic_num = gb_ue(&bits);
            if (sh->mmco[i].op == 3 || sh->mmco[i].op == 6)
                sh->mmco[i].lt_frame_idx = gb_ue(&bits);
            if (sh->mmco[i].op == 4)
                sh->mmco[i].max_lt_idx = gb_ue(&bits);
            if (sh->mmco[i].op == 5)
                sh->has_mmco5 = 1;
        } while (sh->mmco[i++].op);
    }
}

int gb_bsp::NewPicture(gb_sh *a, gb_sh *b)
{
    if (!a || !b)
        return 1;
    if (a->pps_id != b->pps_id)
        return 1;
    if (a->frame_num != b->frame_num)
        return 1;
    if (a->field != b->field)
        return 1;
    if (a->bottom != b->bottom)
        return 1;
    if (a->nal_ref_idc != b->nal_ref_idc && (a->nal_ref_idc == 0 || b->nal_ref_idc == 0))
        return 1;
    gb_sub *c = this;
    if (c->active_sps->poc_type == 0) {
        if (a->poc_lsb != b->poc_lsb || a->delta_bottom != b->delta_bottom)
            return 1;
    }
    if (c->active_sps->poc_type == 1) {
        if (a->delta_poc[0] != b->delta_poc[0] || a->delta_poc[1] != b->delta_poc[1])
            return 1;
    }
    if (a->nal_type != b->nal_type && (a->nal_type == 5 || b->nal_type == 5))
        return 1;
    if (a->nal_type == 5 && b->nal_type == 5 && a->idr_pic_id != b->idr_pic_id)
        return 1;
    return 0;
}
