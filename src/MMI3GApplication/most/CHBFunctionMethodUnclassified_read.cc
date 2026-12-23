/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 */
#pragma interface
#include "CHBFunctionMethod.h"

enum {
    SUPPORTS_STARTRESULT = 4,
    SUPPORTS_STARTRESULTACK = 64,
    SUPPORTS_ABORTACK = 128
};

enum {
    OPTYPE_STARTRESULTACK = 6,
    OPTYPE_ABORTACK = 7
};

enum {
    EVENT_ABORT = 7,
    EVENT_STARTRESULT = 8,
    EVENT_STARTRESULTACK = 9,
    EVENT_ABORTACK = 10
};

enum { ERROR_NOT_PROCESSED = 65 };

extern const CHBTraceInfo traceStartResultAck __asm__("d_09d8365c");
extern const CHBTraceInfo traceAbortAck __asm__("d_09d83650");
extern const char sCouldnTReadSenderhandle[] __asm__("s_099efb58");
extern const char sSessionCouldNotBeCreated[] __asm__("s_099efb74");
extern const char sSessionNotFoundWithinTheMap[] __asm__("s_099efb34");

class CHBFunctionMethodUnclassified : public CHBFunctionMethod {
public:
    virtual void readSTARTRESULTMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_0924028c");
    virtual void readABORTMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_09240010");
    virtual void readSTARTRESULTACKMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_092400a0");
    virtual void readABORTACKMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_09240340");
};

static inline unsigned long long sessionId(unsigned short sender, int receiver)
{
    return (unsigned long long)receiver << 32 | sender;
}

static inline int clientCount(const CHBHandlerList &clients)
{
    return clients.m_count;
}

void CHBFunctionMethodUnclassified::readABORTMessage(CHBMessageStream *stream, int receiver)
{
    if (supports(SUPPORTS_GET)) {
        stream->m_position = 0;
        if (isCompletelyRead(stream))
            notifySession(EVENT_ABORT, receiver, -1LL);
        else
            sendLengthError(receiver);
    } else {
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_GET, receiver);
    }
}

void CHBFunctionMethodUnclassified::readSTARTRESULTMessage(CHBMessageStream *stream, int receiver)
{
    if (supports(SUPPORTS_STARTRESULT)) {
        if (!clientCount(m_clients))
            sendError(ERROR_NOT_PROCESSED, CHBMessageStream(), receiver);
        else if (isCompletelyRead(stream))
            notifySession(EVENT_STARTRESULT, receiver, -1LL);
        else
            sendLengthError(receiver);
    } else {
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_SETGET, receiver, stream);
    }
}

void CHBFunctionMethodUnclassified::readSTARTRESULTACKMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceStartResultAck);
    if (supports(SUPPORTS_STARTRESULTACK)) {
        CHBParaTag sender(0);
        int isRead = sender.read(stream, 0);
        unsigned short handle = sender.currentValue();
        if (isRead && isCompletelyRead(stream)) {
            unsigned long long id = sessionId(handle, receiver);
            if (createSession(id)) {
                if (!clientCount(m_clients)) {
                    setSessionErrorCode(id, ERROR_NOT_PROCESSED);
                    finishSession(id);
                } else {
                    notifySession(EVENT_STARTRESULTACK, receiver, id);
                }
            } else {
                trace.warning(sSessionCouldNotBeCreated);
            }
        } else {
            sendLengthError(receiver);
        }
    } else {
        CHBParaTag sender(0);
        if (!sender.read(stream, 0)) {
            trace.error(sCouldnTReadSenderhandle);
            return;
        }
        unsigned long long id = sessionId(sender.currentValue(), receiver);
        if (createSession(id)) {
            setSessionErrorCode(id, ERROR_OPTYPE_NOT_AVAILABLE);
            CHBMessageStream info;
            info.writeByte(OPTYPE_STARTRESULTACK);
            setSessionErrorInfo(id, info);
            sendSessionError(id);
            removeSession(id);
        }
    }
}

void CHBFunctionMethodUnclassified::readABORTACKMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceAbortAck);
    if (supports(SUPPORTS_ABORTACK)) {
        CHBParaTag sender(0);
        int isRead = sender.read(stream, 0);
        unsigned short handle = sender.currentValue();
        if (isRead && isCompletelyRead(stream)) {
            unsigned long long id = sessionId(handle, receiver);
            if (m_sessions.indexOf(id) != -1)
                notifySession(EVENT_ABORTACK, receiver, id);
            else
                trace.warning(sSessionNotFoundWithinTheMap);
        } else {
            sendLengthError(receiver);
        }
    } else {
        CHBParaTag sender(0);
        if (!sender.read(stream, 0)) {
            trace.error(sCouldnTReadSenderhandle);
            return;
        }
        unsigned long long id = sessionId(sender.currentValue(), receiver);
        if (createSession(id)) {
            setSessionErrorCode(id, ERROR_OPTYPE_NOT_AVAILABLE);
            CHBMessageStream info;
            unsigned char opType = OPTYPE_ABORTACK;
            info.writeByte(opType);
            setSessionErrorInfo(id, info);
            sendSessionError(id);
            removeSession(id);
        }
    }
}
