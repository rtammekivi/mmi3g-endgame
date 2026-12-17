/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

enum { TRACE_INFO = 64 };

extern const CHBTraceInfo traceUpdateMixer __asm__("d_09cfaea4");
extern const char msgLowVariant[] __asm__("s_0963188c");
extern const char msgHighStart[] __asm__("s_096318d4");
extern const char msgMwb[] __asm__("s_09631920");
extern const char msgHighStop[] __asm__("s_09631940");
extern const CHBTraceInfo traceConnect __asm__("d_09cfb2c4");
extern const char msgErrDetach[] __asm__("s_096348f0");
extern const char msgConnected[] __asm__("s_09634908");
extern const char msgSetDelay[] __asm__("s_09634938");
extern const char msgErrStart[] __asm__("s_0963494c");
extern const char msgErrAttach[] __asm__("s_09634964");
extern const CHBTraceInfo traceDisconnect __asm__("d_09cfb2ac");
extern const CHBTraceInfo traceStatusConnection __asm__("d_09cfb2f4");
extern const char msgDetaching[] __asm__("s_0963497c");
extern const char msgChannelsOff[] __asm__("s_09635b08");
extern const char msgLowerEnt[] __asm__("s_09635b20");
extern const char msgStopRef[] __asm__("s_09635b30");
extern const char msgChannelsOn[] __asm__("s_09635b44");
extern const char msgStartRef[] __asm__("s_09635b60");

struct CConn {
    int m_id;
};

struct CMixerMapEntry {
    int m_id;
    int m_a;
    int m_b;
    int m_c;
    int m_d;
};

extern const CMixerMapEntry g_map1[] __asm__("d_09a3b8a4");
extern const CMixerMapEntry g_map0[] __asm__("d_09a3b73c");

bool findMixerMapping(const CConn *conn, const signed char *mode, int *outA, int *outB, int c, int d) __asm__("FUN_087f2628");
bool findMixerMapping(const CConn *conn, const signed char *mode, int *outA, int *outB, int c, int d)
{
    (void)c;
    (void)d;
    if (*mode == 1) {
        for (unsigned i = 0; i < 18; i++) {
            if (g_map1[i].m_id == conn->m_id) {
                *outA = g_map1[i].m_a;
                *outB = g_map1[i].m_b;
                return true;
            }
        }
    } else {
        for (unsigned i = 0; i < 18; i++) {
            if (g_map0[i].m_id == conn->m_id) {
                *outA = g_map0[i].m_a;
                *outB = g_map0[i].m_b;
                return true;
            }
        }
    }
    return false;
}

class CSoundMgrLock {
public:
    virtual ~CSoundMgrLock();
    virtual void vf2_SoundMgrLock();
    virtual void vf3_SoundMgrLock();
    virtual void vf4_SoundMgrLock();
    virtual void vf5_SoundMgrLock();
    virtual void vf6_SoundMgrLock();
    virtual void vf7_SoundMgrLock();
    virtual void vf8_SoundMgrLock();
    virtual void unlock();
    virtual int release();
    virtual int releaseLocked();
    int releaseSoundMgr() __asm__("FUN_08c6d43a");

    int m_4[3];
    int m_locked;
};

int CSoundMgrLock::releaseSoundMgr()
{
    int ret;
    if (m_locked)
        ret = releaseLocked();
    else
        ret = release();
    if (m_locked)
        unlock();
    return ret;
}

int soundMgrSetMute(void *p, unsigned char v) __asm__("FUN_0809d088");
int soundMgrFind(void *p, int v) __asm__("FUN_0809b520");
void soundMgrSet(void *p, int v) __asm__("FUN_0809b566");

void *getSoundMgr(void *p) __asm__("FUN_0874fdea");
int setMute(void *p, int v) __asm__("FUN_085d1e9c");
int releaseSoundMgr(void *p) __asm__("FUN_08c6d43a");

int setMute(void *p, int v)
{
    int state = soundMgrSetMute((char *)p + 0x1a8, v);
    if (soundMgrFind((char *)p + 0x178, 0) == 0 && state != 0)
        soundMgrSet((char *)p + 0x178, 0);
    return state;
}

extern "C" int mixerGraphStart(int graph) __asm__("FUN_089f5b60");
extern "C" int mixerGraphStop(int graph) __asm__("FUN_089f5b80");
extern "C" int mixerGraphAttach(int graph, const char *pin) __asm__("FUN_089f5860");
extern "C" int mixerGraphDetach(int graph, int handle) __asm__("FUN_089f5900");
extern "C" int mixerGraphSet(int graph, const char *name, const void *value, int size) __asm__("FUN_089f6180");

extern const CHBTraceInfo traceGraphStart __asm__("d_09cfb39c");
extern const CHBTraceInfo traceGraphStop __asm__("d_09cfb390");
extern const CHBTraceInfo traceGraphAttach __asm__("d_09cfb378");
extern const CHBTraceInfo traceGraphDetach __asm__("d_09cfb36c");
extern const CHBTraceInfo traceGraphSetDelay __asm__("d_09cfb354");
extern const char msgNoGraph[] __asm__("s_096384fc");
extern const char msgAttaching[] __asm__("s_09638548");
extern const char msgErrAttaching[] __asm__("s_09638560");
extern const char msgAlreadyAttached[] __asm__("s_0963857c");
extern const char msgDetach[] __asm__("s_09638598");
extern const char msgErrDetaching[] __asm__("s_096385ac");
extern const char nameMixerDelay[] __asm__("s_096385f4");
extern const char msgErrDelay[] __asm__("s_09638600");
extern const char msgNoInputId[] __asm__("s_09638618");
extern const char *const g_pinNames[] __asm__("d_09a3ba0c");
extern const int g_inputIds[] __asm__("d_096388f0");

extern const int g_outputSlot[] __asm__("d_09634d74");
extern const char *const g_outputNames[] __asm__("d_09a39d4c");
extern const char *const g_inputNames[] __asm__("d_09a39d68");

struct CMixerOutput {
    int m_input;
    int m_output;
    int m_handle;
};

class CMixerGraph {
public:
    int start() __asm__("FUN_087f39fc");
    int stop() __asm__("FUN_087f3a60");
    int attach(CMixerOutput *out) __asm__("FUN_087f3b70");
    int detach(CMixerOutput *out) __asm__("FUN_087f3c28");
    int setDelay(int ms) __asm__("FUN_087f3cc4");

    int m_0;
    int m_handle;
    int m_8;
    int m_c;
    int m_10;
};

int CMixerGraph::start()
{
    CHBTrace trace(&traceGraphStart);
    if (m_handle >= 0) {
        if (mixerGraphStart(m_handle) >= 0)
            return 1;
    } else {
        trace.warning(msgNoGraph);
    }
    return 0;
}

int CMixerGraph::stop()
{
    CHBTrace trace(&traceGraphStop);
    if (m_handle >= 0) {
        if (mixerGraphStop(m_handle) >= 0)
            return 1;
    } else {
        trace.warning(msgNoGraph);
    }
    return 0;
}

int CMixerGraph::attach(CMixerOutput *out)
{
    CHBTrace trace(&traceGraphAttach);
    if (m_handle >= 0) {
        if (out->m_input < 0) {
            trace.info(msgAttaching, g_pinNames[out->m_output]);
            int handle = mixerGraphAttach(m_handle, g_pinNames[out->m_output]);
            if (handle >= 0) {
                out->m_handle = handle;
                return 1;
            }
            trace.warning(msgErrAttaching, handle);
        } else {
            trace.warning(msgAlreadyAttached);
        }
    } else {
        trace.warning(msgNoGraph);
    }
    return 0;
}

int CMixerGraph::detach(CMixerOutput *out)
{
    CHBTrace trace(&traceGraphDetach);
    trace.info(msgDetach, g_pinNames[out->m_output]);
    if (m_handle >= 0) {
        int ret = mixerGraphDetach(m_handle, out->m_handle);
        if (ret >= 0) {
            out->m_handle = -1;
            return 1;
        }
        trace.warning(msgErrDetaching, ret);
    } else {
        trace.warning(msgNoGraph);
    }
    return 0;
}

int CMixerGraph::setDelay(int ms)
{
    CHBTrace trace(&traceGraphSetDelay);
    if (m_handle >= 0) {
        if (m_handle == m_c) {
            struct {
                int input;
                int delay;
            } value;
            value.input = g_inputIds[m_10];
            value.delay = ms;
            int ret = mixerGraphSet(m_handle, nameMixerDelay, &value, sizeof(value));
            if (ret >= 0)
                return 1;
            trace.warning(msgErrDelay, ret);
        } else {
            trace.warning(msgNoInputId);
        }
    } else {
        trace.warning(msgNoGraph);
    }
    return 0;
}

class CMixerControl {
public:
    int connect(unsigned int input, int output, int delay, int d) __asm__("FUN_087ed8c4");
    int disconnect(int output) __asm__("FUN_087eda18");

    int m_0;
    CMixerGraph m_graphs[5];
    CMixerOutput m_outputs[3];
};

int CMixerControl::connect(const unsigned int input, const int output, int delay, int d)
{
    CHBTrace trace(&traceConnect);
    if (input <= 4) {
        CMixerOutput *out = &m_outputs[g_outputSlot[output]];
        if (out->m_input >= 0) {
            if (m_graphs[out->m_input].detach(out) == 1) {
                out->m_input = -1;
            } else {
                trace.warning(msgErrDetach);
                return 1;
            }
        }
        out->m_output = output;
        CMixerGraph *graph = &m_graphs[input];
        if (graph->attach(out) == 1) {
            out->m_input = input;
            trace.info(msgConnected, g_inputNames[input], g_outputNames[output]);
            if (delay == 1) {
                trace.info(msgSetDelay, 150);
                graph->setDelay(150);
            }
            if (graph->start() == 1)
                return 0;
            trace.warning(msgErrStart);
        } else {
            trace.warning(msgErrAttach);
            out->m_input = -1;
        }
        return 1;
    }
    return 0;
}

