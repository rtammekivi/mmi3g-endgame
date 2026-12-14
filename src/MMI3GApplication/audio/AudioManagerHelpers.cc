/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN14AMPersistEntryD1Ev=0x0835cd58 _ZdaPv=0x0807e79c */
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
