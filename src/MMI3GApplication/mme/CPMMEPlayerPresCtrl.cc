/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CPlayerStatusC1ERKS_=0x0845fba0 _ZN13CPlayerStatusD1Ev=0x0845fbb4 */
#include "CHBTrace.h"
#include "CPMMEPlayerPresCtrl.h"

extern const CHBTraceInfo traceSetEntry __asm__("d_09cf8624");
extern const CHBTraceInfo traceRequestPlay __asm__("d_09cf85ac");
extern const CHBTraceInfo traceRequestResume __asm__("d_09cf85b8");
extern const CHBTraceInfo traceRequestStop __asm__("d_09cf8540");
extern const CHBTraceInfo traceRequestSeek __asm__("d_09cf8594");
extern const char msgSetEntry[] __asm__("s_095ecbe0");
extern const char msgRequestPlay[] __asm__("s_095ecc24");
extern const char msgRequestResume[] __asm__("s_095ecc60");
extern const char msgRequestStop[] __asm__("s_095ecc9c");
extern const CHBTraceInfo traceChangeFolder __asm__("d_09cf860c");
extern const CHBTraceInfo traceList __asm__("d_09cf8690");
extern const CHBTraceInfo traceExecuteMenuCmd __asm__("d_09cf8570");
extern const CHBTraceInfo traceSetAudioStream __asm__("d_09cf8420");
extern const CHBTraceInfo traceSetVideoFormat __asm__("d_09cf8438");
extern const CHBTraceInfo traceSetSubtitle __asm__("d_09cf842c");
extern const CHBTraceInfo traceDetailInfo __asm__("d_09cf85a0");
extern const CHBTraceInfo traceSetFolderForPlayMode __asm__("d_09cf85d0");
extern const CHBTraceInfo traceSetPlaybackFolderPath __asm__("d_09cf8588");
extern const CHBTraceInfo traceSetDeviceIsReadyForPlayback __asm__("d_09cf8504");
void postRequest(void *o, unsigned long long key, int a, int b, int e, int f, const int &z) __asm__("FUN_0918d768");
const char *playbackStateName(int state) __asm__("FUN_0879e3fc");

C_095fb50c_0 &CPMMEPlayerPresCtrl::active()
{
    switch (m_mode) {
    case 1:
        return *(C_095fb50c_0 *)((char *)this + 0x19f8);
    case 2:
        return *(C_095fb50c_0 *)((char *)this + 0x200c);
    case 3:
        return *(C_095fb50c_0 *)((char *)this + 0x2618);
    default:
        return *(C_095fb50c_0 *)((char *)this + 0x914);
    }
}

void CPMMEPlayerPresCtrl::requestSetEntry(const unsigned long long &entryID, const int &timePos)
{
    CHBTrace trace(&traceSetEntry);
    trace.info(msgSetEntry, entryID, timePos);
    active().requestSetEntry(entryID, timePos);
}

void CPMMEPlayerPresCtrl::requestPlay()
{
    CHBTrace trace(&traceRequestPlay);
    if (trace.isEnabled(64))
        trace.debug(msgRequestPlay, playbackStateName(playbackState()));
    m_seeking = 0;
    active().requestPlay();
}

void CPMMEPlayerPresCtrl::requestResume()
{
    CHBTrace trace(&traceRequestResume);
    if (trace.isEnabled(64))
        trace.debug(msgRequestResume, playbackStateName(playbackState()));
    m_seeking = 0;
    active().requestResume();
}

void CPMMEPlayerPresCtrl::requestStop()
{
    CHBTrace trace(&traceRequestStop);
    if (trace.isEnabled(64))
        trace.debug(msgRequestStop, playbackStateName(playbackState()));
    m_seeking = 0;
    active().requestStop();
}

void CPMMEPlayerPresCtrl::requestSeek(const int &direction, const int &rate)
{
    CHBTrace trace(&traceRequestSeek);
    int interval = active().requestSeek(direction, rate);
    m_seeking = interval != 1000;
}

void CPMMEPlayerPresCtrl::requestChangeFolder(const void *folder)
{
    CHBTrace trace(&traceChangeFolder);
    active().requestChangeFolder(folder);
}

void CPMMEPlayerPresCtrl::requestList(int a, int b, int c, int d)
{
    CHBTrace trace(&traceList);
    active().requestList(a, b, c, d);
}

void CPMMEPlayerPresCtrl::requestExecuteMenuCmd(const int &cmd)
{
    CHBTrace trace(&traceExecuteMenuCmd);
    active().requestExecuteMenuCmd(cmd);
}

void CPMMEPlayerPresCtrl::requestSetAudioStream(const int &index)
{
    CHBTrace trace(&traceSetAudioStream);
    active().requestSetAudioStream(index);
}

void CPMMEPlayerPresCtrl::requestSetVideoFormat(const int &format)
{
    CHBTrace trace(&traceSetVideoFormat);
    active().requestSetVideoFormat(format);
}

void CPMMEPlayerPresCtrl::requestSetSubtitle(const int &index)
{
    CHBTrace trace(&traceSetSubtitle);
    active().requestSetSubtitle(index);
}