int CMixerControl::disconnect(int output)
{
    CHBTrace trace(&traceDisconnect);
    CMixerOutput *out = &m_outputs[g_outputSlot[output]];
    trace.info(msgDetaching, g_outputNames[output]);
    if (out->m_input >= 0) {
        CMixerGraph *graph = &m_graphs[out->m_input];
        graph->stop();
        if (graph->detach(out) == 1) {
            out->m_input = -1;
            return 0;
        }
        return 1;
    }
    return 0;
}

class CAudioRouter {
public:
    virtual ~CAudioRouter();
    virtual void v1();
    virtual void v2();
    virtual void setLowerEntBit(unsigned char bits);
    virtual void v4();
    virtual void setRefChannel(int on);
    virtual void setConnectedChannels(unsigned short channels);
    virtual void setActiveAMFMCluster(int cluster);
    virtual void setActiveCDCCluster(int cluster);
    virtual void setActiveDVDCCluster(int cluster);
    const int &activeCDCCluster() const { return m_activeCDCCluster; }

    char m_4[0x7c - 4];
    int m_activeTunerCluster;
    int m_activeCDCCluster;
};

class CAudioManagementPresCtrl;

class CPAMEngineering {
public:
    void connectionStarted(const CConn *conn) __asm__("FUN_087ef1a0");
    void connectionStopped(const CConn *conn) __asm__("FUN_087ef0a0");
    unsigned short channelMask(const CConn *conn) __asm__("FUN_087eefe8");
    unsigned char entBitMask(const CConn *conn) __asm__("FUN_087eeef4");
    unsigned short channelMaskDefault(const CConn *conn) __asm__("FUN_087eef2c");

    int m_0;
    CAudioManagementPresCtrl *m_mgr;
    unsigned short m_channels;
    unsigned char m_entBits;
};

class CAMPresCtrlBase {
public:
    virtual ~CAMPresCtrlBase();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();

    char m_4[104];
};

class CSPAudioManagement {
public:
    virtual ~CSPAudioManagement();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void requestRequestConnection(const CConn &conn);
    virtual void requestReleaseConnection(const CConn &conn);
    virtual void requestFadeToConnection(const CConn &conn);
    virtual void requestRequestActiveConnection(const int &terminal);
    virtual void requestRequestActiveEntertainmentConnection(const int &terminal);
    virtual void requestStopAudioDone(const CConn &conn);
    virtual void stopConnection(const CConn &conn);
    virtual void pauseConnection(const CConn &conn);
    virtual void startConnection(const CConn &conn);
    virtual void errorConnection(const CConn &conn, const int &error);
    virtual void fadedIn(const CConn &conn);
    virtual void responseActiveConnection(const CConn &conn, const int &terminal);
    virtual void responseActiveEntertainmentConnection(const CConn &conn, const int &terminal);

    const int &available() const { return m_available; }

    char m_4[104];
    int m_available;
};

class CAudioManagementBase : public CAMPresCtrlBase, public CSPAudioManagement {
    char m_pad[0x284 - 108 - sizeof(CSPAudioManagement)];
};

class CSGAudioManagementProxy {
public:
    void requestConnection(const int &sink, const int &source) __asm__("FUN_08390ab4");
    void releaseConnection(const int &sink, const int &source) __asm__("FUN_08390af4");
    void fadeToConnection(const int &sink, const int &source) __asm__("FUN_08390b34");
    void requestActiveConnection(const int &terminal) __asm__("FUN_08390b74");
    void setVolume(const int &sink, const int &source, unsigned char value) __asm__("FUN_08390bac");
    void getVolume(const int &sink, const int &source) __asm__("FUN_08390bfc");
    void increaseVolume(const int &sink, const int &source, unsigned char steps, const int &control) __asm__("FUN_08390c3c");
    void decreaseVolume(const int &sink, const int &source, unsigned char steps, const int &control) __asm__("FUN_08390c94");
    void setBass(const int &sink, const int &source, signed char value) __asm__("FUN_08390e1c");
    void getBass(const int &sink, const int &source) __asm__("FUN_08390e6c");
    void increaseBass(const int &sink, const int &source, unsigned char steps) __asm__("FUN_08390eac");
    void decreaseBass(const int &sink, const int &source, unsigned char steps) __asm__("FUN_08390efc");
    void setTreble(const int &sink, const int &source, signed char value) __asm__("FUN_08390cec");
    void getTreble(const int &sink, const int &source) __asm__("FUN_08390d3c");
    void increaseTreble(const int &sink, const int &source, unsigned char steps) __asm__("FUN_08390d7c");
    void decreaseTreble(const int &sink, const int &source, unsigned char steps) __asm__("FUN_08390dcc");
    void setFader(const int &sink, const int &source, signed char value) __asm__("FUN_0839107c");
    void getFader(const int &sink, const int &source) __asm__("FUN_083910cc");
    void increaseFader(const int &sink, const int &source, unsigned char steps) __asm__("FUN_0839110c");
    void decreaseFader(const int &sink, const int &source, unsigned char steps) __asm__("FUN_0839115c");
    void setBalance(const int &sink, const int &source, signed char value) __asm__("FUN_08390f4c");
    void getBalance(const int &sink, const int &source) __asm__("FUN_08390f9c");
    void increaseBalance(const int &sink, const int &source, unsigned char steps) __asm__("FUN_08390fdc");
    void decreaseBalance(const int &sink, const int &source, unsigned char steps) __asm__("FUN_0839102c");
};

struct CAMRangeInfo {
    int m_0;
};

class CSPAudioManagementStub {
public:
    void setSubwoofer(const int &sink, const int &source, unsigned char value) __asm__("FUN_083954e4");
    void getSubwoofer(const int &sink, const int &source) __asm__("FUN_08395530");
    void setSurroundLevel(const int &sink, const int &source, unsigned char value) __asm__("FUN_0839567c");
    void getSurroundLevel(const int &sink, const int &source) __asm__("FUN_083956c8");
    void setVolumeLeveling(const int &sink, const int &source, unsigned char value) __asm__("FUN_08395704");
    void getVolumeLeveling(const int &sink, const int &source) __asm__("FUN_08395750");
    void setInputGainOffset(const int &sink, const int &source, short value) __asm__("FUN_083957c8");
    void getInputGainOffset(const int &sink, const int &source) __asm__("FUN_0839578c");
    int getMenuVolumeRange(CAMRangeInfo &info, const int &sink, const int &source) __asm__("FUN_083958cc");
    int getInputGainOffsetRange(CAMRangeInfo &info, const int &sink, const int &source) __asm__("FUN_0839592c");
    int getMenuVolEntRangeLow(CAMRangeInfo &info, const int &sink, const int &source) __asm__("FUN_083959ec");
    int getMenuVolEntRangeHigh(CAMRangeInfo &info, const int &sink, const int &source) __asm__("FUN_0839598c");
    void setSurroundOnOff(const int &sink, const int &source, int on) __asm__("FUN_08395a4c");
    void setSoundSet(const int &sink, const int &source, const unsigned &soundSet) __asm__("FUN_083955f4");
    void getSoundSet(const int &sink, const int &source) __asm__("FUN_08395640");
    void setDynSoundControl(const int &sink, const int &source, bool off) __asm__("FUN_0839556c");
    void getDynSoundControl(const int &sink, const int &source) __asm__("FUN_083955b8");
    void setLoweringEntertainment(const int &sink, const int &source, const int &type, short value) __asm__("FUN_08395440");
    void getLoweringEntertainment(const int &sink, const int &source, const int &type) __asm__("FUN_08395498");
};

class CPAudioHelper {
public:
    void setPhoneMute(const int &on) __asm__("FUN_087f15cc");
    void setMicMode(const CConn &conn) __asm__("FUN_087f1c30");
    void switchAudioBTHS(const CConn &conn, const int &on) __asm__("FUN_087f2004");
    void stopAudioDone(const CConn &conn) __asm__("FUN_087f21f4");
};

class CPClusterConnection {
public:
    void requestConnection(const CConn &conn) __asm__("FUN_087ee188");
    void releaseConnection(const CConn &conn) __asm__("FUN_087ee400");
};

class CHBTimer {
public:
    void stop() __asm__("FUN_08094a38");
    int isActive() const { return m_12 != 0; }

private:
    int m_0[3];
    int m_12;
};

const char *connectionName(const CConn &conn) __asm__("FUN_087e41e4");

