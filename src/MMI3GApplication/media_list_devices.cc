/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN3LogC1EPv=0x08079758 _ZN3LogD1Ev=0x0807970c _ZN3RowC1Ev=0x08f5b518 _ZN3RowD1Ev=0x08f5b550 _ZN7VariantC1Ev=0x08328cc4 _ZN7VariantD1Ev=0x08305d40 _ZN6StringC1EPKc=0x08078040 _ZN6StringD1Ev=0x08077774 _ZN10DeviceInfoC1Ev=0x0918c594 _ZN10DeviceInfoD1Ev=0x0918c5fc d_09a31390=0x09a31390 d_09cf7930=0x09cf7930 */
extern "C" char d_09a31390[];

struct String {
    char *p;
    String() : p(d_09a31390) {}
    String(const char *s) asm("FUN_08078040");
    ~String() asm("FUN_08077774");
    String &operator=(const String &s) asm("FUN_080641d0");
    int operator==(const String &s) const asm("FUN_0806d7e8");
};

extern "C" char d_09cf7930[];

struct Variant {
    char v[8];
    Variant() asm("FUN_08328cc4");
    ~Variant() asm("FUN_08305d40");
    Variant &operator=(const Variant &v) asm("FUN_0832900c");
    int toInt() const asm("FUN_08329088");
    long long toInt64() const asm("FUN_083290cc");
    unsigned long long toUInt64() const asm("FUN_0832914c");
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
    int enabled(int level) asm("FUN_080796b0");
    void error(const char *fmt, ...) asm("FUN_08079a2c");
    void printf(const char *fmt, ...) asm("FUN_08079ddc");
    void warn(const char *fmt, ...) asm("FUN_08079c54");
};

struct DeviceInfo {
    long long id;
    int type;
    int f12;
    int f16;
    int flags;
    int slottype;
    DeviceInfo() asm("FUN_0918c594");
    ~DeviceInfo() asm("FUN_0918c5fc");
};

struct DeviceList {
    void clear() asm("FUN_0876fdc0");
    void append(const DeviceInfo *d) asm("FUN_0877161c");
};

struct MediaList {
    char pad[0xb0];
    DeviceList devices;
    char pad1[0x280 - 0xb0 - sizeof(DeviceList)];
    int sdMode;
    char pad2[0x34c - 0x284];
    int removable;
    void update(int x) asm("FUN_0876ebb4");
    void notify(unsigned event) asm("FUN_0918cf44");
};

extern "C" {
extern const char s_095e7534[], s_095e756c[], s_095e758c[], s_095e759c[];

void FUN_08771638(MediaList *self, int *status, ResultSet *rs)
{
    Log log(d_09cf7930);

    if (*status != 0) {
        if (log.enabled(2))
            log.error(s_095e7534, *status);
    } else
        log.printf(s_095e756c);
    unsigned n = rs->count();
    if (n == 0) {
        log.warn(s_095e759c);
        return;
    }
    Row row;
    Variant v;
    String name;
    DeviceInfo info;
    self->devices.clear();
    for (unsigned i = 0; i < n; i++) {
        rs->row(i, row);
        info.f16 = 1;
        info.flags = 1;
        v = row.get(0);
        info.id = v.toInt64();
        v = row.get(2);
        name = v.toString();
        v = row.get(1);
        info.slottype = v.toInt();
        switch (v.toUInt64()) {
        case 1: info.type = 2; break;
        case 2: info.type = 3; break;
        case 3: info.type = 0; break;
        case 4: info.type = name == String(s_095e758c) ? 2 : 8; break;
        case 5: case 6: info.type = 5; break;
        case 7:
            info.type = 5;
            if (self->sdMode == 1)
                info.flags &= ~8;
            else
                info.flags |= 8;
            break;
        case 8: info.type = 1; break;
        case 9: info.type = 10; break;
        case 10: info.type = 12; break;
        default: info.type = 8; break;
        }
        if (info.type == 0 || info.type == 2 || info.type == 3) {
            if (self->removable)
                info.flags |= 8;
            else
                info.flags &= ~8;
        }
        self->devices.append(&info);
    }
    info.id = 0;
    info.type = 8;
    info.f16 = 1;
    info.flags = 1;
    info.slottype = 0;
    info.f12 = 0;
    self->devices.append(&info);
    self->update(0);
    self->notify(0xc0000002);
}
}
