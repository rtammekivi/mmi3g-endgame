/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN14AMPersistEntryD1Ev=0x0835cd58 _ZdaPv=0x0807e79c _ZGVZ9amNextBitPvjiE6s_bits=0x09cd9520 _ZZ9amNextBitPvjiE6s_bits=0x09cd9530 _ZN7AMGuardD1Ev=0x0837cfec _ZN8AMSourceC1Ev=0x0837d89c _ZGVZ16amSourceInstancevE5guard=0x09cd9528 _ZZ16amSourceInstancevE5guard=0x09cd9534 atexit=0x0804bfac __tcf_0=0x0837d028 */
struct AMPersistEntry {
    ~AMPersistEntry();
    int m_0[4];
};

struct AMPersistBuf {
    char *data;
    AMPersistEntry *entries;
};

void amPersistFree(AMPersistBuf *self) __asm__("FUN_0837cf8c");
void amPersistFree(AMPersistBuf *self)
{
    if (self->data)
        delete[] self->data;
    delete[] self->entries;
}

struct AMSlot {
    int m_0;
    int m_4;
    int pad[6];
};

extern const unsigned g_amSlotCount __asm__("d_094990e4");

void amClearSlots(AMSlot **self) __asm__("FUN_0837dc98");
void amClearSlots(AMSlot **self)
{
    for (unsigned i = 0; i < g_amSlotCount; i++)
        (*self)[i].m_4 = 0;
}

struct AMMgr {
    char pad[16];
    void *table;
    void *mixer;
};
void amTableReset(void *) __asm__("FUN_0837dbdc");
void amMgrDefault(AMMgr *) __asm__("FUN_0838053c");
void amMixerApply(void *) __asm__("FUN_0837ab64");

void amMgrReset(AMMgr *self, int apply) __asm__("FUN_083805dc");
void amMgrReset(AMMgr *self, int apply)
{
    amTableReset(self->table);
    if (!apply)
        amMgrDefault(self);
    else
        amMixerApply(self->mixer);
}

extern const char audioSourceName_s_094e2310[] __asm__("s_094e2310");
extern const char audioSourceName_s_094e231c[] __asm__("s_094e231c");
extern const char audioSourceName_s_094e232c[] __asm__("s_094e232c");
extern const char audioSourceName_s_094e2338[] __asm__("s_094e2338");
extern const char audioSourceName_s_094e2340[] __asm__("s_094e2340");
extern const char audioSourceName_s_094e234c[] __asm__("s_094e234c");
extern const char audioSourceName_s_094e2358[] __asm__("s_094e2358");
extern const char audioSourceName_s_094e2364[] __asm__("s_094e2364");
extern const char audioSourceName_s_094e2370[] __asm__("s_094e2370");
extern const char audioSourceName_s_094e237c[] __asm__("s_094e237c");
extern const char audioSourceName_s_094e238c[] __asm__("s_094e238c");
extern const char audioSourceName_s_094e2398[] __asm__("s_094e2398");
extern const char audioSourceName_s_094e23a4[] __asm__("s_094e23a4");
extern const char audioSourceName_s_094e23b4[] __asm__("s_094e23b4");
extern const char audioSourceName_s_094e23c4[] __asm__("s_094e23c4");
const char *audioSourceName(int v) __asm__("FUN_08381cb0");
const char *audioSourceName(int v)
{
    switch (v) {
    case 1:
        return audioSourceName_s_094e2310;
    case 0:
        return audioSourceName_s_094e231c;
    case 5:
        return audioSourceName_s_094e232c;
    case 19:
        return audioSourceName_s_094e2338;
    case 14:
        return audioSourceName_s_094e2340;
    case 15:
        return audioSourceName_s_094e234c;
    case 17:
        return audioSourceName_s_094e2358;
    case 18:
        return audioSourceName_s_094e2364;
    case 9:
        return audioSourceName_s_094e2370;
    case 10:
        return audioSourceName_s_094e237c;
    case 16:
        return audioSourceName_s_094e238c;
    case 11:
        return audioSourceName_s_094e2398;
    case 12:
        return audioSourceName_s_094e23a4;
    case -2:
        return audioSourceName_s_094e23b4;
    default:
        return audioSourceName_s_094e23c4;
    }
}

struct AMIntList {
    int count;
    int &at(int i) __asm__("FUN_08073230");
};

struct AMIndex {
    char pad[20];
    AMIntList list;
    int get(const unsigned char &i) __asm__("FUN_0837e258");
};

int AMIndex::get(const unsigned char &i)
{
    AMIntList *l = &list;
    int n = l->count;
    if (i >= n)
        return -1;
    return l->at(i);
}

extern signed char g_amBitPos __asm__("d_09a36b74");

int amNextBit(void *self, unsigned mask, int restart) __asm__("FUN_0837cf24");
int amNextBit(void *self, unsigned mask, int restart)
{
    signed char pos = 1;
    static unsigned s_bits = mask << 1;
    if (restart) {
        mask = s_bits >> 1;
        pos = g_amBitPos + 1;
    }
    for (;;) {
        if (mask & 1)
            break;
        mask >>= 1;
        pos++;
        if (!mask)
            break;
    }
    s_bits = mask;
    g_amBitPos = pos;
    return mask ? pos : -1;
}

struct AMGuard {
    ~AMGuard();
};

struct AMSource {
    AMSource();
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    int m_0;
    int m_4;
};
extern AMSource *g_amSource __asm__("d_09a336f0");

AMSource *amSourceInstance() __asm__("FUN_0837da6c");
AMSource *amSourceInstance()
{
    static AMGuard guard;
    if (!g_amSource)
        g_amSource = new AMSource;
    return g_amSource;
}