extern const char nameNotDefined[] __asm__("s_0962fa80");
extern const char name_LC_UNDEFINED[] __asm__("s_0962faa4");
extern const char name_LC_RELEASEALL[] __asm__("s_0962fab4");
extern const char name_LC_WILDCARD[] __asm__("s_0962fac4");
extern const char name_LC_MUTE_MMISTANDBY[] __asm__("s_0962fad0");
extern const char name_LC_SRCAPSANN[] __asm__("s_0962fae4");
extern const char name_LC_VOLUMELOCK[] __asm__("s_0962faf4");
extern const char name_LC_MUTE_THEFTPROTECTION[] __asm__("s_0962fb04");
extern const char name_LC_MUTE_DOWNLOADMENU[] __asm__("s_0962fb1c");
extern const char name_LC_MUTE_ENT[] __asm__("s_0962fb34");
extern const char name_LC_MUTE_ENT_MUHP[] __asm__("s_0962fb40");
extern const char name_LC_MUTE_ENT_HP1[] __asm__("s_0962fb54");
extern const char name_LC_MUTE_ENT_HP2[] __asm__("s_0962fb64");
extern const char name_LC_AMFM_UKW_AMP[] __asm__("s_0962fb74");
extern const char name_LC_AMFM_LW_AMP[] __asm__("s_0962fb84");
extern const char name_LC_AMFM_MW_AMP[] __asm__("s_0962fb94");
extern const char name_LC_RUAUX_AMP[] __asm__("s_0962fba4");
extern const char name_LC_MUAUX_AMP[] __asm__("s_0962fbb4");
extern const char name_LC_MUAUXADAPT_AMP[] __asm__("s_0962fbc4");
extern const char name_LC_MUCD_AMP[] __asm__("s_0962fbd8");
extern const char name_LC_MUDVD_AMP[] __asm__("s_0962fbe4");
extern const char name_LC_MUMFP_AMP[] __asm__("s_0962fbf4");
extern const char name_LC_MUBTDEVICE_AMP[] __asm__("s_0962fc04");
extern const char name_LC_CDC_AMP[] __asm__("s_0962fc18");
extern const char name_LC_DVDC_AMP[] __asm__("s_0962fc24");
extern const char name_LC_DVDC_CDA_AMP[] __asm__("s_0962fc30");
extern const char name_LC_MDC_AMP[] __asm__("s_0962fc40");
extern const char name_LC_DAB_AMP[] __asm__("s_0962fc4c");
extern const char name_LC_DVBT_AMP[] __asm__("s_0962fc58");
extern const char name_LC_SDARS_AMP[] __asm__("s_0962fc68");
extern const char name_LC_TV_AMP[] __asm__("s_0962fc78");
extern const char name_LC_TIM_AMP[] __asm__("s_0962fc84");
extern const char name_LC_AMFM_TA[] __asm__("s_0962fc90");
extern const char name_LC_DAB_TA[] __asm__("s_0962fc9c");
extern const char name_LC_AMFM_PTY31[] __asm__("s_0962fca8");
extern const char name_LC_DAB_PTY31[] __asm__("s_0962fcb8");
extern const char name_LC_AMFM_UKW_MUHP[] __asm__("s_0962fcc8");
extern const char name_LC_AMFM_LW_MUHP[] __asm__("s_0962fcdc");
extern const char name_LC_AMFM_MW_MUHP[] __asm__("s_0962fcec");
extern const char name_LC_RUAUXIN_MUHP[] __asm__("s_0962fcfc");
extern const char name_LC_MUAUX_MUHP[] __asm__("s_0962fd0c");
extern const char name_LC_MUCD_MUHP[] __asm__("s_0962fd1c");
extern const char name_LC_MUDVD_MUHP[] __asm__("s_0962fd2c");
extern const char name_LC_MUMFP_MUHP[] __asm__("s_0962fd3c");
extern const char name_LC_MUBTDEVICE_MUHP[] __asm__("s_0962fd4c");
extern const char name_LC_SRCCDC20_MUHP[] __asm__("s_0962fd60");
extern const char name_LC_DVDC_MUHP[] __asm__("s_0962fd74");
extern const char name_LC_MDC_MUHP[] __asm__("s_0962fd84");
extern const char name_LC_DAB_MUHP[] __asm__("s_0962fd90");
extern const char name_LC_DVBT_MUHP[] __asm__("s_0962fd9c");
extern const char name_LC_SDARS_MUHP[] __asm__("s_0962fdac");
extern const char name_LC_TV_MUHP[] __asm__("s_0962fdbc");
extern const char name_LC_AMFM_UKW_HP1[] __asm__("s_0962fdc8");
extern const char name_LC_AMFM_LW_HP1[] __asm__("s_0962fdd8");
extern const char name_LC_AMFM_MW_HP1[] __asm__("s_0962fde8");
extern const char name_LC_RUAUXIN_HP1[] __asm__("s_0962fdf8");
extern const char name_LC_MUAUX_HP1[] __asm__("s_0962fe08");
extern const char name_LC_MUCD_HP1[] __asm__("s_0962fe18");
extern const char name_LC_MUDVD_HP1[] __asm__("s_0962fe24");
extern const char name_LC_MUMFP_HP1[] __asm__("s_0962fe34");
extern const char name_LC_MUBTDEVICE_HP1[] __asm__("s_0962fe44");
extern const char name_LC_SRCCDC20_HP1[] __asm__("s_0962fe58");
extern const char name_LC_DVDC_HP1[] __asm__("s_0962fe68");
extern const char name_LC_MDC_HP1[] __asm__("s_0962fe74");
extern const char name_LC_DAB_HP1[] __asm__("s_0962fe80");
extern const char name_LC_DVBT_HP1[] __asm__("s_0962fe8c");
extern const char name_LC_SDARS_HP1[] __asm__("s_0962fe98");
extern const char name_LC_TV_HP1[] __asm__("s_0962fea8");
extern const char name_LC_AMFM_UKW_HP2[] __asm__("s_0962feb4");
extern const char name_LC_AMFM_LW_HP2[] __asm__("s_0962fec4");
extern const char name_LC_AMFM_MW_HP2[] __asm__("s_0962fed4");
extern const char name_LC_RUAUXIN_HP2[] __asm__("s_0962fee4");
extern const char name_LC_MUAUX_HP2[] __asm__("s_0962fef4");
extern const char name_LC_MUCD_HP2[] __asm__("s_0962ff04");
extern const char name_LC_MUDVD_HP2[] __asm__("s_0962ff10");
extern const char name_LC_MUMFP_HP2[] __asm__("s_0962ff20");
extern const char name_LC_MUBTDEVICE_HP2[] __asm__("s_0962ff30");
extern const char name_LC_SRCCDC20_HP2[] __asm__("s_0962ff44");
extern const char name_LC_DVDC_HP2[] __asm__("s_0962ff54");
extern const char name_LC_MDC_HP2[] __asm__("s_0962ff60");
extern const char name_LC_DAB_HP2[] __asm__("s_0962ff6c");
extern const char name_LC_DVBT_HP2[] __asm__("s_0962ff78");
extern const char name_LC_SDARS_HP2[] __asm__("s_0962ff84");
extern const char name_LC_TV_HP2[] __asm__("s_0962ff94");
extern const char name_LC_MENUSRCNAVTTSANN[] __asm__("s_0962ffa0");
extern const char name_LC_MENUSRCTAANN[] __asm__("s_0962ffb4");
extern const char name_LC_MENUSRCTADABANN[] __asm__("s_0962ffc4");
extern const char name_LC_MENUSRCSDSTTSANN[] __asm__("s_0962ffd8");
extern const char name_LC_MENUSRCTELRINGERTONE[] __asm__("s_0962ffec");
extern const char name_LC_MENUSRCTELRINGERTONEBT[] __asm__("s_09630004");
extern const char name_LC_MENUSRCTELGSM[] __asm__("s_09630020");
extern const char name_LC_MENUSRCTELBT[] __asm__("s_09630034");
extern const char name_LC_MENUSRCMP3RINGER[] __asm__("s_09630044");
extern const char name_LC_MENUSRCSYSANN[] __asm__("s_09630058");
extern const char name_LC_MENUSRCWARNANN[] __asm__("s_0963006c");
extern const char name_LC_MENUSRCAPSANN[] __asm__("s_09630080");
extern const char name_LC_SRCMP3RINGER[] __asm__("s_09630094");
extern const char name_LC_MUTEPIN[] __asm__("s_096300a4");
extern const char name_LC_RULINEIN_SNKAMPANN1[] __asm__("s_096300b0");
extern const char name_LC_TELRINGERTONE[] __asm__("s_096300c8");
extern const char name_LC_SRCTELANN1_SNKAMPANN1[] __asm__("s_096300dc");
extern const char name_LC_TELEPHONY_GSM[] __asm__("s_096300f8");
extern const char name_LC_MUTE_SRCTELANN1[] __asm__("s_0963010c");
extern const char name_LC_MUTE_TELEPHONY_GSM[] __asm__("s_09630120");
extern const char name_LC_TELRINGERTONEBT[] __asm__("s_09630138");
extern const char name_LC_SRCTELBTANN1_SNKAMPANN1[] __asm__("s_0963014c");
extern const char name_LC_TELEPHONY_BT[] __asm__("s_09630168");
extern const char name_LC_MUTE_SRCTELBTANN1[] __asm__("s_09630178");
extern const char name_LC_MUTE_TELEPHONY_BT[] __asm__("s_09630190");
extern const char name_LC_BTHEADSET1[] __asm__("s_096301a8");
extern const char name_LC_BTHEADSET2[] __asm__("s_096301b8");
extern const char name_LC_BTHS1[] __asm__("s_096301c8");
extern const char name_LC_BTHS2[] __asm__("s_096301d4");
extern const char name_LC_SRCSDSTTSANN_SNKAMPANN1[] __asm__("s_096301e0");
extern const char name_LC_SDS[] __asm__("s_096301fc");
extern const char name_LC_SRCNAVTTSTMC[] __asm__("s_09630204");
extern const char name_LC_SRCNAVTTSTMC_NO_TEL[] __asm__("s_09630214");
extern const char name_LC_SRCNAVTTSANN_SNKAMPANN2[] __asm__("s_0963022c");
extern const char name_LC_SRCNAVTTSANN_NO_TEL[] __asm__("s_09630248");
extern const char name_LC_NAVTMC[] __asm__("s_09630260");
extern const char name_LC_NAVTMC_NO_TEL[] __asm__("s_0963026c");
extern const char name_LC_SRCSYSANN3_PRIO2[] __asm__("s_09630280");
extern const char name_LC_SRCSYSANN3_WARN[] __asm__("s_09630294");

