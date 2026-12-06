/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN3LogC1EPv=0x08079758 _ZN3LogD1Ev=0x0807970c */
extern "C" char d_09cf784c[], s_095e6774[], d_09cf7864[], d_09cf7858[], d_09cf77d4[], s_095e5f48[];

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

struct MediaItem {
    long long msid;
    long long fid;
    int type;
    int m_20;
    int m_24;
    int f28;
    int flags;
};

struct MediaList {
    char pad[0x6c];
    int m_6c;
    char pad1[0xb0 - 0x70];
    int m_b0;
    char pad2[0xdc - 0xb4];
    int m_dc;
    char pad3[0x284 - 0xe0];
    Timer m_284;
    const int &dc() const { return m_dc; }
    const int &b0() const { return m_b0; }
    const int &c6c() const { return m_6c; }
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

}
