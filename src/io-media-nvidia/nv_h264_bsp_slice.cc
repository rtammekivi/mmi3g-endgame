/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
extern "C" void *memset(void *, int, unsigned int);

struct gb_bits {
    unsigned char *data;
    unsigned int size;
    unsigned int pos;
};

struct gb_sps {
    char pad0[0x140];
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
    long crop;
    int crop_left;
    int crop_right;
    int crop_top;
    int crop_bottom;
};

struct gb_pps {
    int entropy;
    int pic_order_present;
    int num_slice_groups;
    int map_type;
    char pad16[116 - 16];
    int change_rate;
    int x120;
    int num_ref_l0;
    int num_ref_l1;
    int weighted_pred;
    int weighted_bipred;
    int init_qp;
    int init_qs;
    int deblocking;
    int constrained;
    int redundant;
    char pad160[0x1cc - 160];
};

struct gb_sh {
    int first_mb;
    int slice_type_raw;
    int slice_type;
    int pps_id;
    int frame_num;
    int field;
    int bottom;
    int idr_pic_id;
    int poc_lsb;
    int delta_bottom;
    int delta_poc[2];
    int redundant_cnt;
    int direct_spatial;
    int override;
    int num_ref_l0;
    int num_ref_l1;
    int cabac_init_idc;
    int qp_delta;
    int sp_switch;
    int qs_delta;
    int lf_disable;
    int lf_alpha;
    int lf_beta;
    int sg_cycle;
    char pad100[0xc14 - 100];
    int nal_ref_idc;
    int nal_type;
};

struct gb_seq {
    int log2_max_frame_num;
    int poc_type;
    int log2_max_poc_lsb;
    int offset_non_ref;
    int offset_top_bottom;
    int num_ref_cycle;
    int offset_ref[255];
    int num_ref_frames;
    int gaps;
};

struct gb_ref {
    int idx;
    unsigned int flags;
    int x8;
    int x12;
    int x16;
    int x20;
    int x24;
};

struct gb_info {
    unsigned short w;
    unsigned short h;
    unsigned char a : 7;
    unsigned char : 1;
    unsigned char b : 7;
    short idr;
    int x85c;
    int x860;
};

struct gb_pic {
    int size;
    int version;
    int w;
    int h;
    int flags;
    gb_sps sps;
    gb_pps pps;
    int cur;
    int x680;
    int x684;
    int x688;
    gb_ref refs[16];
    int num_ref_frames;
    int frame_num;
    gb_info info;
    char pad864[0x8a8 - 0x530];
};

struct gb_crop {
    int w;
    int h;
    int x8;
    int x12;
    int x16;
    long crop;
    int left;
    int right;
    int top;
    int bottom;
};

struct gb_out;
struct gb_out_vt {
    void *v0;
    void *v1;
    void *v2;
    void *v3;
    void *v4;
    void *v5;
    int (*SetSeq)(gb_out *o, gb_seq *s);
    void *v7;
    void *v8;
    int (*Start)(gb_out *o, gb_sh *sh, int w, int h);
    int (*f10)(gb_out *o);
    void *v11;
    void *v12;
    void *v13;
    int (*Cur)(gb_out *o);
    void *v15;
    int (*f16)(gb_out *o, int i);
    int (*f17)(gb_out *o, int i);
    void *v18;
    int (*f19)(gb_out *o, int i);
    int (*f20)(gb_out *o, int i);
    int (*f21)(gb_out *o, int i);
    int (*f22)(gb_out *o, int i);
    void *v23;
    int (*f24)(gb_out *o, int i);
    void *v25;
    int (*f26)(gb_out *o, int i);
};
struct gb_out {
    gb_out_vt *vt;
};

struct gb_obj;
struct gb_obj_vt {
    void *v[17];
    int (*f17)(gb_obj *o);
};
struct gb_obj {
    gb_obj_vt *vt;
};

struct gb_dev;
struct gb_dev_vt {
    int (*f0)(gb_dev *d, gb_info *i);
};
struct gb_dev {
    gb_dev_vt *vt;
};

struct gb_tm {
    int a;
    int b;
    int c;
    long flags;
    long e;
};

struct gb_sub {
    long x0;
    int x4;
    int x8;
    int x12;
    gb_dev *dev;
    gb_crop crops[16];
    gb_sps2 *sps2[32];
    gb_sps2 *active_sps2;
    gb_obj *sink;
    gb_tm tm;
    gb_out *out;
    gb_pic pic;
    gb_pps *active_pps;
    gb_pps *pps[256];
    gb_sps *active_sps;
    gb_sps *sps[32];
    int x1064;
    gb_sh *sh;
    gb_sh hdr;
    char pad1c88[0x1c9c - 0x1c88];
    int h;
    int w;
    unsigned char nal_ref_idc;
    unsigned char nal_type;
    unsigned char pps_sps[256];
};

