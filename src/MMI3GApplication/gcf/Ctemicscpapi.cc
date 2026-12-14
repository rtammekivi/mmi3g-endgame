/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN14CtemicscpMutexC1Eii=0x08084800 _ZN14CtemicscpMutexD1Ev=0x08084844 _ZN21CtemicscpEventHandlerC2EPKc=0x089eec20 _ZN21CtemicscpEventHandlerD2Ev=0x089eec44 _ZN18CtemicstackelementC1EP17CtemicscpCallback=0x089ec878 _ZTV12Ctemicscpapi=0x09726aac _ZN12CtemicscpapiC2EPKc=0x089eab48 _ZN12CtemicscpapiD0Ev=0x089ec3b8 _ZN12CtemicscpapiD1Ev=0x089ec51c _ZN12CtemicscpapiD2Ev=0x089ec67c _ZN12Ctemicscpapi4sendEP9GCFStructP17CtemicscpCallback=0x089eb9f4 _ZN12Ctemicscpapi10registeredEv=0x089ebb18 _ZN12Ctemicscpapi12ctrlRegisterERK9CHBStringP9GCFStruct=0x089ebb26 _ZN12Ctemicscpapi9ctrlResetERK9CHBStringP9GCFStruct=0x089ebb34 _ZN12Ctemicscpapi14ctrlUnregisterERK9CHBStringP9GCFStruct=0x089ebbac _ZN12Ctemicscpapi12processEventEP14CtemicscpEvent=0x089ec008 */
#include "CHBString.h"
#include "CHBTrace.h"
#include "CGcfMessage.h"
#include "CGScpApi.h"

