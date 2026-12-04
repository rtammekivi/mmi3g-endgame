/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gb_tm {
    unsigned char *buf;
    unsigned int pos;
    unsigned int len;
    long flags;
    long e;
    void clear()
    {
        ((long long *)this)[0] = 0;
        ((long long *)this)[1] = 0;
        e = 0;
    }
};

struct gb_obj;
struct gb_obj_vt {
    void *v0;
    void *v1;
    int (*put)(gb_obj *o, gb_tm *t);
};
struct gb_obj {
    gb_obj_vt *vt;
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
    void *out;
    char pad334[0x1064 - 0x334];
    int state;
    int x1068;
    char pad106c[0x1c98 - 0x106c];
    unsigned int zeros;
    int h;
    int w;
    unsigned char ref_idc;
    unsigned char nal_type;
};

struct gb_bits {
    unsigned char *data;
    unsigned int size;
    int pos;
    void put(unsigned char v)
    {
        if (size <= 0xffff)
            data[size++] = v;
    }
    void reset()
    {
        size = 4;
        pos = 32;
    }
};

struct gb_b0 {
    void *vt;
    gb_bits bits;
};

struct gb_bsp : gb_b0, gb_sub {
    void Nal(gb_tm *t) __asm__("FUN_081dc3e0");
    void Feed(unsigned int len, unsigned char *buf) __asm__("FUN_081dbb00");
};

void gb_bsp::Feed(unsigned int len, unsigned char *buf)
{
    unsigned int i;
    bool done;
    unsigned int start;
    gb_tm t;

    if (!len || !buf)
        return;
    gb_sub *c = this;
    t.flags = 0;
    t.e = 0;
    done = 0;
    c->x4 = 1;
    for (start = i = 0; i < len && !done; i++) {
        switch (c->state) {
        case 0:
            if (buf[i] == 0) {
                c->zeros++;
                break;
            }
            if (buf[i] == 1 && c->zeros > 1) {
                c->x8 = 1;
                if (i > 1) {
                    if (c->tm.len) {
                        c->tm.flags |= 4;
                        if (c->sink->vt->put(c->sink, &tm) == 1)
                            done = 1;
                        c->tm.len = 0;
                    }
                    if (x0) {
                        if (i - 2 > start) {
                            t.buf = buf;
                            t.pos = start;
                            t.len = i - 2 - start;
                            t.flags = 3;
                            t.e = 0;
                            if (c->sink->vt->put(c->sink, &t) == 1)
                                done = 1;
                        }
                        start = i - 2;
                    }
                } else {
                    unsigned int n = 2 - i;
                    c->tm.len -= n;
                    c->tm.flags |= 2;
                    if (c->sink->vt->put(c->sink, &tm) == 1)
                        done = 1;
                    c->tm.pos += c->tm.len;
                    c->tm.e = 0;
                    c->tm.len = n;
                    c->tm.flags = 1;
                    start = 0;
                }
                c->state = 1;
            }
            c->zeros = 0;
            break;
        case 1:
            c->ref_idc = (buf[i] >> 5) & 3;
            c->nal_type = buf[i] & 31;
            if (c->nal_type == 1 || c->nal_type == 2 || c->nal_type == 5 || c->nal_type == 6 || c->nal_type == 7
                || c->nal_type == 8 || c->nal_type == 19) {
                bits.reset();
                bits.data[0] = 0;
                bits.data[1] = 0;
                bits.data[2] = 1;
                bits.data[3] = buf[i];
                c->state = 2;
            } else
                c->state = 0;
            break;
        case 2: {
            unsigned char b = buf[i];
            if (b == 0) {
                bits.put(b);
                c->zeros++;
                break;
            }
            if (b == 1 && c->zeros > 1) {
                c->x8 = 1;
                if (c->tm.len) {
                    Nal(&tm);
                    if (i > 1) {
                        c->tm.flags |= 4;
                        if (i == 2)
                            c->tm.flags |= 6;
                        if (c->sink->vt->put(c->sink, &tm) == 1)
                            done = 1;
                        c->tm.len = 0;
                        if (i > 2) {
                            t.buf = buf;
                            t.pos = start;
                            t.len = i - 2 - start;
                            t.flags = 2;
                            if (c->sink->vt->put(c->sink, &t) == 1)
                                done = 1;
                        }
                        start = i - 2;
                    } else {
                        unsigned int n = 2 - i;
                        c->tm.len -= n;
                        c->tm.flags |= 2;
                        if (c->sink->vt->put(c->sink, &tm) == 1)
                            done = 1;
                        c->tm.pos += c->tm.len;
                        c->tm.flags = 1;
                        c->tm.len = n;
                        c->tm.e = 0;
                        start = 0;
                    }
                } else {
                    Nal(&t);
                    if (x0) {
                        t.buf = buf;
                        t.pos = start;
                        t.len = i - 2 - start;
                        t.flags |= 2;
                        if (c->sink->vt->put(c->sink, &t) == 1)
                            done = 1;
                        start = i - 2;
                    }
                }
                c->state = 1;
            } else if (buf[i] != 3 || c->zeros <= 1) {
                gb_bits *p = &bits;
                if (p->size <= 0xffff)
                    p->data[p->size++] = buf[i];
            }
            c->zeros = 0;
            break;
        }
        }
    }
    if (c->tm.len) {
        if (c->state == 2) {
            Nal(&tm);
            c->state = 0;
        }
        c->tm.flags |= 4;
        c->sink->vt->put(c->sink, &tm);
    }
    __builtin_memset(&tm, 0, sizeof(tm));
    if (i > start) {
        c->tm.buf = buf;
        c->tm.pos = start;
        c->tm.len = i - start;
    }
}
