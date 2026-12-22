/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *text) __asm__("FUN_0807eebc");

extern const CHBTraceInfo traceTrigger __asm__("d_09cd8e58");
extern const char fileNameRequestFSM[] __asm__("s_094909a4");
extern const char textTriggerCalled[] __asm__("s_09490afc");
extern const char textRequest[] __asm__("s_09490b4c");
extern const char textIllegalCall[] __asm__("s_09490a50");
extern const char textClass[] __asm__("s_09490a84");
extern const char textNotProcessed[] __asm__("s_09490a94");
extern const char textTransition[] __asm__("s_094909f8");
extern const char textGRequest[] __asm__("s_09490934");
extern const char textIdle[] __asm__("s_09490940");
extern const char textExclusiveFunction[] __asm__("s_09490948");
extern const char textAbortingExclusiveFunction[] __asm__("s_0949095c");
extern const char textWaveband[] __asm__("s_09490978");
extern const char *const requestStateNames[] __asm__("d_09490c04");

struct STunerRequestInfo {
    enum { Waveband = 5, Seek = 6 };

    int m_type;
    int m_waveband;
    int m_1[2];
};

class CGRequestActions {
public:
    virtual void finishRequest();
    virtual void lostAudioFocus();
    virtual void abortRequest(const STunerRequestInfo &request);
    virtual void storeRequest(const STunerRequestInfo &request);
    virtual void continueRequest();
    virtual void timeout();
    virtual void startRequest(const STunerRequestInfo &request);
};

class CGRequestFSM {
public:
    enum { GRequest, Idle, ExclusiveFunction, AbortingExclusiveFunction, Waveband, NoState };

    void request(const STunerRequestInfo &newRequest, const int &abortAnnouncement, const int &abortRequest) __asm__("FUN_0834d40c");

private:
    int isInState(int state) const __asm__("FUN_0834ca40");
    void resetInitial(int state) __asm__("FUN_0834ca78");
    void enterState(int state) __asm__("FUN_0834c91c");

    int m_0[4];
    CGRequestActions *m_actions;
    int m_initial[NoState + 1];
    int m_state;
    int m_busy;
    int m_timer[4];
    int m_timeout;
    int m_activeType;
    int m_1[3];
    int m_announcement;
};

void CGRequestFSM::request(const STunerRequestInfo &newRequest, const int &abortAnnouncement, const int &abortRequest)
{
    CHBTrace trace(&traceTrigger);
    trace.info(textTriggerCalled, textRequest);
    if (m_state == NoState) {
        hbAssertFailed(247, fileNameRequestFSM);
    } else if (m_busy) {
        CHBFormatString message(textIllegalCall, textClass, textRequest);
        hbErrorMsg(250, fileNameRequestFSM, message.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (abortRequest && newRequest.m_type != STunerRequestInfo::Waveband && isInState(AbortingExclusiveFunction)) {
                trace.info(textTransition, textAbortingExclusiveFunction, textAbortingExclusiveFunction, textGRequest);
                m_actions->storeRequest(newRequest);
            } else if ((!m_announcement || abortAnnouncement) && isInState(Idle)) {
                trace.info(textTransition, textIdle, textIdle, textGRequest);
                m_actions->startRequest(newRequest);
            } else if ((!m_announcement || abortAnnouncement) && abortRequest && newRequest.m_type == STunerRequestInfo::Waveband && isInState(ExclusiveFunction)) {
                trace.info(textTransition, textExclusiveFunction, textWaveband, textGRequest);
                resetInitial(ExclusiveFunction);
                m_actions->abortRequest(newRequest);
                enterState(Waveband);
                m_initial[GRequest] = Waveband;
            } else if ((!m_announcement || abortAnnouncement) && abortRequest && newRequest.m_type != STunerRequestInfo::Waveband && isInState(ExclusiveFunction)) {
                trace.info(textTransition, textExclusiveFunction, textAbortingExclusiveFunction, textGRequest);
                resetInitial(ExclusiveFunction);
                m_actions->abortRequest(newRequest);
                enterState(AbortingExclusiveFunction);
                m_initial[GRequest] = AbortingExclusiveFunction;
            } else if (newRequest.m_type == STunerRequestInfo::Waveband && isInState(Waveband)) {
                trace.info(textTransition, textWaveband, textWaveband, textGRequest);
                m_actions->storeRequest(newRequest);
            } else if (m_activeType == STunerRequestInfo::Seek && newRequest.m_type == STunerRequestInfo::Seek && isInState(ExclusiveFunction)) {
                trace.info(textTransition, textExclusiveFunction, textExclusiveFunction, textGRequest);
                m_actions->startRequest(newRequest);
            } else if (abortRequest && newRequest.m_type == STunerRequestInfo::Waveband && isInState(AbortingExclusiveFunction)) {
                trace.info(textTransition, textAbortingExclusiveFunction, textWaveband, textGRequest);
                resetInitial(AbortingExclusiveFunction);
                m_actions->storeRequest(newRequest);
                enterState(Waveband);
                m_initial[GRequest] = Waveband;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(textNotProcessed, requestStateNames[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}
