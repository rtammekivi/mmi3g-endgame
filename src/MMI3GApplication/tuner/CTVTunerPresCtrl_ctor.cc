/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/lmgr */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CTVEpgDataVectorC1Ev=0x0847516c _ZN16CTVTunerPresCtrlC1Ev=0x089b0478 _ZTV16CTVTunerPresCtrl=0x09713f78 _ZN13CTVTunerProxyC2Ev=0x091bef64 _ZN16CTVTunerListenerC2Ev=0x08478ef4 _ZN24CVideoManagementListenerC2Ev=0x0847e948 _ZN17CTVTunerSubSystemC2Ev=0x08fbae8c _ZN12CPersistenceC2Ev=0x08527134 _ZN18CPersistenceClientC2Ev=0x0871a370 _ZN13CPresCtrlBaseC2Ev=0x08075388 gf_dev_attach=0x08049cc8 gf_display_attach=0x0804ae80 */
#include "CTVTunerPresCtrl.h"

struct gf_display_info_t {
    int m_0[2];
    unsigned short xres;
    unsigned short yres;
    int m_c[8];
};

extern "C" int gf_dev_attach(void **device, const char *name, void *info);
extern "C" int gf_display_attach(void **display, void *device, int index, gf_display_info_t *info);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceConstructor __asm__("d_09d084f0");
extern const char s_097146c8[] __asm__("s_097146c8");
extern const char s_09714630[] __asm__("s_09714630");
extern const char s_09714648[] __asm__("s_09714648");
extern const char s_097146d8[] __asm__("s_097146d8");
extern const char s_097146ec[] __asm__("s_097146ec");
extern const char s_09714708[] __asm__("s_09714708");
extern const char s_097141e0[] __asm__("s_097141e0");
extern const char s_0971473c[] __asm__("s_0971473c");
extern const char s_09714774[] __asm__("s_09714774");
extern const char s_097147a0[] __asm__("s_097147a0");
extern const char s_097147c8[] __asm__("s_097147c8");
extern const char s_097147f0[] __asm__("s_097147f0");
extern const char s_09714820[] __asm__("s_09714820");
extern const char s_09714864[] __asm__("s_09714864");
extern const char s_097148a0[] __asm__("s_097148a0");
extern const char s_097148e4[] __asm__("s_097148e4");
extern const char s_0971491c[] __asm__("s_0971491c");
extern const char s_09714960[] __asm__("s_09714960");
extern const char s_09714998[] __asm__("s_09714998");
extern const char s_097149e0[] __asm__("s_097149e0");

static inline const char *programName()
{
    return *getProgramName();
}

CTVTunerPresCtrl::CTVTunerPresCtrl()
    : m_tvTuner(getTVTuner(s_097146c8)),
      m_video(getVideoManagement(s_09714630)),
      m_persistence(getPersistence(s_09714648)),
      m_registry(getClientRegistry(s_097146d8)),
      m_displayManagement(getDisplayManagement(s_097146ec)),
      m_name(programName()),
      m_384(3),
      m_385(1),
      m_videoRunning(0),
      m_width(800),
      m_height(480),
      m_epgState(0)
{
    CHBTrace trace(&traceConstructor);
    trace.info(s_09714708);
    if (!m_registry)
        hbAssertFailed(80, s_097141e0);
    {
        CHBString name(programName());
        addClient(m_registry, name);
    }
    if (!m_persistence)
        hbAssertFailed(83, s_097141e0);
    addPersistenceClient(m_persistence, 0x80000003, this);
    addPersistenceClient(m_persistence, 0x80000002, this);
    createDisplayables();
    if (!m_tvTuner)
        hbAssertFailed(91, s_097141e0);
    startTVTuner(m_tvTuner, 1);
    addTVTunerListener(m_tvTuner, 0xc0000000, this);
    addTVTunerListener(m_tvTuner, 0xc0000001, this);
    addTVTunerListener(m_tvTuner, 0xc0000005, this);
    addTVTunerListener(m_tvTuner, 0xc000000e, this);
    addTVTunerListener(m_tvTuner, 0xc0000004, this);
    addTVTunerListener(m_tvTuner, 0xc0000002, this);
    addTVTunerListener(m_tvTuner, 0xc0000006, this);
    addTVTunerListener(m_tvTuner, 0xc000000d, this);
    addTVTunerListener(m_tvTuner, 0xc0000007, this);
    addTVTunerListener(m_tvTuner, 0xc0000009, this);
    addTVTunerListener(m_tvTuner, 0xc000000a, this);
    addTVTunerListener(m_tvTuner, 0xc000000b, this);
    addTVTunerListener(m_tvTuner, 0xc000000c, this);
    addTVTunerListener(m_tvTuner, 0xc000000f, this);
    addTVTunerListener(m_tvTuner, 0xc0000010, this);
    addTVTunerListener(m_tvTuner, 0xc0000011, this);
    addTVTunerListener(m_tvTuner, 0xc0000012, this);
    addTVTunerListener(m_tvTuner, 0xc0000014, this);
    addTVTunerListener(m_tvTuner, 0x80000004, this);
    addTVTunerListener(m_tvTuner, 0x80000001, this);
    addTVTunerListener(m_tvTuner, 0x80000007, this);
    addTVTunerListener(m_tvTuner, 0x80000010, this);
    addTVTunerListener(m_tvTuner, 0xc0000016, this);
    addTVTunerListener(m_tvTuner, 0x80000003, this);
    addTVTunerListener(m_tvTuner, 0x80000011, this);
    addTVTunerListener(m_tvTuner, 0xc0000003, this);
    addTVTunerListener(m_tvTuner, 0xc0000017, this);
    if (!m_video)
        hbAssertFailed(124, s_097141e0);
    addVideoListener(m_video, 0xc0000000, this);
    void *device;
    void *display;
    gf_display_info_t info;
    if (gf_dev_attach(&device, 0, 0) == 0) {
        if (gf_display_attach(&display, device, 0, &info) == 0) {
            m_width = info.xres;
            m_height = info.yres;
            trace.info(s_0971473c, m_width, m_height);
        } else
            trace.info(s_09714774);
    } else
        trace.info(s_097147a0);
    trace.info(s_097147c8, m_width, m_height);
    trace.info(s_097147f0, lmgrComponentConnect());
    trace.info(s_09714820, lmgrRegisterDisplayable(TVTUNER_DISPLAYABLE, m_width, m_height, 1));
    trace.info(s_09714864, lmgrUpdateVfb(TVTUNER_DISPLAYABLE));
    trace.info(s_097148a0, lmgrRegisterDisplayable(AUX1_DISPLAYABLE, m_width, m_height, 1));
    trace.info(s_097148e4, lmgrUpdateVfb(AUX1_DISPLAYABLE));
    trace.info(s_0971491c, lmgrRegisterDisplayable(AUX2_DISPLAYABLE, m_width, m_height, 1));
    trace.info(s_09714960, lmgrUpdateVfb(AUX2_DISPLAYABLE));
    trace.info(s_09714998, lmgrRegisterDisplayable(VIDEOTEXT_DISPLAYABLE, m_width, m_height, 1));
    trace.info(s_097149e0, lmgrUpdateVfb(VIDEOTEXT_DISPLAYABLE));
}
