/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSoundTableReset __asm__("d_09cd949c");
extern const CHBTraceInfo traceSoundTableMode __asm__("d_09cd94b4");
extern const char msgResetAll[] __asm__("s_094a4bf8");
extern const char msgReset[] __asm__("s_094a4c24");
extern const char msgModeChange[] __asm__("s_094a4c74");
extern const char msgModeDefaults[] __asm__("s_094a4ca0");
extern const char msgResetOne[] __asm__("s_094a4b84");
extern const char msgResetOneBad[] __asm__("s_094a4bb4");

struct SSEntry {
    SSEntry &operator=(const SSEntry &) __asm__("FUN_083778f8");
    int m_0;
    short *values;
    int m_8;
    int m_12;
};

struct SSSource {
    int id;
    char pad[0x90];
};

extern const unsigned g_ssSourceCount __asm__("d_094990e4");
extern const SSSource g_ssSources[] __asm__("d_0949aac4");
extern SSEntry g_ssDefaults[36] __asm__("d_09cd9250");

struct SSTable {
    virtual void v0();
    virtual void v1();
    virtual void changed(unsigned short i, int source);
    SSEntry entry[36];
    short ***current;
    int mode;
    void resetOne(const int &source) __asm__("FUN_083783dc");
};

void ssUpdate(SSTable *self) __asm__("FUN_08377a70");

void SSTable::resetOne(const int &source)
{
    CHBTrace trace(&traceSoundTableReset);
    trace.info(msgResetOne);
    if (g_ssSourceCount > (unsigned)source) {
        for (unsigned short i = 0; i <= 35; i++) {
            if (current[source][i]) {
                unsigned short idx = current[source][i] - entry[i].values;
                entry[i].values[idx] = g_ssDefaults[i].values[idx];
                changed(i, source);
            }
        }
    } else {
        trace.warning(msgResetOneBad);
    }
}

void ssResetAll(SSTable *self) __asm__("FUN_083784a4");
void ssResetAll(SSTable *self)
{
    CHBTrace trace(&traceSoundTableReset);
    trace.info(msgResetAll);
    for (unsigned short i = 0; i < g_ssSourceCount; i++) {
        int id = g_ssSources[i].id;
        self->resetOne(id);
    }
}

void ssReset(SSTable *self, const int &source) __asm__("FUN_08378528");
void ssReset(SSTable *self, const int &source)
{
    CHBTrace trace(&traceSoundTableReset);
    trace.info(msgReset);
    if (source != -3)
        self->resetOne(source);
    else
        ssResetAll(self);
}

void ssSetMode(SSTable *self, int mode) __asm__("FUN_08378590");
void ssSetMode(SSTable *self, int mode)
{
    CHBTrace trace(&traceSoundTableMode);
    if (self->mode != mode) {
        trace.warning(msgModeChange);
        trace.info(msgModeDefaults);
        for (int i = 0; i < 36; i++)
            self->entry[i] = g_ssDefaults[i];
        self->mode = mode;
        ssUpdate(self);
    }
}