const char *connectionName(const CConn &conn)
{
    const char *name = nameNotDefined;
    switch (conn.m_id) {
    case 0:
        name = name_LC_UNDEFINED;
        break;
    case 1:
        name = name_LC_RELEASEALL;
        break;
    case 2:
        name = name_LC_WILDCARD;
        break;
    case 3:
        name = name_LC_MUTE_MMISTANDBY;
        break;
    case 4:
        name = name_LC_SRCAPSANN;
        break;
    case 5:
        name = name_LC_VOLUMELOCK;
        break;
    case 6:
        name = name_LC_MUTE_THEFTPROTECTION;
        break;
    case 7:
        name = name_LC_MUTE_DOWNLOADMENU;
        break;
    case 8:
        name = name_LC_MUTE_ENT;
        break;
    case 9:
        name = name_LC_MUTE_ENT_MUHP;
        break;
    case 10:
        name = name_LC_MUTE_ENT_HP1;
        break;
    case 11:
        name = name_LC_MUTE_ENT_HP2;
        break;
    case 12:
        name = name_LC_AMFM_UKW_AMP;
        break;
    case 13:
        name = name_LC_AMFM_LW_AMP;
        break;
    case 14:
        name = name_LC_AMFM_MW_AMP;
        break;
    case 15:
        name = name_LC_RUAUX_AMP;
        break;
    case 16:
        name = name_LC_MUAUX_AMP;
        break;
    case 17:
        name = name_LC_MUAUXADAPT_AMP;
        break;
    case 18:
        name = name_LC_MUCD_AMP;
        break;
    case 19:
        name = name_LC_MUDVD_AMP;
        break;
    case 20:
        name = name_LC_MUMFP_AMP;
        break;
    case 21:
        name = name_LC_MUBTDEVICE_AMP;
        break;
    case 22:
        name = name_LC_CDC_AMP;
        break;
    case 23:
        name = name_LC_DVDC_AMP;
        break;
    case 24:
        name = name_LC_DVDC_CDA_AMP;
        break;
    case 25:
        name = name_LC_MDC_AMP;
        break;
    case 26:
        name = name_LC_DAB_AMP;
        break;
    case 27:
        name = name_LC_DVBT_AMP;
        break;
    case 28:
        name = name_LC_SDARS_AMP;
        break;
    case 29:
        name = name_LC_TV_AMP;
        break;
    case 30:
        name = name_LC_TIM_AMP;
        break;
    case 31:
        name = name_LC_AMFM_TA;
        break;
    case 32:
        name = name_LC_DAB_TA;
        break;
    case 33:
        name = name_LC_AMFM_PTY31;
        break;
    case 34:
        name = name_LC_DAB_PTY31;
        break;
    case 35:
        name = name_LC_AMFM_UKW_MUHP;
        break;
    case 36:
        name = name_LC_AMFM_LW_MUHP;
        break;
    case 37:
        name = name_LC_AMFM_MW_MUHP;
        break;
    case 38:
        name = name_LC_RUAUXIN_MUHP;
        break;
    case 39:
        name = name_LC_MUAUX_MUHP;
        break;
    case 40:
        name = name_LC_MUCD_MUHP;
        break;
    case 41:
        name = name_LC_MUDVD_MUHP;
        break;
    case 42:
        name = name_LC_MUMFP_MUHP;
        break;
    case 43:
        name = name_LC_MUBTDEVICE_MUHP;
        break;
    case 44:
        name = name_LC_SRCCDC20_MUHP;
        break;
    case 45:
        name = name_LC_DVDC_MUHP;
        break;
    case 46:
        name = name_LC_MDC_MUHP;
        break;
    case 47:
        name = name_LC_DAB_MUHP;
        break;
    case 48:
        name = name_LC_DVBT_MUHP;
        break;
    case 49:
        name = name_LC_SDARS_MUHP;
        break;
    case 50:
        name = name_LC_TV_MUHP;
        break;
    case 51:
        name = name_LC_AMFM_UKW_HP1;
        break;
    case 52:
        name = name_LC_AMFM_LW_HP1;
        break;
    case 53:
        name = name_LC_AMFM_MW_HP1;
        break;
    case 54:
        name = name_LC_RUAUXIN_HP1;
        break;
    case 55:
        name = name_LC_MUAUX_HP1;
        break;
    case 56:
        name = name_LC_MUCD_HP1;
        break;
    case 57:
        name = name_LC_MUDVD_HP1;
        break;
    case 58:
        name = name_LC_MUMFP_HP1;
        break;
    case 59:
        name = name_LC_MUBTDEVICE_HP1;
        break;
    case 60:
        name = name_LC_SRCCDC20_HP1;
        break;
    case 61:
        name = name_LC_DVDC_HP1;
        break;
    case 62:
        name = name_LC_MDC_HP1;
        break;
    case 63:
        name = name_LC_DAB_HP1;
        break;
    case 64:
        name = name_LC_DVBT_HP1;
        break;
    case 65:
        name = name_LC_SDARS_HP1;
        break;
    case 66:
        name = name_LC_TV_HP1;
        break;
    case 67:
        name = name_LC_AMFM_UKW_HP2;
        break;
    case 68:
        name = name_LC_AMFM_LW_HP2;
        break;
    case 69:
        name = name_LC_AMFM_MW_HP2;
        break;
    case 70:
        name = name_LC_RUAUXIN_HP2;
        break;
    case 71:
        name = name_LC_MUAUX_HP2;
        break;
    case 72:
        name = name_LC_MUCD_HP2;
        break;
    case 73:
        name = name_LC_MUDVD_HP2;
        break;
    case 74:
        name = name_LC_MUMFP_HP2;
        break;
    case 75:
        name = name_LC_MUBTDEVICE_HP2;
        break;
    case 76:
        name = name_LC_SRCCDC20_HP2;
        break;
    case 77:
        name = name_LC_DVDC_HP2;
        break;
    case 78:
        name = name_LC_MDC_HP2;
        break;
    case 79:
        name = name_LC_DAB_HP2;
        break;
    case 80:
        name = name_LC_DVBT_HP2;
        break;
    case 81:
        name = name_LC_SDARS_HP2;
        break;
    case 82:
        name = name_LC_TV_HP2;
        break;
    case 83:
        name = name_LC_MENUSRCNAVTTSANN;
        break;
    case 84:
        name = name_LC_MENUSRCTAANN;
        break;
    case 85:
        name = name_LC_MENUSRCTADABANN;
        break;
    case 86:
        name = name_LC_MENUSRCSDSTTSANN;
        break;
    case 87:
        name = name_LC_MENUSRCTELRINGERTONE;
        break;
    case 88:
        name = name_LC_MENUSRCTELRINGERTONEBT;
        break;
    case 89:
        name = name_LC_MENUSRCTELGSM;
        break;
    case 90:
        name = name_LC_MENUSRCTELBT;
        break;
    case 91:
        name = name_LC_MENUSRCMP3RINGER;
        break;
    case 92:
        name = name_LC_MENUSRCSYSANN;
        break;
    case 93:
        name = name_LC_MENUSRCWARNANN;
        break;
    case 94:
        name = name_LC_MENUSRCAPSANN;
        break;
    case 95:
        name = name_LC_SRCMP3RINGER;
        break;
    case 96:
        name = name_LC_MUTEPIN;
        break;
    case 97:
        name = name_LC_RULINEIN_SNKAMPANN1;
        break;
    case 98:
        name = name_LC_TELRINGERTONE;
        break;
    case 99:
        name = name_LC_SRCTELANN1_SNKAMPANN1;
        break;
    case 100:
        name = name_LC_TELEPHONY_GSM;
        break;
    case 101:
        name = name_LC_MUTE_SRCTELANN1;
        break;
    case 102:
        name = name_LC_MUTE_TELEPHONY_GSM;
        break;
    case 103:
        name = name_LC_TELRINGERTONEBT;
        break;
    case 104:
        name = name_LC_SRCTELBTANN1_SNKAMPANN1;
        break;
    case 105:
        name = name_LC_TELEPHONY_BT;
        break;
    case 106:
        name = name_LC_MUTE_SRCTELBTANN1;
        break;
    case 107:
        name = name_LC_MUTE_TELEPHONY_BT;
        break;
    case 108:
        name = name_LC_BTHEADSET1;
        break;
    case 109:
        name = name_LC_BTHEADSET2;
        break;
    case 110:
        name = name_LC_BTHS1;
        break;
    case 111:
        name = name_LC_BTHS2;
        break;
    case 112:
        name = name_LC_SRCSDSTTSANN_SNKAMPANN1;
        break;
    case 113:
        name = name_LC_SDS;
        break;
    case 114:
        name = name_LC_SRCNAVTTSTMC;
        break;
    case 115:
        name = name_LC_SRCNAVTTSTMC_NO_TEL;
        break;
    case 116:
        name = name_LC_SRCNAVTTSANN_SNKAMPANN2;
        break;
    case 117:
        name = name_LC_SRCNAVTTSANN_NO_TEL;
        break;
    case 118:
        name = name_LC_NAVTMC;
        break;
    case 119:
        name = name_LC_NAVTMC_NO_TEL;
        break;
    case 120:
        name = name_LC_SRCSYSANN3_PRIO2;
        break;
    case 121:
        name = name_LC_SRCSYSANN3_WARN;
        break;
    }
    return name;
}

const char *sinkName(int sink) __asm__("FUN_083816d8");