void CPMMEPlayerPresCtrl::requestDetailInfo(const long long &entryID)
{
    CHBTrace trace(&traceDetailInfo);
    active().requestDetailInfo(entryID);
}

void CPMMEPlayerPresCtrl::setFolderForPlayMode(const unsigned long long &entryID, const long long &folderID, int b,
                                               int c, const long long &contentType)
{
    CHBTrace trace(&traceSetFolderForPlayMode);
    active().setFolderForPlayMode(entryID, folderID, b, c, contentType);
}

void CPMMEPlayerPresCtrl::setPlaybackFolderPath(CPFolderPath &path, const CHBString &name, const long long &unused,
                                                const long long &entryID, int flags)
{
    CHBTrace trace(&traceSetPlaybackFolderPath);
    active().setPlaybackFolderPath(path, name, unused, entryID, flags);
}

void CPMMEPlayerPresCtrl::setDeviceIsReady(const unsigned long long &entryID, const long long &folderID, int b, int c,
                                           const long long &contentType)
{
    setDeviceIsReadyForPlayback(entryID, folderID, b, c, contentType);
}

void CPMMEPlayerPresCtrl::s97(const int &a)
{
    m_8f4 = 2;
    sync();
    s8(a);
}

void CPMMEPlayerPresCtrl::s98()
{
    s10();
}

void CPMMEPlayerPresCtrl::s99()
{
    s17();
}

void CPMMEPlayerPresCtrl::s100(int a)
{
    s5(a);
}

extern const CHBTraceInfo traceS101 __asm__("d_09cf83d8");

void CPMMEPlayerPresCtrl::s101(const int &a)
{
    CHBTrace trace(&traceS101);
    s15(a);
}

void CPMMEPlayerPresCtrl::s102()
{
    s4();
}

void CPMMEPlayerPresCtrl::s103()
{
    s29();
}

void CPMMEPlayerPresCtrl::s104()
{
    s39();
}

void CPMMEPlayerPresCtrl::s105(const unsigned long long &a, const int &b)
{
    requestSetEntry(a, b);
}

void CPMMEPlayerPresCtrl::s106()
{
    s60();
}

void CPMMEPlayerPresCtrl::s107()
{
    s63();
}

void CPMMEPlayerPresCtrl::s108()
{
    s64();
}

void CPMMEPlayerPresCtrl::s109()
{
    s62();
}

void CPMMEPlayerPresCtrl::s123()
{
    s12();
}

void *CPMMEPlayerPresCtrl::s112()
{
    return (char *)this + 0xb0;
}

void *CPMMEPlayerPresCtrl::s113()
{
    return (char *)this + 0x88;
}

void *CPMMEPlayerPresCtrl::s114()
{
    return (char *)this + 0x17c;
}

void *CPMMEPlayerPresCtrl::s116()
{
    return (char *)this + 0x19c;
}

extern const CHBTraceInfo traceS91 __asm__("d_09cf848c");
extern const CHBTraceInfo traceS120 __asm__("d_09cf83c0");
extern const CHBTraceInfo traceReset __asm__("d_09cf84a4");
extern const char msgResetMode[] __asm__("s_095ecb14");
extern const char msgResetFormat[] __asm__("s_095ecb40");

void CPMMEPlayerPresCtrl::s91()
{
    CHBTrace trace(&traceS91);
    m_5c0.b();
    s121(1);
}

void CPMMEPlayerPresCtrl::s120(const int *a, int b)
{
    CHBTrace trace(&traceS120);
    m_5c0.a(a[2], a, a + 5, b);
}

void CPMMEPlayerPresCtrl::s81(const int *e)
{
    if (e[7] == 0xc0000005)
        handleEvent(e);
}

void CPMMEPlayerPresCtrl::clearBrowse()
{
    m_5c0.c();
}

void CPMMEPlayerPresCtrl::s121One()
{
    s121(1);
}

void CPMMEPlayerPresCtrl::resetMode()
{
    CHBTrace trace(&traceReset);
    trace.info(msgResetMode);
    s40(0);
    trace.info(msgResetFormat);
    requestSetVideoFormat(5);
}

extern const CHBTraceInfo traceSave __asm__("d_09cf836c");
extern const char msgSave[] __asm__("s_095ecb00");
void playerSave(CPMMEPlayer *player) __asm__("FUN_08462428");

void CPMMEPlayerPresCtrl::saveTracksession()
{
    CHBTrace trace(&traceSave);
    int result = 4;
    if (m_player->m_124 == 2) {
        CPlayerStatus status(m_player->m_status);
        switch (status.m_state) {
        case 0:
        case 3:
        case 4:
        case 5:
        case 6:
            trace.info(msgSave);
            playerSave(m_player);
            m_player->stop();
        }
    }
    m_store->save((char *)this + 0x3e8, &result);
}

extern const CHBTraceInfo traceRequestPause __asm__("d_09cf8618");
extern const char msgRequestPause[] __asm__("s_095ee51c");

