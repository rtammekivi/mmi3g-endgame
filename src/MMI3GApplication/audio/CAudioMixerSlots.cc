/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
int ssGetValue(void *table, int source, int feature) __asm__("FUN_083780a8");

void amGetPair(char *self, int source, int f1, short *v1, int f2, short *v2) __asm__("FUN_0837cdb4");
void amGetPair(char *self, int source, int f1, short *v1, int f2, short *v2)
{
    *v1 = ssGetValue(*(void **)(self + 0x1fc), source, f1);
    *v2 = ssGetValue(*(void **)(self + 0x1fc), source, f2);
}

int mixerConnState(void *mgr, int id) __asm__("FUN_08385710");

int mixerIsActive(char *self, const int &id) __asm__("FUN_08379180");
int mixerIsActive(char *self, const int &id)
{
    switch (mixerConnState(*(void **)(self + 0x1f4), id)) {
    case 5:
    case 6:
    case 7:
    case 9:
        return 1;
    }
    return 0;
}

struct MixerSlot {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
};

void mixerResetSlots(MixerSlot *self) __asm__("FUN_08379278");
void mixerResetSlots(MixerSlot *self)
{
    for (int i = 0; i < 12; i++) {
        self[i].m_12 = -1;
        self[i].m_16 = 0;
        self[i].m_20 = 0;
        self[i].m_24 = 0;
    }
}

struct MXMgr {
    int state(const int &conn) __asm__("FUN_0837dc20");
};
struct MXSub {
    char pad[52];
    MXMgr *mgr;

};
struct MX {
    char pad[0x1bc];
    MXSub sub;
    bool noneIdle() __asm__("FUN_08379adc");
};
bool MX::noneIdle()
{
    if (sub.mgr->state(0xea) != 6)
        if (sub.mgr->state(0xeb) != 6)
            if (sub.mgr->state(0xd0) != 6)
                if (sub.mgr->state(0xd1) != 6)
                    return true;
    return false;
}