class CAudioManagementPresCtrl : public CAudioManagementBase, public CAudioRouter {
public:
    virtual ~CAudioManagementPresCtrl();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void requestRequestConnection(const CConn &conn) __asm__("FUN_087e5538");
    virtual void requestReleaseConnection(const CConn &conn) __asm__("FUN_087e8848");
    virtual void requestFadeToConnection(const CConn &conn) __asm__("FUN_087e581c");
    virtual void requestRequestActiveConnection(const int &terminal) __asm__("FUN_087e59b8");
    virtual void requestRequestActiveEntertainmentConnection(const int &terminal) __asm__("FUN_087e5938");
    virtual void requestStopAudioDone(const CConn &conn) __asm__("FUN_087e5a40");
    void requestSetActiveAMFMCluster(const int &cluster) __asm__("FUN_087e825c");
    void requestSetActiveCDCCluster(const int &cluster) __asm__("FUN_087e82c4");
    void requestSetActiveDVDCCluster(const int &cluster) __asm__("FUN_087e832c");
    void requestSetActiveTheftProtection(const int &active) __asm__("FUN_087e8394");
    void requestGetMenuVolumeRange(const CConn &conn) __asm__("FUN_087e7c6c");
    void requestGetMenuVolEntRange(const int &type) __asm__("FUN_087e7f28");
    void requestGetInputGainOffsetRange(const CConn &conn) __asm__("FUN_087e7d58");
    void requestSetSurroundOnOff(const CConn &conn, const int &on) __asm__("FUN_087e7e44");
    void requestSetSoundSet(const CConn &conn, const int &soundSet) __asm__("FUN_087e754c");
    void requestGetSoundSet(const CConn &conn) __asm__("FUN_087e7640");
    void requestSetDynSoundControl(const CConn &conn, const short &level) __asm__("FUN_087e7724");
    void requestGetDynSoundControl(const CConn &conn) __asm__("FUN_087e7818");
    void requestSetLoweringEntertainment(const CConn &conn, const int &entType, const short &value) __asm__("FUN_087e5e9c");
    void requestGetLoweringEntertainment(const CConn &conn, const int &entType) __asm__("FUN_087e5fcc");
    void requestSetVolume(const CConn &conn, const short &value) __asm__("FUN_087e5ac8");
    void requestGetVolume(const CConn &conn) __asm__("FUN_087e5bb8");
    void requestIncreaseVolume(const CConn &conn, const unsigned char &steps) __asm__("FUN_087e5c9c");
    void requestDecreaseVolume(const CConn &conn, const unsigned char &steps) __asm__("FUN_087e5d9c");
    void requestSetBass(const CConn &conn, const short &value) __asm__("FUN_087e60e0");
    void requestGetBass(const CConn &conn) __asm__("FUN_087e61d0");
    void requestIncreaseBass(const CConn &conn, const unsigned char &steps) __asm__("FUN_087e62b4");
    void requestDecreaseBass(const CConn &conn, const unsigned char &steps) __asm__("FUN_087e63a8");
    void requestSetTreble(const CConn &conn, const short &value) __asm__("FUN_087e649c");
    void requestGetTreble(const CConn &conn) __asm__("FUN_087e658c");
    void requestIncreaseTreble(const CConn &conn, const unsigned char &steps) __asm__("FUN_087e6670");
    void requestDecreaseTreble(const CConn &conn, const unsigned char &steps) __asm__("FUN_087e6764");
    void requestSetFader(const CConn &conn, const short &value) __asm__("FUN_087e6858");
    void requestGetFader(const CConn &conn) __asm__("FUN_087e6948");
    void requestIncreaseFader(const CConn &conn, const unsigned char &steps) __asm__("FUN_087e6a2c");
    void requestDecreaseFader(const CConn &conn, const unsigned char &steps) __asm__("FUN_087e6b20");
    void requestSetBalance(const CConn &conn, const short &value) __asm__("FUN_087e6c14");
    void requestGetBalance(const CConn &conn) __asm__("FUN_087e6d04");
    void requestIncreaseBalance(const CConn &conn, const unsigned char &steps) __asm__("FUN_087e6de8");
    void requestDecreaseBalance(const CConn &conn, const unsigned char &steps) __asm__("FUN_087e6edc");
    void requestSetSubwoofer(const CConn &conn, const short &value) __asm__("FUN_087e6fd0");
    void requestGetSubwoofer(const CConn &conn) __asm__("FUN_087e70c0");
    void requestSetSurroundLevel(const CConn &conn, const short &value) __asm__("FUN_087e71a4");
    void requestGetSurroundLevel(const CConn &conn) __asm__("FUN_087e7294");
    void requestSetVolumeLeveling(const CConn &conn, const short &value) __asm__("FUN_087e7378");
    void requestGetVolumeLeveling(const CConn &conn) __asm__("FUN_087e7468");
    void requestSetInputGainOffset(const CConn &conn, const short &value) __asm__("FUN_087e78fc");
    void requestGetInputGainOffset(const CConn &conn) __asm__("FUN_087e79ec");

    int getActiveCluster(const CConn *conn) __asm__("FUN_087e5250");
    bool updateMixerControl(const CConn &conn, const signed char &mode, bool start) __asm__("FUN_087e86c4");

    char m_pad308[0x348 - 0x308];
    CAMRangeInfo m_rangeInfo;
    char m_pad34c[0x3ac - 0x34c];
    CSGAudioManagementProxy *m_proxy;
    CSPAudioManagementStub *m_stub;
    int m_3b4;
    CConn m_entConnection;
    int m_phoneConnection;
    int m_callConnection;
    int m_muteConnection;
    int m_mutePinSink;
    int m_activeMutePinSink;
    CHBTimer m_stopTimer;
    char m_pad3e0[0x3f0 - 0x3e0];
    unsigned char m_stopPending;
    char m_pad3f1[0x408 - 0x3f1];
    CPClusterConnection m_clusterConnection;
    char m_pad409[0x460 - 0x409];
    CPAMEngineering m_engineering;
    CPAudioHelper m_helper;
    char m_pad46d[0x4cc - 0x46d];
    CMixerControl m_mixer;
    char m_pad558[0x574 - 0x4cc - sizeof(CMixerControl)];
    void *m_574;
    char m_pad578[0x580 - 0x578];
    signed char m_variant;
    unsigned char m_engFlags;
    char m_pad582[0x590 - 0x582];
    int m_theftProtection;
};

extern const CHBTraceInfo traceGetActiveCluster __asm__("d_09cfaf04");
extern const char msgActiveTunerCluster[] __asm__("s_09630744");
extern const char msgActiveCDCCluster[] __asm__("s_09630778");

int CAudioManagementPresCtrl::getActiveCluster(const CConn *conn)
{
    CHBTrace trace(&traceGetActiveCluster);
    switch (conn->m_id) {
    case 12:
    case 13:
    case 14:
        if (trace.isEnabled(TRACE_INFO))
            trace.debug(msgActiveTunerCluster, m_activeTunerCluster);
        return m_activeTunerCluster;
    case 22:
        if (trace.isEnabled(TRACE_INFO))
            trace.debug(msgActiveCDCCluster, activeCDCCluster());
        return activeCDCCluster();
    }
    return 0;
}

struct CAudioMode {
    signed char m_value;
};

struct CChannelMapEntry {
    int m_id;
    int m_route;
    unsigned char m_variant;
    int m_12;
    int m_cluster;
};

struct CRouteEntry {
    int m_route;
    int m_output;
    int m_input;
};

extern CChannelMapEntry g_channelMap[] __asm__("d_09a3aa30");
extern CRouteEntry g_routes[] __asm__("d_09a39e9c");

struct CConnRouteEntry {
    int m_id;
    int m_routeOn;
    int m_routeOff;
    int m_route;
};

extern CConnRouteEntry g_connRoutes[] __asm__("d_09a39d7c");

int connectionZone(const CConn *conn) __asm__("FUN_087f25f0");
bool findChannelMapping(const CConn &conn, const signed char &mode, const int &state, int &output, int &input)
    __asm__("FUN_087f24c8");

int connectionZone(const CConn *conn)
{
    for (unsigned i = 0; i < 167; i++) {
        if (g_channelMap[i].m_id == conn->m_id)
            return g_channelMap[i].m_12;
    }
    return 2;
}

bool findChannelMapping(const CConn &conn, const signed char &mode, const int &state, int &output, int &input)
{
    int route = 0;
    for (unsigned i = 0; i < 167; i++) {
        if (g_channelMap[i].m_id == conn.m_id && g_channelMap[i].m_cluster == state) {
            if (g_channelMap[i].m_variant == 1) {
                route = g_channelMap[i].m_route;
                break;
            }
            if ((unsigned char)mode == g_channelMap[i].m_variant) {
                route = g_channelMap[i].m_route;
                break;
            }
        }
    }
    if (route == 0)
        return false;
    for (unsigned i = 0; i < 247; i++) {
        if (g_routes[i].m_route == route) {
            output = g_routes[i].m_output;
            input = g_routes[i].m_input;
            return true;
        }
    }
    return false;
}

bool findConnection(const int &sink, const int &source, CConn &conn) __asm__("FUN_087f2570");
bool findConnection(const int &sink, const int &source, CConn &conn)
{
    int route = 0;
    for (unsigned i = 0; i < 247; i++) {
        if (g_routes[i].m_output == sink && g_routes[i].m_input == source) {
            route = g_routes[i].m_route;
            break;
        }
    }
    if (route == 0)
        return false;
    for (unsigned i = 0; i < 167; i++) {
        if (g_channelMap[i].m_route == route) {
            conn.m_id = g_channelMap[i].m_id;
            return true;
        }
    }
    return false;
}

bool isConnectionRoute(const int &sink, const int &source) __asm__("FUN_087f2698");
bool isConnectionRoute(const int &sink, const int &source)
{
    int route = 0;
    for (unsigned i = 0; i < 247; i++) {
        if (g_routes[i].m_output == sink && g_routes[i].m_input == source) {
            route = g_routes[i].m_route;
            break;
        }
    }
    if (route == 0)
        return false;
    for (unsigned i = 0; i < 18; i++) {
        if (g_connRoutes[i].m_routeOn == route || g_connRoutes[i].m_routeOff == route
            || g_connRoutes[i].m_route == route)
            return true;
    }
    return false;
}

bool findConnectionRoute(const CConn &conn, int &output, int &input) __asm__("FUN_087f270c");
bool findConnectionRoute(const CConn &conn, int &output, int &input)
{
    int route = 0;
    for (unsigned i = 0; i < 18; i++) {
        if (g_connRoutes[i].m_id == conn.m_id) {
            route = g_connRoutes[i].m_route;
            break;
        }
    }
    if (route == 0)
        return false;
    for (unsigned i = 0; i < 247; i++) {
        if (g_routes[i].m_route == route) {
            output = g_routes[i].m_output;
            input = g_routes[i].m_input;
            return true;
        }
    }
    return false;
}

bool findConnectionModeRoute(const CConn &conn, const signed char &mode, int &output, int &input)
    __asm__("FUN_087f2774");
bool findConnectionModeRoute(const CConn &conn, const signed char &mode, int &output, int &input)
{
    int route = 0;
    for (unsigned i = 0; i < 18; i++) {
        if (g_connRoutes[i].m_id == conn.m_id) {
            if (mode == 1)
                route = g_connRoutes[i].m_routeOn;
            else
                route = g_connRoutes[i].m_routeOff;
            break;
        }
    }
    if (route == 0)
        return false;
    for (unsigned i = 0; i < 247; i++) {
        if (g_routes[i].m_route == route) {
            output = g_routes[i].m_output;
            input = g_routes[i].m_input;
            return true;
        }
    }
    return false;
}

