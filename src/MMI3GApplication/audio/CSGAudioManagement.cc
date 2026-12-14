/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CVolumeDataC1Ev=0x0838e898 _ZN11CVolumeDataD1Ev=0x0838e8da _ZN11CTrebleDataC1Ev=0x0838e8e8 _ZN11CTrebleDataD1Ev=0x0838e92a _ZN9CBassDataC1Ev=0x0838e938 _ZN9CBassDataD1Ev=0x0838e97a _ZN12CBalanceDataC1Ev=0x0838e988 _ZN12CBalanceDataD1Ev=0x0838e9ca _ZN10CFaderDataC1Ev=0x0838e9d8 _ZN10CFaderDataD1Ev=0x0838ea1a _ZN13CSurroundDataC1Ev=0x0838ea28 _ZN13CSurroundDataD1Ev=0x0838ea62 _ZN15CForegroundDataC1Ev=0x0838ea70 _ZN15CForegroundDataD1Ev=0x0838eaa8 */
#include "../hb/CHBTrace.h"

extern const CHBTraceInfo traceSG __asm__("d_09cd962c");
extern const CHBTraceInfo traceSGValue __asm__("d_09cd9620");
extern const CHBTraceInfo traceSGSource __asm__("d_09cd9614");
extern const char msgRespStart[] __asm__("s_094e61fc");
extern const char msgRespStop[] __asm__("s_094e623c");
extern const char msgRespPause[] __asm__("s_094e627c");
extern const char msgRespAudible[] __asm__("s_094e62bc");
extern const char msgRespError[] __asm__("s_094e6300");
extern const char msgRespVolume[] __asm__("s_094e6468");
extern const char msgRespTreble[] __asm__("s_094e6550");
extern const char msgRespBass[] __asm__("s_094e6518");
extern const char msgRespBalance[] __asm__("s_094e64a4");
extern const char msgRespFader[] __asm__("s_094e64e0");
extern const char msgRespSurround[] __asm__("s_094e658c");
extern const char msgRespForeground[] __asm__("s_094e65c8");
extern const char callBlob[] __asm__("d_094e6233");
extern const char callStopBlob[] __asm__("d_094e6272");
extern const char callPauseBlob[] __asm__("d_094e62b3");
extern const char callAudible[] __asm__("d_094e62f8");

const char *sourceName(int id) __asm__("FUN_083816d8");
const char *sinkName(int id) __asm__("FUN_08381cb0");
const char *errorText(int code) __asm__("FUN_0838c8c0");

struct CListenerTarget;
typedef void (*ListenerFn)(CListenerTarget *target, const int &src, const int &sink);

struct CListenerCall {
    int m_fn;
    int m_adj;
};

struct CVolumeData {
    CVolumeData();
    ~CVolumeData();
    int m_src;
    int m_sink;
    signed char m_value;
};

struct CTrebleData {
    CTrebleData();
    ~CTrebleData();
    int m_src;
    int m_sink;
    signed char m_value;
};

struct CBassData {
    CBassData();
    ~CBassData();
    int m_src;
    int m_sink;
    signed char m_value;
};

struct CBalanceData {
    CBalanceData();
    ~CBalanceData();
    int m_src;
    int m_sink;
    signed char m_value;
};

struct CFaderData {
    CFaderData();
    ~CFaderData();
    int m_src;
    int m_sink;
    signed char m_value;
};

struct CSurroundData {
    CSurroundData();
    ~CSurroundData();
    int m_src;
    int m_sink;
    int m_value;
};

struct CForegroundData {
    CForegroundData();
    ~CForegroundData();
    int m_src;
    int m_sink;
    int m_value;
};

class CAudioListener {
public:
    void invoke(int src, int sink, CListenerCall call) __asm__("FUN_08389830");
    void error(int src, int sink, int err) __asm__("FUN_08389870");

private:
    int m_0;
    char *m_target;
};

struct CListenerNode {
    CAudioListener *m_listener;
    CListenerNode *m_next;
};

class CListenerRegistry {
public:
    CListenerNode *find(int src, int sink) __asm__("FUN_08389730");
};

class CSGAudioManagement {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void onResponseForeground(const CForegroundData &data);
    virtual void onResponseVolume(const CVolumeData &data);
    virtual void onResponseTreble(const CTrebleData &data);
    virtual void onResponseBass(const CBassData &data);
    virtual void onResponseBalance(const CBalanceData &data);
    virtual void onResponseFader(const CFaderData &data);
    virtual void onResponseSurround(const CSurroundData &data);
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void onResponseSetAudible(const unsigned &src, const unsigned &sink);
    virtual void onResponseStart(const unsigned &src, const unsigned &sink);
    virtual void onResponsePause(const unsigned &src, const unsigned &sink);
    virtual void onResponseStop(const unsigned &src, const unsigned &sink);
    virtual void onResponseError(const unsigned &src, const unsigned &sink, const unsigned &err);

    void responseStart(int src, int sink) __asm__("FUN_0838b364");
    void responseStop(int src, int sink) __asm__("FUN_0838b408");
    void responsePause(int src, int sink) __asm__("FUN_0838b4ac");
    void responseSetAudible(int src, int sink) __asm__("FUN_0838b550");
    void responseError(int src, int sink, int err) __asm__("FUN_0838b5f4");
    void responseVolume(int src, int sink, int value) __asm__("FUN_0838b89c");
    void responseTreble(int src, int sink, int value) __asm__("FUN_0838bb3c");
    void responseBass(int src, int sink, int value) __asm__("FUN_0838ba94");
    void responseBalance(int src, int sink, int value) __asm__("FUN_0838b944");
    void responseFader(int src, int sink, int value) __asm__("FUN_0838b9ec");
    void responseSurround(int src, int sink, int value) __asm__("FUN_0838bbe4");
    void responseForeground(int src, int sink, int value) __asm__("FUN_0838bc84");
    void notifyListeners(int src, int sink, CListenerCall call) __asm__("FUN_0838b308");

private:
    int m_4[68];
    CListenerRegistry *m_registry;
};

