/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gd_slh {
    char pad[0x14];
    int x14;
};

struct gd_sink {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual int EndPicture();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual int GetIndex();
};

struct gd_out {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual int Flush();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual int Output(int idx);
};

struct gd_ops {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void SetUsed(int a, int b);
    virtual void Begin();
    virtual void f7();
    virtual void f8();
    virtual int End();
};

struct gd_lists {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual int Set(int list, int *l);
};

struct gd_dec {
    void *vt;
    gd_out *out;
    gd_sink *sink;
    char pad0c[0x544 - 12];
    gd_ops *ops;
    char pad548[0x18f0 - 0x548];
    gd_slh *pc;
    int w;
    char pad18f8[0x1910 - 0x18f8];
    int x1910;
    char pad1914[0x1a08 - 0x1914];
    int flush;
    int mbaff;
    char pad1a10[0x1a28 - 0x1a10];
    int skip;
    char pad1a2c[0x1c2c - 0x1a2c];
    int busy;
    int x1c30;
    int x1c34;
    int structure;
    void *pic;
    int used0;
    int used1;
    int x1c48;
    int x1c4c;
    int x1c50;
    int x1c54;
    gd_lists *lists;
    int *l0;
    int *l1;
};

void gd_end_picture(gd_dec *d) __asm__("FUN_081e6800");
void gd_store_frame(void *pic, int idx, int *l0, int *l1, int a, int b, int c, int e, int f, int g)
    __asm__("FUN_081e8f40");
void gd_store_mbaff(void *pic, int idx, int *l0, int *l1, int a, int b, int c, int e, int f, int g)
    __asm__("FUN_081e9140");

void gd_end_picture(gd_dec *d)
{
    if (d->busy)
        return;
    int idx = d->sink->GetIndex();
    d->ops->Begin();
    d->ops->End();
    if (__builtin_expect(d->flush != 0, 0))
        d->out->Flush();
    if (__builtin_expect(d->pic != 0 && d->skip == 0, 1)) {
        if (d->mbaff) {
            d->lists->Set(0, d->l0);
            d->lists->Set(1, d->l1);
            gd_store_mbaff(d->pic, idx, d->l0, d->l1, d->pc->x14, d->structure, d->w, d->x1910, d->x1c34, d->x1c30);
        } else {
            if (d->structure == 2)
                d->used1 |= 1 << idx;
            else
                d->used0 |= 1 << idx;
            d->ops->SetUsed(d->used0, d->used1);
            d->lists->Set(0, d->l0);
            d->lists->Set(1, d->l1);
            gd_store_frame(d->pic, idx, d->l0, d->l1, d->pc->x14, d->structure, d->w, d->x1910, d->x1c34, d->x1c30);
        }
    } else {
        d->out->Output(-1);
    }
    d->sink->EndPicture();
}