unsigned short CPAMEngineering::channelMaskDefault(const CConn *conn)
{
    unsigned short mask = 0;
    switch (conn->m_id) {
    case 86:
    case 87:
    case 88:
    case 89:
    case 90:
    case 91:
    case 95:
    case 97:
    case 98:
    case 99:
    case 103:
    case 104:
    case 112:
    case 114:
    case 115:
        mask = 0x80;
        break;
    case 83:
    case 116:
    case 117:
    case 118:
    case 119:
        mask = 0x100;
        break;
    case 92:
    case 93:
    case 120:
    case 121:
        mask = 0x200;
        break;
    case 31:
    case 32:
    case 33:
    case 34:
    case 84:
    case 85:
        mask = 1;
        break;
    default:
        if (!connectionZone(conn))
            mask = 1;
        break;
    }
    return mask;
}

unsigned char CPAMEngineering::entBitMask(const CConn *conn)
{
    unsigned char bits = 0;
    switch (conn->m_id) {
    case 96:
        bits = 1;
        break;
    case 8:
        bits = 2;
        break;
    case 4:
        bits = 4;
        break;
    }
    return bits;
}

unsigned short CPAMEngineering::channelMask(const CConn *conn)
{
    unsigned short mask = 0;
    int input;
    CAudioMode mode;
    int state;
    int output = -2;
    input = -2;
    state = m_mgr->getActiveCluster(conn);
    mode.m_value = *((signed char *)m_mgr + 0x580);
    if (findChannelMapping(*conn, mode.m_value, state, output, input) && output != -2) {
        switch (input) {
        case 14:
        case 15:
        case 17:
        case 18:
            mask = 1;
            break;
        case 2:
            mask = 2;
            break;
        case 1:
            if (state == 0)
                mask = 16;
            else
                mask = 48;
            break;
        case 5:
            mask = 0x1000;
            break;
        case 0:
            mask = channelMaskDefault(conn);
            break;
        }
    }
    return mask;
}

void CPAMEngineering::connectionStopped(const CConn *conn)
{
    CHBTrace trace(&traceStatusConnection);
    m_channels &= ~channelMask(conn);
    m_mgr->setConnectedChannels(m_channels);
    trace.info(msgChannelsOff, m_channels);
    switch (conn->m_id) {
    case 4:
    case 8:
    case 96:
        m_entBits &= ~entBitMask(conn);
        m_mgr->setLowerEntBit(m_entBits);
        trace.info(msgLowerEnt, m_entBits);
        break;
    case 100:
    case 105:
    case 113:
        m_mgr->setRefChannel(0);
        trace.info(msgStopRef);
        break;
    }
}

void CPAMEngineering::connectionStarted(const CConn *conn)
{
    CHBTrace trace(&traceStatusConnection);
    m_channels |= channelMask(conn);
    m_mgr->setConnectedChannels(m_channels);
    trace.info(msgChannelsOn, m_channels);
    switch (conn->m_id) {
    case 4:
    case 8:
    case 96:
        m_entBits |= entBitMask(conn);
        m_mgr->setLowerEntBit(m_entBits);
        trace.info(msgLowerEnt, m_entBits);
        break;
    case 100:
    case 105:
    case 113:
        m_mgr->setRefChannel(1);
        trace.info(msgStartRef);
        break;
    }
}

bool CAudioManagementPresCtrl::updateMixerControl(const CConn &conn, const signed char &mode, bool start)
{
    CHBTrace trace(&traceUpdateMixer);
    if (m_variant == 3) {
        trace.info(msgLowVariant);
        return true;
    }
    int a, c;
    int z = 0;
    asm volatile("" : "+r"(z));
    if (findMixerMapping(&conn, &mode, &a, &c, z, z)) {
        if (start) {
            trace.info(msgHighStart);
            if (conn.m_id == 22) {
                void *p = getSoundMgr(m_574);
                setMute(p, 0);
                releaseSoundMgr(p);
            }
            bool ok = m_mixer.connect(a, c, 0, 0) == 0;
            if (ok) {
                trace.info(msgMwb);
                m_engineering.connectionStarted(&conn);
            }
            return ok;
        } else {
            trace.info(msgHighStop);
            if (conn.m_id == 22) {
                void *p = getSoundMgr(m_574);
                setMute(p, 1);
                releaseSoundMgr(p);
            }
            bool ok = m_mixer.disconnect(c) == 0;
            if (ok) {
                trace.info(msgMwb);
                m_engineering.connectionStopped(&conn);
            }
            return ok;
        }
    }
    return false;
}

extern const CHBTraceInfo traceRequestConnection __asm__("d_09cfb174");
extern const CHBTraceInfo traceReleaseConnection __asm__("d_09cfb168");
extern const CHBTraceInfo traceFadeToConnection __asm__("d_09cfb15c");
extern const CHBTraceInfo traceActiveEntConnection __asm__("d_09cfb150");
extern const CHBTraceInfo traceActiveConnection __asm__("d_09cfb144");
extern const CHBTraceInfo traceStopAudioDone __asm__("d_09cfb138");
extern const CHBTraceInfo traceSetActiveAMFMCluster __asm__("d_09cfaf28");
extern const CHBTraceInfo traceSetActiveCDCCluster __asm__("d_09cfaf1c");
extern const CHBTraceInfo traceSetActiveDVDCCluster __asm__("d_09cfaf10");
extern const CHBTraceInfo traceSetActiveTheftProtection __asm__("d_09cfaf34");
extern const char msgRequestConnection[] __asm__("s_09630820");
extern const char msgNotReady[] __asm__("s_0963085c");
extern const char msgStopTimer[] __asm__("s_09630898");
extern const char msgNewMutePin[] __asm__("s_096308d4");
extern const char msgNotAvailable[] __asm__("s_096308f0");
extern const char msgFadeToConnection[] __asm__("s_09630914");
extern const char msgActiveEntConnection[] __asm__("s_09630954");
extern const char msgResponseActiveEnt[] __asm__("s_0963099c");
extern const char msgActiveConnection[] __asm__("s_096309ec");
extern const char msgActiveConnectionNotImpl[] __asm__("s_09630a34");
extern const char msgStopAudioDone[] __asm__("s_09630a8c");
extern const char msgReleaseConnection[] __asm__("s_0963198c");
extern const char msgReleaseNotReady[] __asm__("s_096319c4");
extern const char msgNotActive[] __asm__("s_096319e4");
extern const char msgStopMixerError[] __asm__("s_09631a20");
extern const char msgReleaseMutePin[] __asm__("s_09631a34");
extern const char msgMutePinNotActive[] __asm__("s_09631a54");
extern const char msgSetActiveAMFMCluster[] __asm__("s_09631694");
extern const char msgSetActiveCDCCluster[] __asm__("s_096316d4");
extern const char msgSetActiveDVDCCluster[] __asm__("s_09631714");
extern const char msgTheftActive[] __asm__("s_09631754");
extern const char msgTheftInactive[] __asm__("s_09631774");

void avrcpVolumeStop();

void CAudioManagementPresCtrl::requestRequestConnection(const CConn &conn)
{
    CHBTrace trace(&traceRequestConnection);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgRequestConnection, connectionName(conn));
    int source;
    int state;
    int sink = -2;
    source = -2;
    state = getActiveCluster(&conn);
    if (findChannelMapping(conn, m_variant, state, sink, source) && sink != -2) {
        CSPAudioManagement &sp = *this;
        if (!sp.available()) {
            if (trace.isEnabled(TRACE_INFO))
                trace.debug(msgNotReady);
            sp.errorConnection(conn, 4);
            return;
        }
        int zone = connectionZone(&conn);
        if (zone == 0) {
            if (m_entConnection.m_id != conn.m_id) {
                if (m_entConnection.m_id == 20)
                    avrcpVolumeStop();
                if (m_stopTimer.isActive()) {
                    if (trace.isEnabled(TRACE_INFO))
                        trace.debug(msgStopTimer, connectionName(m_entConnection));
                    m_stopPending = zone;
                    m_stopTimer.stop();
                    sp.stopConnection(m_entConnection);
                }
            }
            m_entConnection.m_id = conn.m_id;
        }
        if (state != 0) {
            m_clusterConnection.requestConnection(conn);
            return;
        }
        switch (conn.m_id) {
        case 100:
        case 105:
        case 113:
            m_callConnection = conn.m_id;
            break;
        case 97:
        case 99:
        case 104:
            m_phoneConnection = conn.m_id;
            m_helper.setMicMode(conn);
            break;
        case 86:
        case 87:
        case 88:
        case 89:
        case 90:
        case 98:
        case 103:
        case 112:
        case 114:
        case 115:
            m_helper.setMicMode(conn);
            break;
        case 110:
        case 111: {
            int on = 1;
            m_helper.switchAudioBTHS(conn, on);
            return;
        }
        case 102:
        case 107: {
            int on = 1;
            m_muteConnection = conn.m_id;
            m_helper.setPhoneMute(on);
            sp.startConnection(conn);
            return;
        }
        case 96:
            if (trace.isEnabled(TRACE_INFO))
                trace.debug(msgNewMutePin, sinkName(m_mutePinSink));
            sink = m_mutePinSink;
            m_activeMutePinSink = sink;
            break;
        }
        m_proxy->requestConnection(sink, source);
    } else {
        trace.warning(msgNotAvailable);
        CSPAudioManagement &sp = *this;
        sp.stopConnection(conn);
    }
}

