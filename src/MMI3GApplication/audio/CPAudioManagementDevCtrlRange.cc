/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CAudioRangeC1Ev=0x08392cc4 _ZN11CAudioRangeD1Ev=0x08392cfa */
#include "CHBTrace.h"

extern const CHBTraceInfo traceDevCtrl __asm__("d_09cd9180");
extern const char msgVolumeRange[] __asm__("s_09495c9c");
extern const char msgBassRange[] __asm__("s_09495cd0");
extern const char msgTrebleRange[] __asm__("s_09495d04");
extern const char msgFaderRange[] __asm__("s_09495d38");
extern const char msgBalanceRange[] __asm__("s_09495d6c");
extern const char msgSubwooferRange[] __asm__("s_09495da4");
extern const char msgSurroundLevelRange[] __asm__("s_09495ddc");
extern const char msgVolumeLevelRange[] __asm__("s_09495e18");
extern const char msgInputGainRange[] __asm__("s_09495e60");

struct CAudioRange {
    CAudioRange();
    ~CAudioRange();
    short m_min;
    short m_max;
};

class CPAudioManagementDevCtrl {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void setVolumeRange(const CAudioRange &r);
    virtual void setBalanceRange(const CAudioRange &r);
    virtual void setBassRange(const CAudioRange &r);
    virtual void setTrebleRange(const CAudioRange &r);
    virtual void setFaderRange(const CAudioRange &r);
    virtual void setSubwooferRange(const CAudioRange &r);
    virtual void setSurroundLevelRange(const CAudioRange &r);
    virtual void setVolumeLevelRange(const CAudioRange &r);
    virtual void setInputGainRange(const CAudioRange &r);

    void volumeRange(const short &min, const short &max) __asm__("FUN_08367938");
    void bassRange(const short &min, const short &max) __asm__("FUN_083679bc");
    void trebleRange(const short &min, const short &max) __asm__("FUN_08367a40");
    void faderRange(const short &min, const short &max) __asm__("FUN_08367ac4");
    void balanceRange(const short &max, const short &min) __asm__("FUN_08367b48");
    void subwooferRange(const short &min, const short &max) __asm__("FUN_08367bcc");
    void surroundLevelRange(const short &min, const short &max) __asm__("FUN_08367c50");
    void volumeLevelRange(const short &min, const short &max) __asm__("FUN_08367cd4");
    void inputGainRange(const short &min, const short &max) __asm__("FUN_08367d58");
};

void CPAudioManagementDevCtrl::volumeRange(const short &min, const short &max)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgVolumeRange, min, max);
    CAudioRange r;
    r.m_min = min;
    r.m_max = max;
    setVolumeRange(r);
}

void CPAudioManagementDevCtrl::bassRange(const short &min, const short &max)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgBassRange, min, max);
    CAudioRange r;
    r.m_min = min;
    r.m_max = max;
    setBassRange(r);
}

void CPAudioManagementDevCtrl::trebleRange(const short &min, const short &max)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgTrebleRange, min, max);
    CAudioRange r;
    r.m_min = min;
    r.m_max = max;
    setTrebleRange(r);
}

void CPAudioManagementDevCtrl::faderRange(const short &min, const short &max)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgFaderRange, min, max);
    CAudioRange r;
    r.m_min = min;
    r.m_max = max;
    setFaderRange(r);
}

void CPAudioManagementDevCtrl::balanceRange(const short &max, const short &min)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgBalanceRange, min, max);
    CAudioRange r;
    r.m_min = min;
    r.m_max = max;
    setBalanceRange(r);
}

void CPAudioManagementDevCtrl::subwooferRange(const short &min, const short &max)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgSubwooferRange, min, max);
    CAudioRange r;
    r.m_min = min;
    r.m_max = max;
    setSubwooferRange(r);
}

void CPAudioManagementDevCtrl::surroundLevelRange(const short &min, const short &max)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgSurroundLevelRange, min, max);
    CAudioRange r;
    r.m_min = min;
    r.m_max = max;
    setSurroundLevelRange(r);
}

void CPAudioManagementDevCtrl::volumeLevelRange(const short &min, const short &max)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgVolumeLevelRange, min, max);
    CAudioRange r;
    r.m_min = min;
    r.m_max = max;
    setVolumeLevelRange(r);
}

void CPAudioManagementDevCtrl::inputGainRange(const short &min, const short &max)
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgInputGainRange, min, max);
    CAudioRange r;
    r.m_min = min;
    r.m_max = max;
    setInputGainRange(r);
}
