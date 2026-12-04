/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gt_ref {
    int pic;
    int par;
};

struct gt_mv {
    int x;
    int y;
};

struct gt_dec {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int Poc();
    virtual void v15();
    virtual void v16();
    virtual int FramePoc(int pic);
    virtual int FieldPoc(int pic, int bottom);
    virtual int TopPoc(int pic);
    virtual int BotPoc(int pic);
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual int Structure(int pic);
};

struct gt_part {
    unsigned char type;
    char pad1[3];
    unsigned char blk[16];
    unsigned char x[4];
    unsigned char y[4];
};

struct gt_subpart {
    char pad0[4];
    unsigned char idx[4];
};

struct gt_mb {
    int x0;
    short type;
    char field;
    char pad7[0x14 - 7];
    gt_part *part;
    gt_subpart *sub[4];
    char pad28[0x38 - 0x28];
    gt_mv mv[2][16];
    char pad138[0x144 - 0x138];
    int ref[2][4];
    int pred[2][4];
    gt_ref refpic[2][4];
};

struct gt_info {
    unsigned short flags;
    char pad[8];
};

struct gt_cur {
    int x0;
    short type;
    char field;
};

struct gt_sub {
    int s0;
    int idx;
    void *info;
    int sc;
    int s10;
    gt_cur *cur;
};

struct gt_slice {
    gt_dec *dec;
    int x4;
    gt_ref ref[2][33];
    int width;
    int x21c;
    int direct8x8;
    int mbaff;
    int x228;
    int field_pic;
    int bottom;
    char pad234[0x23c - 0x234];
    gt_sub sub;
    char pad254[0x25c - 0x254];
    gt_info *info[32];
    gt_mb *mbs[32];
};

extern const int gt_xcol[16] __asm__("d_083795a4");
extern const int gt_ycol[16] __asm__("d_083795e4");

static inline int gt_abs(int v)
{
    return v < 0 ? -v : v;
}

void gt_colocated(gt_slice *s, int a, int b, gt_ref *col, int *blk, int *mv, int *ref, int *mode, gt_ref *k)
    __asm__("FUN_081e29e0");
void gt_colocated(gt_slice *s, int a, int b, gt_ref *col, int *blk, int *mv, int *ref, int *mode, gt_ref *k)
{
    int top, bot;
    int st;
    int cs;
    int xcol;
    int col2;
    gt_mb *mbs;
    gt_info *info;
    int pb, cur, ycol, idx, w, col1, i2, col3, col4, col5, col6, col7, mb, ym, vs, r, pi;
    gt_ref *l1;
    top = 0;
    bot = 0;
    l1 = &s->ref[1][0];
    st = s->dec->Structure(l1->pic);
    if (st == 3 || st == 4) {
        top = gt_abs(s->dec->TopPoc(l1->pic) - s->dec->FramePoc(s->dec->Poc()));
        bot = gt_abs(s->dec->BotPoc(l1->pic) - s->dec->FramePoc(s->dec->Poc()));
    }
    *col = *l1;
    if (s->field_pic) {
        if (st == 4)
            col->par = 0;
    } else if (st == 3) {
        if (s->sub.cur->field == 0) {
            if (top < bot)
                col->par = 0;
            else
                col->par = 1;
        } else if (s->sub.idx & 1)
            col->par = 1;
        else
            col->par = 0;
    }
    pb = col->par != 0;
    pi = col->pic * 2 + pb;
    mbs = s->mbs[pi];
    info = s->info[pi];
    if (s->direct8x8 == 1)
        b = a;
    if (s->field_pic)
        cur = 0;
    else if (s->mbaff)
        cur = 2;
    else
        cur = 1;
    if (st == 4) {
        int t = s->mbaff ? 2 : 1;
        cs = t;
    } else
        cs = 0;
    xcol = gt_xcol[a * 4 + b];
    ycol = gt_ycol[a * 4 + b];
    w = s->width;
    idx = s->sub.idx;
    col1 = 2 * w * (idx / w) + idx % w + w * (ycol / 8);
    i2 = 2 * idx;
    col2 = i2 + ycol / 8;
    col3 = i2 + s->bottom;
    col4 = w * (idx / (2 * w)) + idx % w;
    col5 = idx / 2;
    col6 = 2 * (idx / 2) + (top < bot ? 0 : 1);
    col7 = 2 * (idx / 2) + ycol / 8;
    if (cur == 0) {
        if (cs == 0) {
            mb = idx;
            ym = ycol;
            vs = 0;
        } else if (cs == 1) {
            mb = col1;
            ym = 2 * ycol % 16;
            vs = 1;
        } else if (mbs[i2].field) {
            mb = col3;
            ym = ycol;
            vs = 0;
        } else {
            mb = col2;
            ym = 2 * ycol % 16;
            vs = 1;
        }
    } else if (cur == 1) {
        if (cs == 0) {
            mb = col4;
            ym = 8 * (idx / w % 2) + 4 * (ycol / 8);
            vs = 2;
        } else {
            mb = idx;
            ym = ycol;
            vs = 0;
        }
    } else if (cs == 0) {
        if (s->sub.cur->field == 0) {
            mb = col5;
            ym = 8 * (idx % 2) + 4 * (ycol / 8);
            vs = 2;
        } else {
            mb = col5;
            ym = ycol;
            vs = 0;
        }
    } else {
        int fx = mbs[idx].field;
        if (s->sub.cur->field == 0) {
            if (fx == 0) {
                mb = idx;
                ym = ycol;
                vs = 0;
            } else {
                mb = col6;
                ym = 8 * (idx % 2) + 4 * (ycol / 8);
                vs = 2;
            }
        } else if (fx == 0) {
            mb = col7;
            ym = 2 * ycol % 16;
            vs = 1;
        } else {
            mb = idx;
            ym = ycol;
            vs = 0;
        }
    }
    if (info[mb].flags & 0x100) {
        mv[1] = 0;
        mv[0] = 0;
        r = -1;
    } else {
        int i = mbs[mb].part->blk[(ym >> 2 & 3) * 4 + (xcol >> 2 & 3)];
        int j;
        if (mbs[mb].type == -2 || mbs[mb].type == 64)
            goto sub;
        j = 0;
        if (mbs[mb].part->type == 4) {
        sub:
            int q = xcol != mbs[mb].part->x[i];
            if (ym != mbs[mb].part->y[i])
                q |= 2;
            j = mbs[mb].sub[i]->idx[q];
        }
        int p0 = mbs[mb].pred[0][i];
        int p1 = mbs[mb].pred[1][i];
        if (p0 == 0 && p1 == 0) {
            mv[1] = 0;
            mv[0] = 0;
            r = -1;
        } else if (p0 == 1) {
            mv[0] = mbs[mb].mv[0][i * 4 + j].x;
            mv[1] = mbs[mb].mv[0][i * 4 + j].y;
            r = mbs[mb].ref[0][i];
            *k = mbs[mb].refpic[0][i];
        } else {
            mv[0] = mbs[mb].mv[1][i * 4 + j].x;
            mv[1] = mbs[mb].mv[1][i * 4 + j].y;
            r = mbs[mb].ref[1][i];
            *k = mbs[mb].refpic[1][i];
        }
    }
    *blk = mb;
    *ref = r;
    *mode = vs;
}