extern "C" {
unsigned hbStrlen(const char *s) __asm__("FUN_0804cc08");
int sprintf(char *buf, const char *fmt, ...);
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804b60c");
int GCFParse_Init(void **parser) __asm__("FUN_0804c4b4");
int GCFParse_DeInit(void **parser) __asm__("FUN_08048e04");
int GCFParse_Parse(void *parser, const char *msg, GCFStruct **gcf) __asm__("FUN_08048e20");
int GCFParse_FreeGCFStruct(void *parser, GCFStruct *gcf) __asm__("FUN_08049e88");
int GCFCreator_Create(GCFStruct *gcf, char **msg) __asm__("FUN_0804c3b8");
int GCFCreator_FreeGCFMsg(char *msg) __asm__("FUN_0804a6d8");
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *hbMalloc(unsigned size) __asm__("FUN_0807e348");
void hbFree(void *p) __asm__("FUN_0807e3c4");
void hbSleep(int ms) __asm__("FUN_08080784");

class CtemicscpCallback {
public:
    virtual void v0();
    virtual CtemicscpCallback *clone();
};

class Ctemicstackelement {
public:
    Ctemicstackelement(CtemicscpCallback *callback);
    virtual ~Ctemicstackelement();
    int setGCFStruct(GCFStruct *gcf) __asm__("FUN_089ec928");
    GCFStruct *gcfStruct() __asm__("FUN_089ec94c");
    CtemicscpCallback *callback() __asm__("FUN_089ec95c");

private:
    GCFStruct *m_gcf;
    CtemicscpCallback *m_callback;
};

class CtemicsacProxy {
public:
    void addListener(unsigned mask, CtemicscpEventHandler *handler) __asm__("FUN_089ee4c4");
    void removeListener(CtemicscpEventHandler *handler) __asm__("FUN_089ee4d8");
    int open(CtemicscpEventHandler *handler, const CHBString &type) __asm__("FUN_089ee540");
    int write(CtemicscpEventHandler *handler, const CHBString &cmd, const int &flags) __asm__("FUN_089ee5a4");
    int reset(CtemicscpEventHandler *handler) __asm__("FUN_089ee61c");
    const int &openRetry() const { return m_openRetry; }
    const int &commandPending() const { return m_commandPending; }
    const CHBString &command() const { return m_command; }
    const int &resend() const { return m_resend; }

    char m_0[100];
    CHBString m_answer;
    int m_answerCode;
    int m_108;
    int m_openState;
    int m_116[2];
    int m_openRetry;
    int m_commandPending;
    CHBString m_command;
    int m_resend;
};

CtemicsacProxy *getSacProxy(const char *name) __asm__("FUN_089ee450");
void releaseSacProxy(CtemicsacProxy *proxy) __asm__("FUN_089ee47c");

extern const CHBTraceInfo traceTemicscpapi __asm__("d_09d08e74");
extern const char sInitParser[] __asm__("s_09726ae0");
extern const char sTemicFile[] __asm__("s_09726b1c");
extern const char sAddNull[] __asm__("s_09726b30");
extern const char sAddNoMemory[] __asm__("s_09726b64");
extern const char sNoConnectionInfo[] __asm__("s_09726ba8");
extern const char sDefaultConnection[] __asm__("s_09726c48");
extern const char sRuleSuffix[] __asm__("s_09726c54");
extern const char sProxyNull[] __asm__("s_09726c5c");
extern const char sListenerNull[] __asm__("s_09726c8c");
extern const char sListenerNoMemory[] __asm__("s_09726cb8");
extern const char sParseFailed[] __asm__("s_09726cf0");
extern const char sParseNoParser[] __asm__("s_09726d30");
extern const char sFreeFailed[] __asm__("s_09726d68");
extern const char sFreeNoParser[] __asm__("s_09726da8");
extern const char sCompareParam[] __asm__("s_09726ddc");
extern const char sRemoveParam[] __asm__("s_09726e1c");
extern const char sInNoMemory[] __asm__("s_09726e58");
extern const char sInNoResponse[] __asm__("s_09726ea0");
extern const char sInNoAdd[] __asm__("s_09726ee8");
extern const char sInNoCall[] __asm__("s_09726f38");
extern const char sInNoGcf[] __asm__("s_09726f84");
extern const char sInUnhandled[] __asm__("s_09726fd4");
extern const char sOutParam[] __asm__("s_09727018");
extern const char sOutNoCall[] __asm__("s_0972705c");
extern const char sOutNoGcf[] __asm__("s_097270a8");
extern const char sOutNoMemory[] __asm__("s_097270f4");
extern const char sOutNoAdd[] __asm__("s_0972715c");
extern const char sOutUnhandled[] __asm__("s_097271b4");
extern const char sWriteError[] __asm__("s_097271f8");
extern const char sCtrlUrgs[] __asm__("s_09727230");
extern const char sSpace[] __asm__("d_0972723c");
extern const char sSemicolon[] __asm__("d_09727240");
extern const char sCtrlRega[] __asm__("s_09727244");
extern const char sAddr[] __asm__("s_09727250");
extern const char sSendBuild[] __asm__("s_09727258");
extern const char sSendIgnored[] __asm__("s_097272b0");
extern const char sSendWrite[] __asm__("s_097272ec");
extern const char sSendNoProxy[] __asm__("s_0972731c");
extern const char sSendFree[] __asm__("s_09727368");
extern const char sCtrlRack[] __asm__("s_097273b4");
extern const char sAliveSetEvent[] __asm__("s_097273c0");
extern const char sAliveSetEventCall[] __asm__("s_097273d0");
extern const char sAliveModeSet[] __asm__("s_0972741c");
extern const char sAliveModeReset[] __asm__("s_0972742c");
extern const char sReadParse[] __asm__("s_09727440");
extern const char sReadNoService[] __asm__("s_09727484");
extern const char sAliveGetState[] __asm__("s_097274c0");
extern const char sAliveEvent[] __asm__("s_097274d0");
extern const char sStartScp[] __asm__("s_097274dc");
extern const char sError[] __asm__("s_097274e8");
extern const char sSac[] __asm__("d_097274f0");
extern const char sSacEvent[] __asm__("s_097274f4");
extern const char sAnyService[] __asm__("d_09727530");
extern const char sReadSend[] __asm__("s_09727534");
extern const char sReadNoListener[] __asm__("s_09727574");
extern const char sReadFree[] __asm__("s_097275cc");
extern const char sEventAnswer[] __asm__("s_0972760c");
extern const char sEventInvalid[] __asm__("s_09727660");
extern const char sEventReadFailed[] __asm__("s_097276a0");
extern const char sEventRetryOpen[] __asm__("s_097276d8");
extern const char sEventOpenFailed[] __asm__("s_09727724");
extern const char sEventOpenFailedFor[] __asm__("s_0972774c");
extern const char sEventNotSent[] __asm__("s_09727788");
extern const char sEventTried[] __asm__("s_097277c0");
extern const char sEventRetryReset[] __asm__("s_097277fc");
extern const char sEventResetFailed[] __asm__("s_0972784c");
extern const char sEventResetFailedFor[] __asm__("s_09727878");
extern const char sEventRegister[] __asm__("s_097278b4");
extern const char sDeinitParser[] __asm__("s_097278e8");

Ctemicscpapi::Ctemicscpapi(const char *threadName)
    : CtemicscpEventHandler(threadName), m_callId(1), m_20(0), m_registered(0), m_threadName(0), m_listeners(0),
      m_mutex(1, 0), m_listenerMutex(1, 0), m_parser(0), m_stack(0), m_checkCallId(1), m_connectionType(0),
      m_proxy(0), m_openError(0), m_retries(0), m_state(3), m_aliveCycle(10000)
{
    CHBTrace trace(&traceTemicscpapi);
    if (GCFParse_Init(&m_parser) != 0)
        trace.error(sInitParser);
    if (threadName == 0)
        hbAssertFailed(88, sTemicFile);
    else
        m_threadName = new CHBString(threadName);
}

unsigned Ctemicscpapi::nextCallId()
{
    return m_callId++;
}

int Ctemicscpapi::addStackElement(Ctemicstackelement *element)
{
    int ret = 1;
    CHBTrace trace(&traceTemicscpapi);
    if (element == 0)
        trace.error(sAddNull);
    CtemicscpStackNode *node = (CtemicscpStackNode *)hbMalloc(sizeof(CtemicscpStackNode));
    if (node == 0) {
        ret = 0;
        trace.error(sAddNoMemory);
    } else {
        node->element = element;
        node->next = m_stack;
        m_stack = node;
    }
    return ret;
}

const char *Ctemicscpapi::connectionType()
{
    CHBTrace trace(&traceTemicscpapi);
    if (m_connectionType == 0) {
        trace.error(sNoConnectionInfo);
        return sDefaultConnection;
    }
    return m_connectionType->c_str();
}

void Ctemicscpapi::init()
{
    CHBTrace trace(&traceTemicscpapi);
    m_name = name();
    if (m_threadName != 0) {
        CHBString service(*m_threadName);
        service += sRuleSuffix;
        if (m_proxy == 0) {
            m_proxy = getSacProxy(service.c_str());
            if (m_proxy != 0)
                m_proxy->addListener(0xc0000000, this);
        }
        if (m_proxy != 0)
            m_proxy->open(this, CHBString(connectionType()));
    }
    if (m_proxy == 0)
        trace.error(sProxyNull);
}

void Ctemicscpapi::addListener(CtemicscpapiListener *listener)
{
    int found = 0;
    CHBTrace trace(&traceTemicscpapi);
    CtemicscpListenerNode *node = m_listeners;
    if (listener == 0) {
        trace.error(sListenerNull);
        return;
    }
    m_listenerMutex.lock(-1);
    while ((node != 0 && !found) != 0) {
        if (listener == node->listener)
            found = 1;
        node = node->next;
    }
    if (!found) {
        CtemicscpListenerNode *add = (CtemicscpListenerNode *)hbMalloc(sizeof(CtemicscpListenerNode));
        if (add == 0) {
            trace.error(sListenerNoMemory);
        } else {
            add->listener = listener;
            add->next = m_listeners;
            m_listeners = add;
        }
    }
    m_listenerMutex.unlock();
}

void Ctemicscpapi::removeListener(CtemicscpapiListener *listener)
{
    CtemicscpListenerNode *prev = 0;
    int done = 0;
    CHBTrace trace(&traceTemicscpapi);
    m_listenerMutex.lock(-1);
    CtemicscpListenerNode *node = m_listeners;
    while ((node != 0 && !done) != 0) {
        if (listener == node->listener) {
            if (node == m_listeners) {
                m_listeners = node->next;
                hbFree(node);
            } else {
                if (prev != 0)
                    prev->next = node->next;
                hbFree(node);
            }
            done = 1;
        } else {
            prev = node;
            node = node->next;
        }
    }
    m_listenerMutex.unlock();
}

int Ctemicscpapi::parseGCFMessage(const char *msg, GCFStruct **gcf)
{
    int ret;
    CHBTrace trace(&traceTemicscpapi);
    m_mutex.lock(-1);
    if (m_parser != 0) {
        ret = GCFParse_Parse(m_parser, msg, gcf);
        if (ret != 0)
            trace.error(sParseFailed, msg);
    } else {
        trace.error(sParseNoParser);
        ret = 6;
    }
    m_mutex.unlock();
    return ret;
}

int Ctemicscpapi::freeGCFStruct(GCFStruct *gcf)
{
    int ret;
    CHBTrace trace(&traceTemicscpapi);
    m_mutex.lock(-1);
    if (m_parser != 0) {
        ret = GCFParse_FreeGCFStruct(m_parser, gcf);
        if (ret != 0)
            trace.error(sFreeFailed);
    } else {
        trace.error(sFreeNoParser);
        ret = 6;
    }
    m_mutex.unlock();
    return ret;
}

void Ctemicscpapi::setCheckCallId(int check)
{
    CHBTrace trace(&traceTemicscpapi);
    m_checkCallId = check;
}

int Ctemicscpapi::compareGCFAddr(GCFAddr *a, GCFAddr *b)
{
    int equal = 0;
    CHBTrace trace(&traceTemicscpapi);
    if (a == 0 && b == 0) {
        equal = 1;
    } else {
        while ((a != 0 && b != 0) != 0) {
            if (StarRec_PAL_strcmp(a->name, b->name) == 0) {
                a = a->sub;
                equal = 1;
                b = b->sub;
            } else {
                equal = 0;
                a = 0;
            }
        }
    }
    return equal;
}

int Ctemicscpapi::compareGCFStructWithoutCallID(GCFStruct *a, GCFStruct *b)
{
    int equal = 0;
    CHBTrace trace(&traceTemicscpapi);
    int noA = a == 0;
    int noB = b == 0;
    if (noA | noB)
        trace.error(sCompareParam);
    else if (a->type == b->type && a->ctrl == b->ctrl && compareGCFAddr(a->dest, b->dest) == 1 &&
             compareGCFAddr(a->src, b->src) == 1)
        equal = 1;
    return equal;
}

int Ctemicscpapi::removeStackElement(GCFStruct *gcf, int checkCallId, Ctemicstackelement **element)
{
    int found = 0;
    CHBTrace trace(&traceTemicscpapi);
    CtemicscpStackNode *node = m_stack;
    CtemicscpStackNode *prev = 0;
    int noElement = element == 0;
    int noGcf = gcf == 0;
    if (noElement | noGcf) {
        trace.error(sRemoveParam);
    } else {
        *element = 0;
        while ((!found && node != 0) != 0 && m_stack != 0) {
            if (node->element != 0) {
                GCFStruct *stacked = node->element->gcfStruct();
                found = compareGCFStructWithoutCallID(gcf, stacked);
                if (found == 1) {
                    if (checkCallId == 1 && gcf->id != stacked->id) {
                        found = 0;
                    } else {
                        *element = node->element;
                        if (prev == 0)
                            m_stack = m_stack->next;
                        else
                            prev->next = node->next;
                        hbFree(node);
                    }
                }
            }
            if (!found) {
                prev = node;
                node = node->next;
            }
        }
    }
    return found;
}

int Ctemicscpapi::checkIncomingElementOnStack(GCFStruct *gcf, CtemicscpCallback *callback)
{
    int ret = 0;
    CHBTrace trace(&traceTemicscpapi);
    Ctemicstackelement *element = 0;
    if (gcf == 0)
        return 0;
    if (gcf->type == 1) {
        if (m_checkCallId == 1)
            gcf->id = nextCallId();
        element = new Ctemicstackelement(callback);
        if (element == 0) {
            trace.error(sInNoMemory);
        } else if (element->setGCFStruct(gcf) == 0) {
            trace.error(sInNoResponse);
            if (element != 0)
                delete element;
        } else if (addStackElement(element) == 0) {
            trace.error(sInNoAdd);
            if (element != 0)
                delete element;
        }
    } else if (gcf->type == 2) {
        if (removeStackElement(gcf, 0, &element) == 0) {
            trace.warning(sInNoCall);
        } else if (element->gcfStruct() == 0) {
            gcf->id = 0;
            trace.error(sInNoGcf);
        } else {
            ret = 1;
            gcf->id = element->gcfStruct()->id;
        }
        if (element != 0)
            delete element;
    } else if (gcf->type != 3) {
        trace.warning(sInUnhandled);
    }
    return ret;
}

int Ctemicscpapi::checkOutgoingElementOnStack(GCFStruct *gcf, Ctemicstackelement **element)
{
    int ret = 0;
    CHBTrace trace(&traceTemicscpapi);
    int noGcf = gcf == 0;
    int noElement = element == 0;
    if (noGcf | noElement) {
        trace.error(sOutParam);
    } else {
        *element = 0;
        if (gcf->type == 2) {
            if (removeStackElement(gcf, m_checkCallId, element) == 0) {
                trace.warning(sOutNoCall);
            } else if ((*element)->gcfStruct() != 0) {
                ret = 1;
                gcf->id = (*element)->gcfStruct()->id;
            } else {
                trace.warning(sOutNoGcf);
            }
        } else if (gcf->type == 1) {
            *element = new Ctemicstackelement(0);
            if (*element == 0) {
                trace.error(sOutNoMemory);
            } else {
                if ((*element)->setGCFStruct(gcf) != 1) {
                    trace.error(sOutNoAdd);
                } else if (addStackElement(*element) != 1) {
                    trace.error(sOutNoAdd);
                    if (*element != 0)
                        delete *element;
                } else {
                    ret = 1;
                }
                *element = 0;
            }
        } else if (gcf->type == 3) {
            ret = 1;
        } else {
            trace.warning(sOutUnhandled);
        }
    }
    return ret;
}

GCFStruct *Ctemicscpapi::createGCFStruct(const char *src)
{
    CHBTrace trace(&traceTemicscpapi);
    GCFStruct *gcf = 0;
    if (m_name.length() == 0 || GCFStruct_Init((void **)&gcf) != 0 ||
        (gcf->type = 1, gcf->id = 0, GCFStruct_AddGCFAddr(&gcf->dest, m_name.c_str()) != 0) ||
        GCFStruct_AddGCFAddr(&gcf->src, src) != 0) {
        if (gcf != 0) {
            GCFStruct_FreeGCFStruct(gcf);
            gcf = 0;
        }
    }
    return gcf;
}

void Ctemicscpapi::setConnectionType(const char *type)
{
    CHBTrace trace(&traceTemicscpapi);
    if (type != 0) {
        if (m_connectionType != 0)
            delete m_connectionType;
        m_connectionType = new CHBString(type);
    }
}

void Ctemicscpapi::executeSSSCall(const CHBString &cmd, int flags)
{
    CHBTrace trace(&traceTemicscpapi);
    if (m_proxy != 0)
        m_proxy->write(this, cmd, flags);
    else
        trace.warning(sWriteError, cmd.c_str());
}

void Ctemicscpapi::close()
{
    CHBTrace trace(&traceTemicscpapi);
    CHBString cmd(sCtrlUrgs);
    cmd += sSpace;
    cmd += m_name;
    cmd += sSemicolon;
    executeSSSCall(cmd, 0);
    m_registered = 0;
    if (m_proxy != 0) {
        m_proxy->removeListener(this);
        releaseSacProxy(m_proxy);
        m_proxy = 0;
    }
}

int Ctemicscpapi::start()
{
    int ret = 1;
    CHBTrace trace(&traceTemicscpapi);
    if (m_proxy == 0) {
        ret = 0;
    } else {
        char **ctrl = ctrlStrings();
        if (name() != 0) {
            CHBString cmd(sCtrlUrgs);
            cmd += sSpace;
            cmd += name();
            cmd += sSemicolon;
            executeSSSCall(cmd, 0);
        }
        if (ctrl != 0) {
            while (*ctrl != 0) {
                if (ctrl[1] == 0) {
                    CHBString cmd(sCtrlRega);
                    cmd += sSpace;
                    cmd += name();
                    cmd += sSpace;
                    cmd += sAddr;
                    cmd += name();
                    cmd += sSemicolon;
                    executeSSSCall(cmd, 0);
                }
                CHBString cmd(*ctrl++);
                executeSSSCall(cmd, 0);
            }
        }
    }
    return ret;
}

int Ctemicscpapi::send(GCFStruct *gcf, CtemicscpCallback *callback)
{
    int ret = 1;
    CHBTrace trace(&traceTemicscpapi);
    char *msg = 0;
    m_mutex.lock(-1);
    checkIncomingElementOnStack(gcf, callback);
    if (GCFCreator_Create(gcf, &msg) != 0) {
        trace.error(sSendBuild);
        trace.error(sSendIgnored);
    } else {
        if (m_proxy != 0 && m_registered == 1) {
            trace.info(sSendWrite, msg);
            executeSSSCall(CHBString(msg), 1);
        } else {
            trace.error(sSendNoProxy, msg);
            ret = 0;
        }
        if (GCFCreator_FreeGCFMsg(msg) != 0) {
            trace.error(sSendFree, msg);
            ret = 0;
        }
    }
    m_mutex.unlock();
    return ret;
}

void Ctemicscpapi::registered()
{
}

void Ctemicscpapi::ctrlRegister(const CHBString &msg, GCFStruct *gcf)
{
}

void Ctemicscpapi::ctrlReset(const CHBString &msg, GCFStruct *gcf)
{
    CHBString cmd(sCtrlRack);
    if (m_name.length() != 0) {
        cmd += sSpace;
        cmd += m_name.c_str();
        cmd += sSemicolon;
        executeSSSCall(cmd, 1);
    }
}

void Ctemicscpapi::ctrlUnregister(const CHBString &msg, GCFStruct *gcf)
{
}

void Ctemicscpapi::setAliveEvent(int set)
{
    if (m_name.length() != 0) {
        unsigned len = hbStrlen(sAliveSetEvent);
        len += hbStrlen(sAliveSetEventCall);
        len += hbStrlen(m_name.c_str()) * 2;
        const char *mode;
        if (set == 1) {
            len += hbStrlen(sAliveModeSet);
            mode = sAliveModeSet;
        } else {
            len += hbStrlen(sAliveModeReset);
            mode = sAliveModeReset;
        }
        if (m_aliveCycle > 999999999)
            m_aliveCycle = 999999999;
        if (nextCallId() > 999999999)
            m_callId = 1;
        char *buf = (char *)hbMalloc(len + 19);
        if (buf != 0) {
            sprintf(buf, sAliveSetEventCall, m_name.c_str(), nextCallId(), mode, m_aliveCycle, m_name.c_str());
            executeSSSCall(CHBString(buf), 1);
            hbFree(buf);
        }
    }
}

int Ctemicscpapi::executeSACReading(CHBString msg)
{
    CHBTrace trace(&traceTemicscpapi);
    Ctemicstackelement *element = 0;
    GCFStruct *gcf = 0;
    CtemicscpCallback *callback = 0;
    CtemicscpListenerNode *node;
    if (parseGCFMessage(msg.c_str(), &gcf) != 0) {
        trace.error(sReadParse, msg.c_str());
    } else {
        if (name() == 0) {
            trace.error(sReadNoService);
        } else if (gcf->type == 2 && StarRec_PAL_strcmp(name(), gcf->src->name) == 0 &&
                   (StarRec_PAL_strcmp(sAliveGetState, gcf->dest->name) == 0 ||
                    StarRec_PAL_strcmp(sAliveSetEvent, gcf->dest->name) == 0)) {
        } else if (gcf->type == 4 && StarRec_PAL_strcmp(sAliveEvent, gcf->name) == 0 &&
                   StarRec_PAL_strcmp(name(), gcf->src->name) == 0) {
        } else if (gcf->type == 4 && StarRec_PAL_strcmp(sStartScp, gcf->name) == 0 &&
                   StarRec_PAL_strcmp(name(), gcf->src->name) == 0) {
            m_registered = 1;
            setAliveEvent(1);
            registered();
            m_listenerMutex.lock(-1);
            for (node = m_listeners; node != 0; node = node->next)
                node->listener->connected(this);
            m_listenerMutex.unlock();
        } else if (gcf->type == 4 && StarRec_PAL_strcmp(sError, gcf->name) == 0 &&
                   StarRec_PAL_strcmp(sSac, gcf->src->name) == 0) {
            trace.warning(sSacEvent, msg.c_str());
        } else if (gcf->type == 5 &&
                   (StarRec_PAL_strcmp(name(), gcf->name) == 0 || StarRec_PAL_strcmp(sAnyService, gcf->name) == 0)) {
            if (gcf->ctrl == 10) {
            } else if (gcf->ctrl == 11) {
            } else if (gcf->ctrl == 12) {
                m_listenerMutex.lock(-1);
                for (node = m_listeners; node != 0; node = node->next)
                    node->listener->disconnected(this);
                m_listenerMutex.unlock();
                ctrlReset(msg, gcf);
            } else if (gcf->ctrl == 16) {
                ctrlRegister(msg, gcf);
            } else if (gcf->ctrl == 8) {
                ctrlUnregister(msg, gcf);
            }
        } else {
            trace.info(sReadSend, msg.c_str(), name());
            node = m_listeners;
            m_mutex.lock(-1);
            checkOutgoingElementOnStack(gcf, &element);
            m_mutex.unlock();
            if (element != 0)
                callback = element->callback();
            m_listenerMutex.lock(-1);
            for (; node != 0; node = node->next)
                mapGCFMessageToApi(node->listener, msg, gcf, callback);
            m_listenerMutex.unlock();
            if (m_listeners == 0)
                trace.warning(sReadNoListener);
        }
        if (element != 0)
            delete element;
        if (gcf != 0 && freeGCFStruct(gcf) != 0)
            trace.error(sReadFree);
    }
    return 1;
}

void Ctemicscpapi::processEvent(CtemicscpEvent *event)
{
    CHBTrace trace(&traceTemicscpapi);
    CHBString answer;
    int ret = 0;
    int opening = 2;
    switch (event->id) {
    case 0xc0000000:
        if (m_proxy != 0) {
            int code = m_proxy->m_answerCode;
            answer = m_proxy->m_answer;
            trace.info(sEventAnswer, answer.c_str());
            if (code != 2)
                trace.warning(sEventInvalid);
            int read = executeSACReading(answer);
            if (read != 1)
                trace.error(sEventReadFailed);
        }
        break;
    case 0x80000000:
        if (m_proxy != 0) {
            int state = m_proxy->m_openState;
            ret = m_proxy->openRetry();
            if (state != opening) {
                m_state = opening;
                trace.warning(sEventRetryOpen);
                hbSleep(100);
                m_proxy->open(this, CHBString(connectionType()));
            } else if (ret != 0) {
                m_state = state;
                if (m_retries == 0) {
                    if (m_name.length() == 0)
                        trace.error(sEventOpenFailed);
                    else
                        trace.error(sEventOpenFailedFor, m_name.c_str());
                }
                hbSleep(100);
                m_retries++;
                m_proxy->open(this, CHBString(connectionType()));
            } else {
                m_retries = 0;
                m_state = 1;
            }
        }
        break;
    case 0x80000001:
        if (m_proxy != 0) {
            m_openError = m_proxy->commandPending();
            if (m_openError != 0) {
                CHBString cmd(m_proxy->command());
                int resend = m_proxy->resend();
                trace.warning(sEventNotSent, cmd.c_str());
                if (m_retries > 50) {
                    trace.error(sEventTried, m_retries);
                } else {
                    if (m_state == 3) {
                        m_state = 2;
                        m_proxy->open(this, CHBString(connectionType()));
                    } else if (m_state == 1) {
                        m_state = 0;
                        m_proxy->reset(this);
                    }
                    hbSleep(100);
                    if (resend == 1)
                        executeSSSCall(cmd, 1);
                }
            } else {
                m_retries = 0;
            }
        }
        break;
    case 0x80000002:
        if (m_proxy != 0) {
            int state = m_proxy->m_openState;
            ret = m_proxy->openRetry();
            if (state != 2) {
                m_state = 0;
                hbSleep(100);
                trace.warning(sEventRetryReset);
                m_proxy->reset(this);
            } else if (ret != 0) {
                m_state = 0;
                if (m_retries == 0) {
                    if (m_name.length() == 0)
                        trace.error(sEventResetFailed);
                    else
                        trace.error(sEventResetFailedFor, m_name.c_str());
                }
                hbSleep(100);
                m_retries++;
                m_proxy->reset(this);
            } else {
                m_retries = 0;
                m_state = 1;
                if (start() != 1)
                    trace.error(sEventRegister);
            }
        }
        break;
    }
}


void Ctemicscpapi::setPriority(unsigned priority)
{
    m_aliveCycle = priority;
    if (m_registered == 1) {
        setAliveEvent(0);
        setAliveEvent(1);
    }
}

Ctemicscpapi::~Ctemicscpapi()
{
    CHBTrace trace(&traceTemicscpapi);
    m_listenerMutex.lock(-1);
    while (m_listeners != 0) {
        CtemicscpListenerNode *node = m_listeners;
        m_listeners = node->next;
        hbFree(node);
    }
    m_listenerMutex.unlock();
    m_mutex.lock(-1);
    if (GCFParse_DeInit(&m_parser) != 0)
        trace.error(sDeinitParser);
    setAliveEvent(0);
    if (m_proxy != 0) {
        m_proxy->removeListener(this);
        releaseSacProxy(m_proxy);
        m_proxy = 0;
    }
    while (m_stack != 0) {
        CtemicscpStackNode *node = m_stack;
        m_stack = node->next;
        if (node->element != 0)
            delete node->element;
        hbFree(node);
    }
    if (m_threadName != 0)
        delete m_threadName;
    if (m_connectionType != 0)
        delete m_connectionType;
    m_mutex.unlock();
}
