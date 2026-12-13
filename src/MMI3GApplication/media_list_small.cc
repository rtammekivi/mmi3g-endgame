/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN3LogC1EPv=0x08079758 _ZN3LogD1Ev=0x0807970c */
extern "C" char d_09cf784c[], s_095e6774[], d_09cf7864[], d_09cf7858[], d_09cf77d4[], s_095e5f48[], d_09cf7798[],
    s_095e60d4[], s_095e5d6c[];

struct Log {
    void *l;
    Log(void *ctx) asm("FUN_08079758");
    ~Log() asm("FUN_0807970c");
    void printf(const char *fmt, ...) asm("FUN_08079ddc");
    void warn(const char *fmt, ...) asm("FUN_08079c54");
};

struct Timer {
    void start(int interval, int count) asm("FUN_08094afc");
    int m_0[3];
    int m_12;
    int running() const { return m_12 != 0; }
};

struct Str {
    int assign(const char *s) asm("FUN_0806a1b8");
    int m_0;
};

struct MediaItem {
    long long msid;
    long long fid;
    int type;
    int m_20;
    Str name;
    int f28;
    int flags;
    int m_36[3];
    int state;
    int f52;
};

struct ItemList {
    int count;
    MediaItem &at(int i) asm("FUN_0876e604");
};

struct MediaList {
    char pad[0x6c];
    ItemList m_items;
    char pad1[0xb0 - 0x70];
    int m_b0;
    char pad2[0xdc - 0xb4];
    int m_dc;
    char pad3[0x284 - 0xe0];
    Timer m_284;
    const int &dc() const { return m_dc; }
    const int &b0() const { return m_b0; }
    const int &c6c() const { return m_items.count; }
    void notify(unsigned id) asm("FUN_0918cf44");
};

extern "C" {

int FUN_0876d87c(void *self, MediaItem *item, int flags)
{
    Log log(d_09cf7858);
    int result = flags;
    if (item->type != 10) {
        result = -3;
        result &= flags;
    }
    item->flags = flags;
    return result;
}

void FUN_0876d644(void *self, MediaItem *item, unsigned flags)
{
    Log log(d_09cf7864);
    if ((flags >> 4) & 1)
        item->f28 |= 0x400;
    else
        item->f28 &= ~0x400;
    if ((flags >> 3) & 1)
        item->f28 |= 0x20;
    else
        item->f28 &= ~0x20;
    item->flags = flags;
    if ((flags >> 5) & 1)
        item->f28 |= 0x40;
    else
        item->f28 &= ~0x40;
    item->flags = flags;
}

void FUN_0876e960(void *self, void *event);
void FUN_0876f314(void *self, void *event);

void FUN_0876f52c(void *self, void *event, int type)
{
    Log log(d_09cf784c);
    switch (type) {
    case 0:
        FUN_0876e960(self, event);
        break;
    case 1:
        FUN_0876f314(self, event);
        break;
    default:
        log.warn(s_095e6774);
        break;
    }
}

void FUN_0876dc08(MediaList *self)
{
    if (self->dc() == 0 && self->b0() > 0 && self->c6c() > 0) {
        Timer *timer = &self->m_284;
        if (!timer->running()) {
            Log log(d_09cf77d4);
            log.printf(s_095e5f48);
        }
        timer->start(30000, 1);
    }
}

void FUN_0876e708(MediaList *self, const long long &fid)
{
    Log log(d_09cf7798);
    ItemList *l = &self->m_items;
    __asm__("" : "+r"(l));
    for (int i = 0; i < l->count; i++) {
        MediaItem &e = l->at(i);
        register long long id __asm__("r6") = e.fid;
        if (id == fid) {
            log.printf(s_095e60d4);
            register int z __asm__("r3") = 0;
            e.state = 4;
            e.flags = z;
            e.f52 = z;
            e.fid = 0;
            e.type = 10;
            e.f28 = z;
            e.name.assign(s_095e5d6c);
            self->notify(0xc0000000);
            break;
        }
    }
}

}
