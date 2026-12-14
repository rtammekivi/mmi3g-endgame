/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN10AMChanListD2Ev=0x08383aa0 _ZN10AMChanListD1Ev=0x08383b00 _ZN10AMChanListD0Ev=0x08383b60 _ZTV10AMChanList=0x094e2c10 _ZN9AMChanEntD1Ev=0x08383a4c _ZdlPv=0x0807e414 */
#pragma interface
void amFree(void *) __asm__("FUN_0805e7a0");

struct AMChanEnt {
    ~AMChanEnt();
    long long m_0;
    int m_8;
};

AMChanEnt::~AMChanEnt()
{
    m_8 = 0;
    m_0 = 0;
}

class AMChanList {
public:
    virtual ~AMChanList();
    AMChanEnt **entries;
};

AMChanList::~AMChanList()
{
    if (entries) {
        for (int i = 0; i < 26; i++)
            delete entries[i];
        amFree(entries);
    }
}

int ampBaseSelect2(char *self, char *list, int idx, int arg) __asm__("FUN_08c62410");
int ampBaseSelect3(char *self, char *list, int idx, int arg) __asm__("FUN_08c639d8");
int ampIsSet(char *list, int i) __asm__("FUN_0809b520");
void ampSet(char *list, int i) __asm__("FUN_0809b566");

int ampSelectScaled(char *self, int idx, int arg) __asm__("FUN_08382524");
int ampSelectScaled(char *self, int idx, int arg)
{
    int r = ampBaseSelect2(self, self + 0x1b8, idx, arg);
    if (!ampIsSet(self + 0x178, idx * *(unsigned char *)(self + 0x1a9)) && r)
        ampSet(self + 0x178, idx * *(unsigned char *)(self + 0x1a9));
    return r;
}

int ampSelect3(char *self, int idx, int arg) __asm__("FUN_08382cf4");
int ampSelect3(char *self, int idx, int arg)
{
    int r = ampBaseSelect3(self, self + 0x260, idx, arg);
    if (!ampIsSet(self + 0x178, idx) && r)
        ampSet(self + 0x178, idx);
    return r;
}
