/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN3LogC1EPv=0x08079758 _ZN3LogD1Ev=0x0807970c _ZN3RowC1Ev=0x08f5b518 _ZN3RowD1Ev=0x08f5b550 _ZN7VariantC1Ev=0x08328cc4 _ZN7VariantD1Ev=0x08305d40 _ZN6StringD1Ev=0x08077774 d_09a31390=0x09a31390 d_09a6b4c0=0x09a6b4c0 d_09cf78dc=0x09cf78dc */
extern "C" char d_09a31390[];

struct String {
    char *p;
    String() : p(d_09a31390) {}
    ~String() asm("FUN_08077774");
    String &operator=(const String &s) asm("FUN_080641d0");
    String mid(int n) const asm("FUN_0807923c");
    const char *data() const { return p + 17; }
};

extern "C" const String d_09a6b4c0;
extern "C" char d_09cf78dc[];

struct Variant {
    char v[8];
    Variant() asm("FUN_08328cc4");
    ~Variant() asm("FUN_08305d40");
    Variant &operator=(const Variant &v) asm("FUN_0832900c");
    int toInt() const asm("FUN_08329088");
    long long toInt64() const asm("FUN_083290cc");
    String toString() const asm("FUN_08329238");
};

struct Row {
    char r[12];
    Row() asm("FUN_08f5b518");
    ~Row() asm("FUN_08f5b550");
    Variant get(int col) const asm("FUN_08f5b5a8");
};

struct Status {
    char s[4];
    Status(const Status &);
};

struct ResultSet {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned count();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual Status row(unsigned i, Row &r);
};

struct Log {
    void *l;
    Log(void *ctx) asm("FUN_08079758");
    ~Log() asm("FUN_0807970c");
    void printf(const char *fmt, ...) asm("FUN_08079ddc");
};

struct Device {
    long long msid;
    long long slot;
    char pad[8];
    int slottype;
};

struct Media {
    long long msid;
    long long fid;
    int type;
    String name;
    String path;
    int f28;
    int f32;
    int slottype;
    int f40;
    int mediatype;
    int controller;
    int f52;
};

struct Sync {
    void sync(long long *msid, int flags, long long *time) asm("FUN_087a01d8");
};

struct MediaList {
    char pad[0x298];
    Sync sync;
    char pad1[0x350 - 0x298 - sizeof(Sync)];
    int ipodDirty;
    int ipod;
};

extern "C" {
extern const char s_095e5fe0[], s_095e6010[], s_095e602c[], s_095e6068[];
int FUN_0804c9d8(const char *s);
int FUN_0876dc88(MediaList *l, const String &s);
int FUN_0876d6d4(Media *m, int x);

int FUN_0876dd54(MediaList *self, ResultSet *const rs, const Device *const dev, const long long *slot, Media *out)
{
    Log log(d_09cf78dc);
    unsigned found;

    log.printf(s_095e5fe0, dev->msid, *slot);
    found = 0;
    out->f32 = 0;
    out->slottype = dev->slottype;
    out->f40 = 0;
    out->mediatype = 0;
    out->controller = 0;
    out->msid = dev->msid;
    out->type = 10;
    out->fid = 0;
    out->name = d_09a6b4c0;
    out->path = d_09a6b4c0;
    out->f28 = 0;
    out->f52 = 0;
    unsigned n = rs->count();
    log.printf(s_095e6010, n);
    if (n != 0) {
        Row row;
        Variant v;
        long long time = 0;
        String s1, s2;
        for (unsigned i = 0; i < n; i++) {
            rs->row(i, row);
            v = row.get(0);
            long long msid = v.toInt64();
            v = row.get(5);
            s1 = v.toString();
            FUN_0804c9d8(s1.mid(1).data());
            v = row.get(6);
            s2 = v.toString();
            if (msid == dev->msid) {
                out->f28 = 0;
                found = 1;
                out->msid = dev->msid;
                v = row.get(1);
                out->fid = v.toInt64();
                v = row.get(2);
                out->f40 = v.toInt();
                if (out->slottype == 1 && self->ipodDirty) {
                    int ipod = FUN_0876dc88(self, s2);
                    self->ipodDirty = 0;
                    self->ipod = ipod;
                }
                if (out->slottype != 1 || !self->ipod) {
                    switch (v.toInt64()) {
                    case 1: case 621: out->type = 1; break;
                    case 2: out->type = 7; break;
                    case 3: case 624: out->type = 2; break;
                    case 4: case 622: out->type = 4; break;
                    case 5: out->type = 13; break;
                    case 6: case 625: out->type = 3; break;
                    case 8: out->type = 9; break;
                    case 623: out->type = 7; break;
                    case 12: out->type = 9; break;
                    case 20: out->type = 9; break;
                    case 30: out->type = 9; break;
                    case 18: out->type = 7; break;
                    case 9: case 10: case 15: case 16: case 17: break;
                    default: out->type = 0; break;
                    }
                    v = row.get(3);
                    out->name = v.toString();
                    v = row.get(4);
                    out->path = v.toString();
                    row.get(7).toInt64();
                    time = row.get(8).toInt64();
                    row.get(9).toInt64();
                    out->f52 = row.get(10).toInt64() > 0;
                    int flags = row.get(11).toInt();
                    switch (dev->slottype) {
                    case 1: out->mediatype = 5; out->controller = 0; break;
                    case 2: out->mediatype = 3; out->controller = 0; break;
                    case 3: out->mediatype = 8; out->controller = 2; break;
                    case 4:
                        out->controller = 3;
                        if (out->f40 == 8) {
                            out->mediatype = 1;
                            out->f28 = 12;
                        } else
                            out->mediatype = 4;
                        break;
                    case 5: case 6: case 7: out->mediatype = 2; out->controller = 1; break;
                    case 8: out->mediatype = 6; out->controller = 0; break;
                    case 9: case 10: out->mediatype = 9; out->controller = 1; break;
                    default: out->mediatype = 0; out->controller = 0; break;
                    }
                    if (flags > 0) {
                        int opts = FUN_0876d6d4(out, 0);
                        log.printf(s_095e602c, out->fid, flags, opts);
                        if (flags == opts)
                            self->sync.sync(&out->fid, flags, &time);
                    }
                } else {
                    log.printf(s_095e6068);
                    out->type = 14;
                }
            }
        }
    }
    return found;
}
}