void CAudioManagementPresCtrl::requestReleaseConnection(const CConn &conn)
{
    CHBTrace trace(&traceReleaseConnection);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgReleaseConnection, connectionName(conn));
    int source;
    int state;
    int sink = -2;
    source = -2;
    state = getActiveCluster(&conn);
    if (findChannelMapping(conn, m_variant, state, sink, source) && sink != -2) {
        if (state != 0) {
            m_clusterConnection.releaseConnection(conn);
            return;
        }
        CSPAudioManagement &sp = *this;
        if (!sp.available()) {
            trace.info(msgReleaseNotReady);
            return;
        }
        switch (conn.m_id) {
        case 100:
        case 105:
        case 113:
            if (conn.m_id != m_callConnection) {
                trace.warning(msgNotActive, connectionName(conn));
                sp.stopConnection(conn);
                return;
            }
            break;
        case 110:
        case 111: {
            int on = 0;
            m_helper.switchAudioBTHS(conn, on);
            return;
        }
        case 102:
        case 107:
            if (conn.m_id == m_muteConnection) {
                m_muteConnection = 0;
                int on = 0;
                m_helper.setPhoneMute(on);
            }
            sp.stopConnection(conn);
            return;
        case 16:
        case 17:
            if (updateMixerControl(conn, 1, false)) {
            } else {
                trace.info(msgStopMixerError);
            }
            break;
        case 96:
            if (m_activeMutePinSink != -2) {
                if (trace.isEnabled(TRACE_INFO))
                    trace.debug(msgReleaseMutePin, sinkName(sink));
                sink = m_activeMutePinSink;
            } else {
                trace.warning(msgMutePinNotActive, connectionName(conn));
                sp.stopConnection(conn);
                return;
            }
            break;
        }
        m_proxy->releaseConnection(sink, source);
    } else {
        trace.warning(msgNotAvailable);
        CSPAudioManagement &sp = *this;
        sp.stopConnection(conn);
    }
}

void CAudioManagementPresCtrl::requestFadeToConnection(const CConn &conn)
{
    CHBTrace trace(&traceFadeToConnection);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgFadeToConnection, connectionName(conn));
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found) {
        switch (conn.m_id) {
        case 100:
        case 105:
        case 113: {
            CSPAudioManagement &sp = *this;
            sp.fadedIn(conn);
            break;
        }
        case 4: {
            CSPAudioManagement &sp = *this;
            sp.fadedIn(conn);
            break;
        }
        default:
            m_proxy->fadeToConnection(sink, source);
            break;
        }
    } else {
        trace.warning(msgNotAvailable);
    }
}

void CAudioManagementPresCtrl::requestRequestActiveEntertainmentConnection(const int &terminal)
{
    CHBTrace trace(&traceActiveEntConnection);
    trace.info(msgActiveEntConnection, terminal);
    CSPAudioManagement &sp = *this;
    sp.responseActiveEntertainmentConnection(m_entConnection, terminal);
    trace.info(msgResponseActiveEnt, m_entConnection.m_id, terminal);
}

void CAudioManagementPresCtrl::requestRequestActiveConnection(const int &terminal)
{
    CHBTrace trace(&traceActiveConnection);
    if (terminal == 1) {
        trace.info(msgActiveConnection, 1);
        int front = 0;
        m_proxy->requestActiveConnection(front);
    } else {
        trace.warning(msgActiveConnectionNotImpl, terminal);
    }
}

void CAudioManagementPresCtrl::requestStopAudioDone(const CConn &conn)
{
    CHBTrace trace(&traceStopAudioDone);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgStopAudioDone, connectionName(conn));
    m_helper.stopAudioDone(conn);
}

void CAudioManagementPresCtrl::requestSetActiveAMFMCluster(const int &cluster)
{
    CHBTrace trace(&traceSetActiveAMFMCluster);
    trace.info(msgSetActiveAMFMCluster, cluster);
    setActiveAMFMCluster(cluster);
}

void CAudioManagementPresCtrl::requestSetActiveCDCCluster(const int &cluster)
{
    CHBTrace trace(&traceSetActiveCDCCluster);
    trace.info(msgSetActiveCDCCluster, cluster);
    setActiveCDCCluster(cluster);
}

void CAudioManagementPresCtrl::requestSetActiveDVDCCluster(const int &cluster)
{
    CHBTrace trace(&traceSetActiveDVDCCluster);
    trace.info(msgSetActiveDVDCCluster, cluster);
    setActiveDVDCCluster(cluster);
}

void CAudioManagementPresCtrl::requestSetActiveTheftProtection(const int &active)
{
    CHBTrace trace(&traceSetActiveTheftProtection);
    m_theftProtection = active;
    if (active && ((m_engFlags >> 3) & 1)) {
        trace.info(msgTheftActive);
        requestRequestConnection((CConn){6});
    } else {
        trace.info(msgTheftInactive);
        requestReleaseConnection((CConn){6});
    }
}

extern const CHBTraceInfo traceSetVolume __asm__("d_09cfb12c");
extern const char msgSetVolume[] __asm__("s_09630ac4");
extern const CHBTraceInfo traceGetVolume __asm__("d_09cfb120");
extern const char msgGetVolume[] __asm__("s_09630b0c");
extern const CHBTraceInfo traceIncreaseVolume __asm__("d_09cfb114");
extern const char msgIncreaseVolume[] __asm__("s_09630b44");
extern const CHBTraceInfo traceDecreaseVolume __asm__("d_09cfb108");
extern const char msgDecreaseVolume[] __asm__("s_09630b90");
extern const CHBTraceInfo traceSetBass __asm__("d_09cfb0e4");
extern const char msgSetBass[] __asm__("s_09630c90");
extern const CHBTraceInfo traceGetBass __asm__("d_09cfb0d8");
extern const char msgGetBass[] __asm__("s_09630cd4");
extern const CHBTraceInfo traceIncreaseBass __asm__("d_09cfb0cc");
extern const char msgIncreaseBass[] __asm__("s_09630d0c");
extern const CHBTraceInfo traceDecreaseBass __asm__("d_09cfb0c0");
extern const char msgDecreaseBass[] __asm__("s_09630d54");
extern const CHBTraceInfo traceSetTreble __asm__("d_09cfb0b4");
extern const char msgSetTreble[] __asm__("s_09630d9c");
extern const CHBTraceInfo traceGetTreble __asm__("d_09cfb0a8");
extern const char msgGetTreble[] __asm__("s_09630de4");
extern const CHBTraceInfo traceIncreaseTreble __asm__("d_09cfb09c");
extern const char msgIncreaseTreble[] __asm__("s_09630e1c");
extern const CHBTraceInfo traceDecreaseTreble __asm__("d_09cfb090");
extern const char msgDecreaseTreble[] __asm__("s_09630e68");
extern const CHBTraceInfo traceSetFader __asm__("d_09cfb084");
extern const char msgSetFader[] __asm__("s_09630eb4");
extern const CHBTraceInfo traceGetFader __asm__("d_09cfb078");
extern const char msgGetFader[] __asm__("s_09630ef8");
extern const CHBTraceInfo traceIncreaseFader __asm__("d_09cfb06c");
extern const char msgIncreaseFader[] __asm__("s_09630f30");
extern const CHBTraceInfo traceDecreaseFader __asm__("d_09cfb060");
extern const char msgDecreaseFader[] __asm__("s_09630f78");
extern const CHBTraceInfo traceSetBalance __asm__("d_09cfb054");
extern const char msgSetBalance[] __asm__("s_09630fc0");
extern const CHBTraceInfo traceGetBalance __asm__("d_09cfb048");
extern const char msgGetBalance[] __asm__("s_09631008");
extern const CHBTraceInfo traceIncreaseBalance __asm__("d_09cfb03c");
extern const char msgIncreaseBalance[] __asm__("s_09631040");
extern const CHBTraceInfo traceDecreaseBalance __asm__("d_09cfb030");
extern const char msgDecreaseBalance[] __asm__("s_0963108c");
extern const CHBTraceInfo traceSetSubwoofer __asm__("d_09cfb024");
extern const char msgSetSubwoofer[] __asm__("s_096310d8");
extern const CHBTraceInfo traceGetSubwoofer __asm__("d_09cfb018");
extern const char msgGetSubwoofer[] __asm__("s_09631120");
extern const CHBTraceInfo traceSetSurroundLevel __asm__("d_09cfb00c");
extern const char msgSetSurroundLevel[] __asm__("s_0963115c");
extern const CHBTraceInfo traceGetSurroundLevel __asm__("d_09cfb000");
extern const char msgGetSurroundLevel[] __asm__("s_096311a8");
extern const CHBTraceInfo traceSetVolumeLeveling __asm__("d_09cfaff4");
extern const char msgSetVolumeLeveling[] __asm__("s_096311e8");
extern const CHBTraceInfo traceGetVolumeLeveling __asm__("d_09cfafe8");
extern const char msgGetVolumeLeveling[] __asm__("s_09631238");
extern const CHBTraceInfo traceSetInputGainOffset __asm__("d_09cfafac");
extern const char msgSetInputGainOffset[] __asm__("s_09631390");
extern const CHBTraceInfo traceGetInputGainOffset __asm__("d_09cfafa0");
extern const char msgGetInputGainOffset[] __asm__("s_096313e0");