void CAudioListener::invoke(int src, int sink, CListenerCall call)
{
    if (m_target) {
        ListenerFn fn = (call.m_fn & 1) ? *(ListenerFn *)(*(int *)(m_target + call.m_adj) + call.m_fn - 1)
                                        : (ListenerFn)call.m_fn;
        fn((CListenerTarget *)(m_target + call.m_adj), src, sink);
    }
}

void CSGAudioManagement::notifyListeners(int src, int sink, CListenerCall call)
{
    CListenerNode *node = m_registry->find(src, sink);
    if (node) {
        do {
            node->m_listener->invoke(src, sink, call);
            node = node->m_next;
        } while (node);
    }
}

void CSGAudioManagement::responseStart(int src, int sink)
{
    CHBTrace trace(&traceSG);
    const char *srcText = sourceName(src);
    const char *sinkText = sinkName(sink);
    trace.info(msgRespStart, srcText, sinkText);
    notifyListeners(src, sink, *(const CListenerCall *)(callBlob + 1));
    onResponseStart(src, sink);
}

void CSGAudioManagement::responseStop(int src, int sink)
{
    CHBTrace trace(&traceSG);
    const char *srcText = sourceName(src);
    const char *sinkText = sinkName(sink);
    trace.info(msgRespStop, srcText, sinkText);
    notifyListeners(src, sink, *(const CListenerCall *)(callStopBlob + 2));
    onResponseStop(src, sink);
}

void CSGAudioManagement::responsePause(int src, int sink)
{
    CHBTrace trace(&traceSG);
    const char *srcText = sourceName(src);
    const char *sinkText = sinkName(sink);
    trace.info(msgRespPause, srcText, sinkText);
    notifyListeners(src, sink, *(const CListenerCall *)(callPauseBlob + 1));
    onResponsePause(src, sink);
}

void CSGAudioManagement::responseSetAudible(int src, int sink)
{
    CHBTrace trace(&traceSG);
    const char *srcText = sourceName(src);
    const char *sinkText = sinkName(sink);
    trace.info(msgRespAudible, srcText, sinkText);
    notifyListeners(src, sink, *(const CListenerCall *)(callAudible + 0));
    onResponseSetAudible(src, sink);
}

void CSGAudioManagement::responseVolume(int src, int sink, int value)
{
    CHBTrace trace(&traceSGValue);
    trace.info(msgRespVolume, sourceName(src), sinkName(sink), value, value);
    CVolumeData data;
    data.m_src = src;
    data.m_sink = sink;
    data.m_value = value;
    onResponseVolume(data);
}

void CSGAudioManagement::responseTreble(int src, int sink, int value)
{
    CHBTrace trace(&traceSGValue);
    trace.info(msgRespTreble, sourceName(src), sinkName(sink), value, value);
    CTrebleData data;
    data.m_src = src;
    data.m_sink = sink;
    data.m_value = value;
    onResponseTreble(data);
}

void CSGAudioManagement::responseBass(int src, int sink, int value)
{
    CHBTrace trace(&traceSGValue);
    trace.info(msgRespBass, sourceName(src), sinkName(sink), value, value);
    CBassData data;
    data.m_src = src;
    data.m_sink = sink;
    data.m_value = value;
    onResponseBass(data);
}

void CSGAudioManagement::responseBalance(int src, int sink, int value)
{
    CHBTrace trace(&traceSGValue);
    trace.info(msgRespBalance, sourceName(src), sinkName(sink), value, value);
    CBalanceData data;
    data.m_src = src;
    data.m_sink = sink;
    data.m_value = value;
    onResponseBalance(data);
}

void CSGAudioManagement::responseFader(int src, int sink, int value)
{
    CHBTrace trace(&traceSGValue);
    trace.info(msgRespFader, sourceName(src), sinkName(sink), value, value);
    CFaderData data;
    data.m_src = src;
    data.m_sink = sink;
    data.m_value = value;
    onResponseFader(data);
}

void CSGAudioManagement::responseSurround(int src, int sink, int value)
{
    CHBTrace trace(&traceSGValue);
    trace.info(msgRespSurround, sourceName(src), sinkName(sink), value);
    CSurroundData data;
    data.m_src = src;
    data.m_sink = sink;
    data.m_value = value;
    onResponseSurround(data);
}

void CSGAudioManagement::responseForeground(int src, int sink, int value)
{
    CHBTrace trace(&traceSGSource);
    trace.info(msgRespForeground, sourceName(src), sinkName(sink), value);
    CForegroundData data;
    data.m_src = src;
    data.m_sink = sink;
    data.m_value = value;
    onResponseForeground(data);
}

void CSGAudioManagement::responseError(int src, int sink, int err)
{
    CHBTrace trace(&traceSG);
    trace.error(msgRespError, sourceName(src), sinkName(sink), errorText(err), err);
    CListenerNode *node = m_registry->find(src, sink);
    if (node) {
        do {
            node->m_listener->error(src, sink, err);
            node = node->m_next;
        } while (node);
    }
    onResponseError(src, sink, err);
}
