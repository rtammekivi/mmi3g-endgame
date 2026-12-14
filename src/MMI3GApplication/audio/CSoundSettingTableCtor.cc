/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CSoundSettingTableC1Ei=0x08377bac _ZN18CSoundSettingTableD1Ev=0x08377c54 _ZTV18CSoundSettingTable=0x0949aa8c _ZN7SSEntryC1Ev=0x08377814 _ZN7SSEntryD1Ev=0x08377834 _ZN7SSEntryaSERKS_=0x083778f8 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceSoundTableCtor __asm__("d_09cd94cc");
extern const char msgSoundTableCtor[] __asm__("s_094a477c");

struct SSEntry {
    SSEntry();
    ~SSEntry();
    SSEntry &operator=(const SSEntry &);
    int m_0;
    short *values;
    int m_8;
    int m_12;
};

extern SSEntry g_ssDefaults[36] __asm__("d_09cd9250");

class CSoundSettingTable {
public:
    CSoundSettingTable(int mode);
    virtual ~CSoundSettingTable();
    virtual void changed(int entry, int source);
    void update() __asm__("FUN_08377a70");
    SSEntry entry[36];
    short ***current;
    int mode;
};

CSoundSettingTable::CSoundSettingTable(int m) : mode(m)
{
    CHBTrace trace(&traceSoundTableCtor);
    for (int i = 0; i < 36; i++)
        entry[i] = g_ssDefaults[i];
    update();
    trace.info(msgSoundTableCtor);
}

CSoundSettingTable::~CSoundSettingTable()
{
}