void CPMMEPlayerPresCtrl::requestPause()
{
    CHBTrace trace(&traceRequestPause);
    if (trace.isEnabled(64))
        trace.debug(msgRequestPause, playbackStateName(playbackState()));
    m_seeking = 0;
    if (m_7e0.pending())
        pauseHandler();
    active().requestPause();
}

extern const CHBTraceInfo traceApplyState __asm__("d_09cf8444");

void CPMMEPlayerPresCtrl::applyState(int state)
{
    CHBTrace trace(&traceApplyState);
    int value = -1;
    m_2c4.stop();
    switch (state) {
    case 1:
        value = 2;
        break;
    case 2:
    case 5:
        value = 1;
        break;
    case 3:
        value = 1;
        break;
    case 8:
        m_2c4.start(30000, 1);
        break;
    case 0:
    case 4:
    case 6:
    case 7:
        break;
    default:
        value = -1;
        break;
    }
    s6(value);
}

extern const CHBTraceInfo traceMaxTempChanged __asm__("d_09cf84bc");
extern const char msgMaxTempChanged[] __asm__("s_095eca0c");

void CPMMEPlayerPresCtrl::onMaxDriveTemperatureChanged()
{
    CHBTrace trace(&traceMaxTempChanged);
    int current = m_480.get().m_value;
    trace.info(msgMaxTempChanged, current, m_57c.m_value);
    if (m_57c.m_value != 0xfffffff && m_57c.m_value > current) {
        m_480.get().set(m_57c.m_value);
    } else {
        m_57c.m_value = current;
        listener()->notifyTemperature(current);
    }
    m_5bc = 1;
}

extern const CHBTraceInfo traceSetMaxTemp __asm__("d_09cf8450");
extern const char msgSetMaxTemp[] __asm__("s_095ed40c");
extern const char msgSetMaxTemp2[] __asm__("s_095ed424");

void CPMMEPlayerPresCtrl::setMaxDriveTemperature(int a, const int *c)
{
    CHBTrace trace(&traceSetMaxTemp);
    int value = c[2];
    trace.info(msgSetMaxTemp, value);
    if (value >= -199 && value <= 199) {
        if (m_57c.m_value == 0xfffffff || value > m_57c.m_value) {
            m_57c.m_value = value;
            if (m_5bc) {
                trace.info(msgSetMaxTemp2, value);
                m_480.get().set(m_57c.m_value);
                listener()->notifyTemperature(m_57c.m_value);
            }
        }
    }
}

void CPMMEPlayerPresCtrl::s110()
{
    listener()->l6();
}

void CPMMEPlayerPresCtrl::requestSetRegionCode(const unsigned char &region, const int &permanent)
{
    setRegionCode(region, permanent, 0);
}

extern const CHBTraceInfo traceS95 __asm__("d_09cf8474");

void CPMMEPlayerPresCtrl::resetRegionCounter(const int &store)
{
    CHBTrace trace(&traceS95);
    listener()->l4(6);
    if (store)
        m_30c.post(0, 0x2034e, 0, listener()->limit());
}

void CPMMEPlayerPresCtrl::initSubControllers()
{
    if (!m_2e28) {
        m_2e28 = 1;
        sub914().C_095fb50c_0::vf2_095fb50c_0();
        sub19f8().C_095fb50c_0::vf2_095fb50c_0();
        sub200c().C_095fb50c_0::vf2_095fb50c_0();
    }
}

extern const CHBTraceInfo traceResetPlayer __asm__("d_09cf8408");
extern const char msgResetA[] __asm__("s_095ed6ec");
extern const char msgResetB[] __asm__("s_095ed734");
extern const char msgResetC[] __asm__("s_095ed76c");
extern const char msgResetName[] __asm__("s_095ed7a0");
extern const char msgResetD[] __asm__("s_095ed7b8");
void *findFactory(const char *name) __asm__("FUN_09190fa0");
void factoryReset(void *p) __asm__("FUN_09191288");
void factoryRelease(void *p) __asm__("FUN_09190fcc");

void CPMMEPlayerPresCtrl::resetPlayer(const int &mode)
{
    CHBTrace trace(&traceResetPlayer);
    int value = mode;
    m_8e0 = value;
    if (value == 0) {
        trace.info(msgResetA);
        resetMode();
        trace.info(msgResetB);
        s66(int(value), 1);
    } else {
        trace.info(msgResetC, mode);
        void *factory = findFactory(msgResetName);
        if (factory) {
            trace.info(msgResetD);
            factoryReset(factory);
            factoryRelease(factory);
        }
    }
}

void CPMMEPlayerPresCtrl::setDeviceIsReadyForPlayback(const unsigned long long &entryID, const long long &folderID, int b,
                                                      int c, const long long &contentType)
{
    CHBTrace trace(&traceSetDeviceIsReadyForPlayback);
    active().setDeviceIsReadyForPlayback(entryID, folderID, b, c, contentType);
    if (m_2e38) {
        register int e __asm__("r2") = 0;
        CPMMEPosKey *k = &m_7c;
        __asm__("" : "+r"(k));
        postRequest(m_29c, *(unsigned long long *)k, 1, k->m_8, e, 0, 0);
    }
}