void CAudioManagementPresCtrl::requestSetVolume(const CConn &conn, const short &value)
{
    CHBTrace trace(&traceSetVolume);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgSetVolume, connectionName(conn), value);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->setVolume(sink, source, value);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestGetVolume(const CConn &conn)
{
    CHBTrace trace(&traceGetVolume);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgGetVolume, connectionName(conn));
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->getVolume(sink, source);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestIncreaseVolume(const CConn &conn, const unsigned char &steps)
{
    CHBTrace trace(&traceIncreaseVolume);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgIncreaseVolume, connectionName(conn), steps);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->increaseVolume(sink, source, steps, 2);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestDecreaseVolume(const CConn &conn, const unsigned char &steps)
{
    CHBTrace trace(&traceDecreaseVolume);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgDecreaseVolume, connectionName(conn), steps);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->decreaseVolume(sink, source, steps, 2);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestSetBass(const CConn &conn, const short &value)
{
    CHBTrace trace(&traceSetBass);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgSetBass, connectionName(conn), value);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->setBass(sink, source, value);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestGetBass(const CConn &conn)
{
    CHBTrace trace(&traceGetBass);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgGetBass, connectionName(conn));
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->getBass(sink, source);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestIncreaseBass(const CConn &conn, const unsigned char &steps)
{
    CHBTrace trace(&traceIncreaseBass);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgIncreaseBass, connectionName(conn), steps);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->increaseBass(sink, source, steps);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestDecreaseBass(const CConn &conn, const unsigned char &steps)
{
    CHBTrace trace(&traceDecreaseBass);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgDecreaseBass, connectionName(conn), steps);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->decreaseBass(sink, source, steps);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestSetTreble(const CConn &conn, const short &value)
{
    CHBTrace trace(&traceSetTreble);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgSetTreble, connectionName(conn), value);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->setTreble(sink, source, value);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestGetTreble(const CConn &conn)
{
    CHBTrace trace(&traceGetTreble);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgGetTreble, connectionName(conn));
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->getTreble(sink, source);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestIncreaseTreble(const CConn &conn, const unsigned char &steps)
{
    CHBTrace trace(&traceIncreaseTreble);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgIncreaseTreble, connectionName(conn), steps);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->increaseTreble(sink, source, steps);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestDecreaseTreble(const CConn &conn, const unsigned char &steps)
{
    CHBTrace trace(&traceDecreaseTreble);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgDecreaseTreble, connectionName(conn), steps);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->decreaseTreble(sink, source, steps);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestSetFader(const CConn &conn, const short &value)
{
    CHBTrace trace(&traceSetFader);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgSetFader, connectionName(conn), value);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->setFader(sink, source, value);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestGetFader(const CConn &conn)
{
    CHBTrace trace(&traceGetFader);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgGetFader, connectionName(conn));
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->getFader(sink, source);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestIncreaseFader(const CConn &conn, const unsigned char &steps)
{
    CHBTrace trace(&traceIncreaseFader);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgIncreaseFader, connectionName(conn), steps);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->increaseFader(sink, source, steps);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestDecreaseFader(const CConn &conn, const unsigned char &steps)
{
    CHBTrace trace(&traceDecreaseFader);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgDecreaseFader, connectionName(conn), steps);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->decreaseFader(sink, source, steps);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestSetBalance(const CConn &conn, const short &value)
{
    CHBTrace trace(&traceSetBalance);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgSetBalance, connectionName(conn), value);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->setBalance(sink, source, value);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestGetBalance(const CConn &conn)
{
    CHBTrace trace(&traceGetBalance);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgGetBalance, connectionName(conn));
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->getBalance(sink, source);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestIncreaseBalance(const CConn &conn, const unsigned char &steps)
{
    CHBTrace trace(&traceIncreaseBalance);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgIncreaseBalance, connectionName(conn), steps);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->increaseBalance(sink, source, steps);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestDecreaseBalance(const CConn &conn, const unsigned char &steps)
{
    CHBTrace trace(&traceDecreaseBalance);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgDecreaseBalance, connectionName(conn), steps);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_proxy->decreaseBalance(sink, source, steps);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestSetSubwoofer(const CConn &conn, const short &value)
{
    CHBTrace trace(&traceSetSubwoofer);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgSetSubwoofer, connectionName(conn), value);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_stub->setSubwoofer(sink, source, value);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestGetSubwoofer(const CConn &conn)
{
    CHBTrace trace(&traceGetSubwoofer);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgGetSubwoofer, connectionName(conn));
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_stub->getSubwoofer(sink, source);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestSetSurroundLevel(const CConn &conn, const short &value)
{
    CHBTrace trace(&traceSetSurroundLevel);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgSetSurroundLevel, connectionName(conn), value);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_stub->setSurroundLevel(sink, source, value);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestGetSurroundLevel(const CConn &conn)
{
    CHBTrace trace(&traceGetSurroundLevel);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgGetSurroundLevel, connectionName(conn));
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_stub->getSurroundLevel(sink, source);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestSetVolumeLeveling(const CConn &conn, const short &value)
{
    CHBTrace trace(&traceSetVolumeLeveling);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgSetVolumeLeveling, connectionName(conn), value);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_stub->setVolumeLeveling(sink, source, value);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestGetVolumeLeveling(const CConn &conn)
{
    CHBTrace trace(&traceGetVolumeLeveling);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgGetVolumeLeveling, connectionName(conn));
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_stub->getVolumeLeveling(sink, source);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestSetInputGainOffset(const CConn &conn, const short &value)
{
    CHBTrace trace(&traceSetInputGainOffset);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgSetInputGainOffset, connectionName(conn), value);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_stub->setInputGainOffset(sink, source, value);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestGetInputGainOffset(const CConn &conn)
{
    CHBTrace trace(&traceGetInputGainOffset);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgGetInputGainOffset, connectionName(conn));
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_stub->getInputGainOffset(sink, source);
    else
        trace.warning(msgNotAvailable);
}

extern const CHBTraceInfo traceSetLoweringEntertainment __asm__("d_09cfb0fc");
extern const CHBTraceInfo traceGetLoweringEntertainment __asm__("d_09cfb0f0");
extern const char msgSetLoweringEntertainment[] __asm__("s_09630bdc");
extern const char msgGetLoweringEntertainment[] __asm__("s_09630c3c");

void CAudioManagementPresCtrl::requestSetLoweringEntertainment(const CConn &conn, const int &entType, const short &value)
{
    CHBTrace trace(&traceSetLoweringEntertainment);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgSetLoweringEntertainment, connectionName(conn), entType, value);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found) {
        if (entType == 0)
            m_stub->setLoweringEntertainment(sink, source, 1, value);
        else
            m_stub->setLoweringEntertainment(sink, source, 0, value);
    } else {
        trace.warning(msgNotAvailable);
    }
}

void CAudioManagementPresCtrl::requestGetLoweringEntertainment(const CConn &conn, const int &entType)
{
    CHBTrace trace(&traceGetLoweringEntertainment);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgGetLoweringEntertainment, connectionName(conn), entType);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found) {
        if (entType == 0)
            m_stub->getLoweringEntertainment(sink, source, 1);
        else
            m_stub->getLoweringEntertainment(sink, source, 0);
    } else {
        trace.warning(msgNotAvailable);
    }
}

extern const CHBTraceInfo traceSetSoundSet __asm__("d_09cfafdc");
extern const CHBTraceInfo traceGetSoundSet __asm__("d_09cfafd0");
extern const CHBTraceInfo traceSetDynSoundControl __asm__("d_09cfafc4");
extern const CHBTraceInfo traceGetDynSoundControl __asm__("d_09cfafb8");
extern const char msgSetSoundSet[] __asm__("s_09631278");
extern const char msgGetSoundSet[] __asm__("s_096312c4");
extern const char msgSetDynSoundControl[] __asm__("s_09631300");
extern const char msgGetDynSoundControl[] __asm__("s_09631350");

void CAudioManagementPresCtrl::requestSetSoundSet(const CConn &conn, const int &soundSet)
{
    CHBTrace trace(&traceSetSoundSet);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgSetSoundSet, connectionName(conn), soundSet);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_stub->setSoundSet(sink, source, soundSet);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestGetSoundSet(const CConn &conn)
{
    CHBTrace trace(&traceGetSoundSet);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgGetSoundSet, connectionName(conn));
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_stub->getSoundSet(sink, source);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestSetDynSoundControl(const CConn &conn, const short &level)
{
    CHBTrace trace(&traceSetDynSoundControl);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgSetDynSoundControl, connectionName(conn), level);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_stub->setDynSoundControl(sink, source, level == 0);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestGetDynSoundControl(const CConn &conn)
{
    CHBTrace trace(&traceGetDynSoundControl);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgGetDynSoundControl, connectionName(conn));
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_stub->getDynSoundControl(sink, source);
    else
        trace.warning(msgNotAvailable);
}

extern const CHBTraceInfo traceGetMenuVolumeRange __asm__("d_09cfaf94");
extern const CHBTraceInfo traceGetInputGainOffsetRange __asm__("d_09cfaf88");
extern const CHBTraceInfo traceSetSurroundOnOff __asm__("d_09cfaf7c");
extern const char msgGetMenuVolumeRange[] __asm__("s_09631468");
extern const char msgGetInputGainOffsetRange[] __asm__("s_096314a8");
extern const char textOn[] __asm__("s_096314f0");
extern const char textOff[] __asm__("s_096314f4");
extern const char msgSetSurroundOnOff[] __asm__("s_096314f8");

void CAudioManagementPresCtrl::requestGetMenuVolumeRange(const CConn &conn)
{
    CHBTrace trace(&traceGetMenuVolumeRange);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgGetMenuVolumeRange, connectionName(conn));
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_stub->getMenuVolumeRange(m_rangeInfo, sink, source);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestGetInputGainOffsetRange(const CConn &conn)
{
    CHBTrace trace(&traceGetInputGainOffsetRange);
    if (trace.isEnabled(TRACE_INFO))
        trace.debug(msgGetInputGainOffsetRange, connectionName(conn));
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_stub->getInputGainOffsetRange(m_rangeInfo, sink, source);
    else
        trace.warning(msgNotAvailable);
}

void CAudioManagementPresCtrl::requestSetSurroundOnOff(const CConn &conn, const int &on)
{
    CHBTrace trace(&traceSetSurroundOnOff);
    const char *text = textOn;
    if (!on)
        text = textOff;
    trace.info(msgSetSurroundOnOff, text);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(conn, m_variant, getActiveCluster(&conn), sink, source) && sink != -2;
    if (found)
        m_stub->setSurroundOnOff(sink, source, on);
    else
        trace.warning(msgNotAvailable);
}

extern const char msgGetMenuVolEntRange[] __asm__("s_09631538");

void CAudioManagementPresCtrl::requestGetMenuVolEntRange(const int &type)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfaf70);
    trace.info(msgGetMenuVolEntRange, type);
    int source;
    int sink = -2;
    source = -2;
    bool found = findChannelMapping(m_entConnection, m_variant, getActiveCluster(&m_entConnection), sink, source)
        && sink != -2;
    if (found) {
        switch (type) {
        case 1:
            m_stub->getMenuVolEntRangeHigh(m_rangeInfo, sink, source);
            break;
        case 0:
            m_stub->getMenuVolEntRangeLow(m_rangeInfo, sink, source);
            break;
        }
    }
}
