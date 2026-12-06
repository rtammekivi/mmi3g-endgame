/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "../hb/CHBTrace.h"

extern const CHBTraceInfo traceDevCtrl __asm__("d_09cdbf14");
extern const char msgBrightness[] __asm__("s_09513554");
extern const char msgContrast[] __asm__("s_0951359c");
extern const char msgColor[] __asm__("s_095135e0");
extern const char msgTint[] __asm__("s_09513620");
extern const char msgVideoStandard[] __asm__("s_09513660");
extern const char msgVideoViewport[] __asm__("s_095136a8");
extern const char msgVideoWatchdog[] __asm__("s_095136f0");

class CVideoManagerBase {
public:
    void setProfile(const int &feature) __asm__("FUN_08429f54");
};

class CVideoManagementDevCtrl {
public:
    void onDataSetProfileBrightnessTableChanged() __asm__("FUN_0842ec60");
    void onDataSetProfileContrastTableChanged() __asm__("FUN_0842ecd4");
    void onDataSetProfileColorTableChanged() __asm__("FUN_0842ed48");
    void onDataSetProfileTintTableChanged() __asm__("FUN_0842edbc");
    void onDataSetProfileVideoStandardTableChanged() __asm__("FUN_0842ee30");
    void onDataSetProfileVideoViewportTableChanged() __asm__("FUN_0842eea4");
    void onDataSetProfileVideoWatchdogTableChanged() __asm__("FUN_0842ef18");

private:
    char m_pad[0x380];
    CVideoManagerBase m_manager;
    char m_pad2[0x414 - 0x381];
    int m_loaded[7];
};

void CVideoManagementDevCtrl::onDataSetProfileBrightnessTableChanged()
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgBrightness);
    m_manager.setProfile(0);
    m_loaded[0] = 1;
}

void CVideoManagementDevCtrl::onDataSetProfileContrastTableChanged()
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgContrast);
    m_manager.setProfile(1);
    m_loaded[1] = 1;
}

void CVideoManagementDevCtrl::onDataSetProfileColorTableChanged()
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgColor);
    m_manager.setProfile(2);
    m_loaded[2] = 1;
}

void CVideoManagementDevCtrl::onDataSetProfileTintTableChanged()
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgTint);
    m_manager.setProfile(3);
    m_loaded[3] = 1;
}

void CVideoManagementDevCtrl::onDataSetProfileVideoStandardTableChanged()
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgVideoStandard);
    m_manager.setProfile(4);
    m_loaded[4] = 1;
}

void CVideoManagementDevCtrl::onDataSetProfileVideoViewportTableChanged()
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgVideoViewport);
    m_manager.setProfile(5);
    m_loaded[5] = 1;
}

void CVideoManagementDevCtrl::onDataSetProfileVideoWatchdogTableChanged()
{
    CHBTrace trace(&traceDevCtrl);
    trace.info(msgVideoWatchdog);
    m_manager.setProfile(8);
    m_loaded[6] = 1;
}
