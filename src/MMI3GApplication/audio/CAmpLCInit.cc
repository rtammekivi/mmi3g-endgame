/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAmpLCSend __asm__("d_09cd9580");
extern const char msgSetReferenceChannel[] __asm__("s_094e296c");
extern const char msgSetSamplingFrequency[] __asm__("s_094e29a4");
extern const char msgRangeRetriesDone[] __asm__("s_094e29dc");
extern const char msgGetSoundRange[] __asm__("s_094e2a28");
extern const char msgListRetriesDone[] __asm__("s_094e2a60");
extern const char msgGetSoundList[] __asm__("s_094e2aa8");
extern const char msgInitFinished[] __asm__("s_094e2adc");

struct CAmpTargetSoundRange {
    int update() __asm__("FUN_08372a68");
    int get(int mode, int index) __asm__("FUN_08c5c738");
};

struct CAmpTargetSoundList {
    int set(int index) __asm__("FUN_08382940");
    int update() __asm__("FUN_08372f68");
    int finish(int mode) __asm__("FUN_08c5ae20");
};

struct CAmpTargetReference {
    int setA(int value) __asm__("FUN_08382980");
    int setB(int value) __asm__("FUN_083829cc");
    int setC(int value) __asm__("FUN_08382a18");
    int update() __asm__("FUN_083734c0");
    int finish(int mode) __asm__("FUN_08c5ae20");
};

struct CAmpTargetSampling {
    int setA(int value) __asm__("FUN_08382b14");
    int setB(int value) __asm__("FUN_08382b60");
    int setC(int value) __asm__("FUN_08382bac");
    int setD(int value) __asm__("FUN_08382bf8");
    int update() __asm__("FUN_08373ca0");
    int finish(int mode) __asm__("FUN_08c5ae20");
};

struct CAmpSendTargets {
    char m_0[8];
    void *m_8;
    char m_12[48];
};

struct CAmpSendTargets2 {
    int m_0;
    CAmpTargetSoundRange *m_soundRange;
    CAmpTargetSoundList *m_soundList;
    CAmpTargetReference *m_reference;
    CAmpTargetSampling *m_sampling;
    char m_20[28];
};

class CAmpLC {
public:
    void initializeAmplifier() __asm__("FUN_08383604");

private:
    void initFinished(void *p) __asm__("FUN_08382090");

    char m_pad[64];
    CAmpSendTargets m_targets;
    CAmpSendTargets2 m_targets2;
    char m_ac[0x60];
    int m_10c;
    unsigned char m_rangeRetries;
    char m_111[3];
    int m_114;
    unsigned char m_listRetries;
    char m_119[11];
    int m_124;
};

void CAmpLC::initializeAmplifier()
{
    CHBTrace t(&traceAmpLCSend);
    if (!m_124) {
        m_124 = 1;
        t.info(msgSetReferenceChannel);
        m_targets2.m_reference->setA(1);
        m_targets2.m_reference->setB(1);
        m_targets2.m_reference->setC(1);
        m_targets2.m_reference->update();
        m_targets2.m_reference->finish(2);
        t.info(msgSetSamplingFrequency);
        m_targets2.m_sampling->setA(0);
        m_targets2.m_sampling->setB(0);
        m_targets2.m_sampling->setC(0);
        m_targets2.m_sampling->setD(0);
        m_targets2.m_sampling->update();
        m_targets2.m_sampling->finish(2);
    }
    if (!m_10c) {
        if (m_rangeRetries > 2) {
            t.error(msgRangeRetriesDone);
            m_10c = 2;
        } else {
            t.info(msgGetSoundRange);
            m_targets2.m_soundRange->update();
            m_targets2.m_soundRange->get(1, -1);
        }
    } else if (!m_114) {
        if (m_listRetries > 2) {
            t.error(msgListRetriesDone);
            m_114 = 2;
        } else {
            t.info(msgGetSoundList);
            m_targets2.m_soundList->set(0);
            m_targets2.m_soundList->update();
            m_targets2.m_soundList->finish(1);
        }
    } else {
        t.info(msgInitFinished);
        initFinished(m_targets.m_8);
    }
}

extern const char msgLensState[] __asm__("s_094e2b18");
extern const char msgLensesIn[] __asm__("s_094e2b48");
extern const char msgLensesOut[] __asm__("s_094e2b70");
extern const char msgLensesInvalid[] __asm__("s_094e2b9c");

struct CAmpTargetLenses {
    int set(int out) __asm__("FUN_08382c9c");
    int update() __asm__("FUN_083741f0");
    int finish(int mode) __asm__("FUN_08c5b6ac");
};

struct CAmpLensTargets {
    char m_0[64];
    int m_64;
    int m_68;
    int m_state;
    char m_76[48];
    char m_124[24];
    CAmpTargetLenses *m_lenses;
    char m_152[112];
    int m_lensesOut;
};

int processMovingLenses(CAmpLensTargets *self, int state) __asm__("FUN_083837b4");
int processMovingLenses(CAmpLensTargets *self, int state)
{
    CHBTrace t(&traceAmpLCSend);
    t.info(msgLensState, state);
    int ret = 0;
    if (self->m_state == 3) {
        switch (state) {
        case 1:
            t.info(msgLensesIn);
            self->m_lenses->set(0);
            self->m_lenses->update();
            self->m_lenses->finish(2);
            self->m_lensesOut = 0;
            break;
        case 2:
            t.info(msgLensesOut);
            self->m_lenses->set(1);
            self->m_lenses->update();
            self->m_lenses->finish(2);
            self->m_lensesOut = 1;
            break;
        case 0:
            break;
        default:
            t.error(msgLensesInvalid);
        }
        ret = self->m_lensesOut ? 2 : 1;
    }
    return ret;
}
