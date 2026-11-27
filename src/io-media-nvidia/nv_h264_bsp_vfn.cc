/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gb_obj;
struct gb_obj_vt {
    void *v0;
    void *v1;
    int (*f2)(gb_obj *o, void *a);
    void *v3[14];
    int (*f17)(gb_obj *o);
};
struct gb_obj {
    gb_obj_vt *vt;
};

struct gb_out;
struct gb_out_vt {
    void *v0;
    void *v1;
    int (*f2)(gb_out *o);
    int (*f3)(gb_out *o);
    int (*f4)(gb_out *o);
    void *v5[5];
    int (*f10)(gb_out *o);
    int (*f11)(gb_out *o, int v);
};
struct gb_out {
    gb_out_vt *vt;
};

struct gb_tm {
    int a;
    int b;
    int c;
    int flags;
    int e;
};

struct gb_info {
    int w;
    int h;
    int x8;
    int x12;
    unsigned char b16;
    int i20;
    int i24;
    int i28;
    int i32;
    unsigned char b36;
    float f40;
    float f44;
};

struct gb_sub {
    int x0;
    int x4;
    int x8;
    int x12;
    void *dev;
    char pad20[0x318 - 20];
    gb_obj *sink;
    gb_tm tm;
    gb_out *out;
    char pad334[0x1064 - 0x334];
    int x1064;
    int x1068;
    char pad106c[0x1c88 - 0x106c];
    int x1c88;
    char pad1c8c[0x1c94 - 0x1c8c];
    int x1c94;
    int x1c98;
    int h;
    int w;
    char pad1ca4[1];
    unsigned char nal_type;
    char pad1ca6[0x1da8 - 0x1ca6];
    int params[11];
    char pad1dd4[0x1e04 - 0x1dd4];
    unsigned char b1e04;
    int i1e08[4];
    unsigned char b1e18;
    float f1e1c;
    float f1e20;
};

struct gb_b0 {
    void *vt;
    int bits[3];
};

struct gb_bsp : gb_b0, gb_sub {
    void Eos() __asm__("FUN_081dc0e0");
    int F3() __asm__("FUN_081dc1a0");
    int F4() __asm__("FUN_081dc1c0");
    int SetParam(unsigned int i, int v) __asm__("FUN_081dc1e0");
    int SetProp(int id, int v) __asm__("FUN_081dc200");
    int F8() __asm__("FUN_081dc260");
    int F7(unsigned int k) __asm__("FUN_081dc280");
    int F9() __asm__("FUN_081dc300");
    int F10() __asm__("FUN_081dc320");
    int GetInfo(int x, gb_info *o) __asm__("FUN_081dc340");
    void Nal(gb_tm *t) __asm__("FUN_081dc3e0");
    void Sei() __asm__("FUN_081db860");
    void Slice(gb_tm *t) __asm__("FUN_081dcc80");
    void Sps() __asm__("FUN_081dc4a0");
    void Pps() __asm__("FUN_081dc960");
};

void gb_bsp::Eos()
{
    gb_sub *c = this;
    if (c->tm.c) {
        if (c->x1064 == 2)
            Nal(&this->tm);
        c->tm.flags |= 14;
        c->sink->vt->f2(c->sink, &this->tm);
        c->tm.c = 0;
        c->x1064 = 0;
        c->x1c98 = 0;
        x0 = 0;
    }
    if (c->x1068) {
        c->out->vt->f10(c->out);
        c->sink->vt->f17(c->sink);
    }
    c->out->vt->f2(c->out);
}

int gb_bsp::F3()
{
    gb_out *o = out;
    if (!o)
        return 0x8000000a;
    return o->vt->f4(o);
}

int gb_bsp::F4()
{
    return 0x8000000a;
}

int gb_bsp::SetParam(unsigned int i, int v)
{
    if (i <= 10)
        params[i] = v;
    return 0;
}

int gb_bsp::SetProp(int id, int v)
{
    if (id == 4) {
        gb_sub *c = this;
        if (c->x1c94 != -1)
            c->out->vt->f11(c->out, c->x1c94);
        c->x1c94 = c->x1c88;
        c->x1c88 = v;
    }
    return 0;
}

int gb_bsp::F8()
{
    return 0;
}

int gb_bsp::F7(unsigned int k)
{
    switch (k) {
    case 0:
        if (x12)
            return 0;
        break;
    case 1:
        if (x4)
            return 0;
        break;
    case 2:
        if (x8)
            return 0;
        break;
    }
    return 0x8000000a;
}

int gb_bsp::F9()
{
    return out->vt->f3(out);
}

int gb_bsp::F10()
{
    return 0x8000000a;
}

int gb_bsp::GetInfo(int x, gb_info *o)
{
    gb_sub *c = this;
    if (c->w && c->h) {
        __builtin_memset(o, 0, sizeof(*o));
        o->w = c->w << 4;
        o->h = c->h << 4;
        o->b16 = c->b1e04;
        o->i20 = c->i1e08[0];
        o->i24 = c->i1e08[1];
        o->i28 = c->i1e08[2];
        o->i32 = c->i1e08[3];
        o->b36 = c->b1e18;
        o->f40 = c->f1e1c;
        o->f44 = c->f1e20;
        return 0;
    }
    return 0x8000000a;
}

void gb_bsp::Nal(gb_tm *t)
{
    t->flags = 1;
    t->e = 0;
    switch (nal_type) {
    case 1:
    case 2:
    case 5:
    case 19:
        Slice(t);
        t->flags |= 16;
        break;
    case 6:
        Sei();
        break;
    case 7:
        Sps();
        break;
    case 8:
        Pps();
        break;
    }
}