struct gb_b0 {
    void *vt;
    gb_bits bits;
};

struct gb_bsp : gb_b0, gb_sub {
    void Slice(gb_tm *t) __asm__("FUN_081dcc80");
    void Reorder(gb_sh *sh) __asm__("FUN_081dd660");
    void PredWeight(gb_sh *sh) __asm__("FUN_081dd800");
    void RefPicMarking(gb_sh *sh) __asm__("FUN_081ddb00");
    int NewPicture(gb_sh *a, gb_sh *b) __asm__("FUN_081ddcc0");
};

unsigned int gb_u1(gb_bits *b) __asm__("FUN_081dada0");
unsigned int gb_un(gb_bits *b, unsigned char n) __asm__("FUN_081dafa0");
unsigned int gb_ue(gb_bits *b) __asm__("FUN_081db060");
int gb_se(gb_bits *b) __asm__("FUN_081db0e0");

void gb_bsp::Slice(gb_tm *t)
{
    gb_sub *c = this;
    gb_sh *prev = c->sh;
    gb_sh sh;
    gb_seq seq;
    c->sh = &sh;
    memset(&sh, 0, sizeof(sh));
    c->sh->nal_ref_idc = c->nal_ref_idc;
    c->sh->nal_type = c->nal_type;
    c->sh->first_mb = gb_ue(&bits);
    c->sh->slice_type_raw = gb_ue(&bits);
    c->sh->slice_type = c->sh->slice_type_raw % 5;
    c->sh->pps_id = gb_ue(&bits);
    c->active_pps = c->pps[c->sh->pps_id];
    c->active_sps = c->sps[c->pps_sps[c->sh->pps_id]];
    c->active_sps2 = c->sps2[c->pps_sps[c->sh->pps_id]];
    c->sh->frame_num = gb_un(&bits, c->active_sps->log2_max_frame_num + 4);
    if (!c->active_sps->frame_mbs_only) {
        c->sh->field = gb_u1(&bits);
        if (c->sh->field)
            c->sh->bottom = gb_u1(&bits);
    }
    if (c->sh->nal_type == 5)
        c->sh->idr_pic_id = gb_ue(&bits);
    if (c->active_sps->poc_type == 0) {
        c->sh->poc_lsb = gb_un(&bits, c->active_sps->log2_max_poc_lsb + 4);
        if (c->active_pps->pic_order_present && !c->sh->field)
            c->sh->delta_bottom = gb_se(&bits);
    }
    if (c->active_sps->poc_type == 1 && !c->active_sps->delta_always_zero) {
        c->sh->delta_poc[0] = gb_se(&bits);
        if (c->active_pps->pic_order_present && !c->sh->field)
            c->sh->delta_poc[1] = gb_se(&bits);
    }
    if (c->active_pps->redundant)
        c->sh->redundant_cnt = gb_ue(&bits);
    if (c->sh->slice_type == 1)
        c->sh->direct_spatial = gb_u1(&bits);
    if (c->sh->slice_type == 0 || c->sh->slice_type == 3 || c->sh->slice_type == 1) {
        c->sh->override = gb_u1(&bits);
        if (c->sh->override) {
            c->sh->num_ref_l0 = gb_ue(&bits);
            if (c->sh->slice_type == 1)
                c->sh->num_ref_l1 = gb_ue(&bits);
        } else {
            c->sh->num_ref_l0 = c->active_pps->num_ref_l0;
            c->sh->num_ref_l1 = c->active_pps->num_ref_l1;
        }
    }
    Reorder(c->sh);
    if ((c->active_pps->weighted_pred && (c->sh->slice_type == 0 || c->sh->slice_type == 3))
        || (c->active_pps->weighted_bipred == 1 && c->sh->slice_type == 1))
        PredWeight(c->sh);
    if (c->sh->nal_ref_idc)
        RefPicMarking(c->sh);
    if (c->active_pps->entropy && c->sh->slice_type != 2 && c->sh->slice_type != 4)
        c->sh->cabac_init_idc = gb_ue(&bits);
    c->sh->qp_delta = gb_se(&bits);
    if (c->sh->slice_type == 3 || c->sh->slice_type == 4) {
        if (c->sh->slice_type == 3)
            c->sh->sp_switch = gb_u1(&bits);
        c->sh->qs_delta = gb_se(&bits);
    }
    if (c->active_pps->deblocking) {
        c->sh->lf_disable = gb_ue(&bits);
        if (c->sh->lf_disable != 1) {
            c->sh->lf_alpha = gb_se(&bits);
            c->sh->lf_beta = gb_se(&bits);
        }
    }
    if (c->active_pps->num_slice_groups > 0 && c->active_pps->map_type > 2 && c->active_pps->map_type <= 5) {
        int prod = (c->active_sps->width + 1) * (c->active_sps->height + 1);
        int rate = c->active_pps->change_rate + 1;
        int len = (rate - 1 + prod) / rate;
        int n = 0;
        while (len >= (1 << n))
            n++;
        c->sh->sg_cycle = gb_un(&bits, n);
    }
    if (NewPicture(prev, c->sh)) {
        if (prev) {
            c->out->vt->f10(c->out);
            c->sink->vt->f17(c->sink);
        }
        if (c->sh->nal_type == 5 || x0 == 0) {
            seq.log2_max_frame_num = c->active_sps->log2_max_frame_num;
            seq.poc_type = c->active_sps->poc_type;
            seq.log2_max_poc_lsb = c->active_sps->log2_max_poc_lsb;
            seq.offset_non_ref = c->active_sps2->offset_non_ref;
            seq.offset_top_bottom = c->active_sps2->offset_top_bottom;
            seq.num_ref_cycle = c->active_sps2->num_ref_cycle;
            for (int i = 0; i < c->active_sps2->num_ref_cycle; i++)
                seq.offset_ref[i] = c->active_sps2->offset_ref[i];
            seq.num_ref_frames = c->active_sps->num_ref_frames;
            seq.gaps = c->active_sps2->gaps;
            c->out->vt->SetSeq(c->out, &seq);
        }
        int mbaff;
        x0 = 1;
        c->w = c->active_sps->width + 1;
        mbaff = 0;
        int hp = c->active_sps->height + 1;
        int fh = (2 - c->active_sps->frame_mbs_only) * hp;
        c->h = fh / (c->sh->field + 1);
        if (c->active_sps->mbaff && !c->sh->field)
            mbaff = 1;
        memset(&pic, 0, sizeof(pic));
        c->pic.size = sizeof(pic);
        c->pic.version = 1;
        c->pic.w = c->w;
        c->pic.h = fh;
        c->pic.flags = 0;
        c->pic.num_ref_frames = c->active_sps->num_ref_frames;
        c->pic.frame_num = c->sh->frame_num;
        pic.sps = *c->active_sps;
        pic.pps = *c->active_pps;
        c->out->vt->Start(c->out, c->sh, c->w << 4, c->h << 4);
        int cur = c->out->vt->Cur(c->out);
        if (c->out->vt->f22(c->out, cur))
            c->pic.flags |= 1;
        if (mbaff) {
            c->pic.flags |= 2;
        } else if (c->sh->field) {
            c->pic.flags |= 4;
            if (c->sh->bottom)
                c->pic.flags |= 8;
        }
        c->pic.cur = cur;
        c->pic.x680 = c->out->vt->f17(c->out, cur);
        c->pic.x684 = c->out->vt->f19(c->out, cur);
        c->pic.x688 = c->out->vt->f20(c->out, cur);
        memset(pic.refs, 0, sizeof(pic.refs));
        for (unsigned int i = 0; i < 16; i++) {
            c->pic.refs[i].idx = i;
            unsigned int f = c->out->vt->f16(c->out, i);
            c->pic.refs[i].flags = f;
            c->pic.refs[i].flags = c->out->vt->f22(c->out, i) ? f | 0x80000000 : f;
            c->pic.refs[i].x8 = c->out->vt->f24(c->out, i);
            c->pic.refs[i].x12 = c->out->vt->f26(c->out, i);
            c->pic.refs[i].x16 = c->out->vt->f21(c->out, i);
            c->pic.refs[i].x20 = c->out->vt->f19(c->out, i);
            c->pic.refs[i].x24 = c->out->vt->f20(c->out, i);
        }
        if (c->dev->vt->f0(c->dev, &pic.info)) {
            c->pic.info.w = c->w - 1;
            c->pic.info.h = c->h - 1;
            c->pic.info.a = c->pic.cur;
            c->pic.info.b = c->pic.cur;
            c->pic.info.idr = c->sh->nal_type == 5 ? c->sh->idr_pic_id : 0;
            c->pic.info.x85c = c->pic.x680;
            c->pic.info.x860 = c->pic.x680 + 1;
        } else {
            c->pic.info.x860 = 0;
        }
        t->e = (long)&pic;
        c->crops[cur].w = c->w << 4;
        c->crops[cur].h = c->h << 4;
        c->crops[cur].crop = c->active_sps2->crop != 0;
        c->crops[cur].left = c->active_sps2->crop_left;
        c->crops[cur].right = c->active_sps2->crop_right;
        c->crops[cur].top = c->active_sps2->crop_top;
        c->crops[cur].bottom = c->active_sps2->crop_bottom;
    }
    c->sh = &hdr;
    hdr = sh;
}
