/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBFunctionEventC1Ei=0x0809a864 _ZN16CHBFunctionEventD1Ev=0x0809a928 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN10MOSTHeaderC1Eiiiiit=0x0808d18c _ZN10MOSTHeaderD1Ev=0x0808d21c _ZN11MOSTMessageC1ERK10MOSTHeaderRK16CHBMessageStreamii=0x0808cd48 _ZN11MOSTMessageD1Ev=0x0808cdc0 _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN8CHBTimerD1Ev=0x08094ab4 _ZdlPv=0x0807e414 */
#include "CHBFunctionPropSingle.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sCHBFunctionPropMotherArrayCpp[] __asm__("s_093d80a8");
extern const char sWindowDestroyed[] __asm__("s_093d811c");
extern const char sSendStatusAfterGet[] __asm__("s_093d8148");
extern const CHBTraceInfo traceDestroyWindow __asm__("d_09a6b918");
extern const CHBTraceInfo traceGetWindow __asm__("d_09a6b90c");
extern const unsigned char opTypeGet __asm__("d_093d80a4");

enum { EVENT_WINDOW_DESTROYED = 25 };

struct CHBArrayWindowRequest {
    unsigned short m_windowId;
    int m_client;
};

struct CHBArrayWindowEntry {
    int m_key;
    CHBArrayWindowRequest *m_request;
};

class CHBArrayWindowMap {
public:
    int find(const unsigned short &windowId) const __asm__("FUN_0809728c");
    CHBArrayWindowEntry &at(int index) __asm__("FUN_08096c14");

private:
    int m_data[7];
};

class CHBWindowIdList {
public:
    void insert(int index, int count, const unsigned short *ids) __asm__("FUN_08064668");

private:
    int m_data[4];
};

class CHBTimer {
public:
    ~CHBTimer();

    int isRunning() const { return m_id != 0; }

    void stop() __asm__("FUN_08094a38");

private:
    int m_data[3];
    int m_id;
};

struct CHBWindowTimer {
    CHBArrayWindowRequest *m_window;
    CHBTimer m_timer;
};

class CHBWindowTimerList {
public:
    int count() const { return m_count; }

    CHBWindowTimer *&at(int index) __asm__("FUN_08096b1c");
    void remove(int first, int last) __asm__("FUN_08096c60");

private:
    int m_count;
    int m_data[3];
};

class CHBDestroyWindowMethod {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void sendResult(int receiver, int sender);
    virtual void sendError(int receiver, int sender, int code, const CHBMessageStream &info);
};

class CHBCreateWindowMethod {
public:
    void windowDestroyed() __asm__("FUN_08098b40");
};

class CHBWindowFunctionBlock {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual CHBDestroyWindowMethod *destroyWindowMethod();
    virtual CHBCreateWindowMethod *createWindowMethod();

    unsigned short address() const { return m_fblockId << 8 | m_instanceId; }

    unsigned char m_fblockId;
    unsigned char m_instanceId;
};

class CHBFunctionPropMotherArray {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual int hasClients();
    virtual CHBWindowFunctionBlock *block();
    virtual unsigned short functionId();
    virtual void vf1c();
    virtual void vf20();
    virtual void sendOpTypeError(int opType, int receiver);
    virtual void setPendingError(int code);
    virtual void setPendingErrorInfo(CHBMessageStream *info);
    virtual int isReadable();
    virtual int canSendStatus();
    virtual int isAsynchronous();
    virtual int hasPriority();
    virtual int readPosition(CHBMessageStream *stream, unsigned short *tag);
    virtual void vf44();
    virtual void errorSent();
    virtual void notifyClients(CHBFunctionEvent *event);
    virtual int priority();
    virtual int retries();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void sendWindowStatus(CHBArrayWindowRequest *window, unsigned short tag, unsigned char count);

    CHBArrayWindowRequest *findWindow(unsigned short windowId) __asm__("FUN_080972d0");
    void removeWindow(unsigned short windowId) __asm__("FUN_08097a50");
    void destroyWindow(int receiver, int sender, unsigned short windowId) __asm__("FUN_08097bc4");
    void sendWindowMessage(CHBArrayWindowRequest *window, CHBMessageStream *stream, int opType) __asm__("FUN_08097eec");
    void sendWindowError(int windowId, unsigned char code, CHBMessageStream info,
                         const int client) __asm__("FUN_0809803c");
    int getWindow(unsigned short windowId, CHBMessageStream *stream) __asm__("FUN_080981d0");

private:
    int m_4[3];
    CHBWindowIdList m_freeIds;
    CHBArrayWindowMap m_windows;
    CHBWindowTimerList m_timers;
};

void CHBFunctionPropMotherArray::destroyWindow(int receiver, int sender, unsigned short windowId)
{
    CHBTrace trace(&traceDestroyWindow);
    if (!block()) {
        hbAssertFailed(272, sCHBFunctionPropMotherArrayCpp);
    } else {
        int index = m_windows.find(windowId);
        if (index != -1) {
            CHBArrayWindowRequest *window = m_windows.at(index).m_request;
            removeWindow(windowId);
            for (int i = m_timers.count() - 1; i >= 0; i--) {
                CHBWindowTimer *timer = m_timers.at(i);
                if (timer && window == timer->m_window) {
                    if (timer->m_timer.isRunning())
                        timer->m_timer.stop();
                    m_timers.remove(i, i);
                    delete timer;
                }
            }
            delete window;
            m_freeIds.insert(0, 1, &windowId);
            CHBDestroyWindowMethod *method = block()->destroyWindowMethod();
            if (method) {
                method->sendResult(receiver, sender);
                trace.info(sWindowDestroyed, windowId);
            }
            if (block()->createWindowMethod())
                block()->createWindowMethod()->windowDestroyed();
            if (hasClients()) {
                CHBFunctionEvent event(EVENT_WINDOW_DESTROYED);
                event.m_device = block()->address();
                event.m_functionId = functionId();
                event.m_8 = -1;
                event.m_12 = -1;
                event.m_requestId = windowId;
                notifyClients(&event);
            }
        } else {
            CHBDestroyWindowMethod *method = block()->destroyWindowMethod();
            if (method) {
                method->sendError(receiver, sender, ERROR_FUNCTION_SPECIFIC, CHBMessageStream());
            }
        }
    }
}

void CHBFunctionPropMotherArray::sendWindowMessage(CHBArrayWindowRequest *window, CHBMessageStream *stream, int opType)
{
    if (!window || !block()) {
        hbAssertFailed(458, sCHBFunctionPropMotherArrayCpp);
        return;
    }
    int fblock = block()->m_fblockId;
    int instance = block()->m_instanceId;
    if (static_cast<unsigned>(stream->m_size) <= 0x7fff || priority()) {
        unsigned short length = stream->m_size;
        MOSTHeader header(static_cast<unsigned short>(window->m_client), fblock, instance, window->m_windowId, opType,
                          length);
        int messagePriority = 0;
        int messageRetries = 255;
        if (hasPriority()) {
            messagePriority = priority();
            messageRetries = retries();
        }
        CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, *stream, messagePriority, messageRetries));
        event->post(currentThread(), CHBQueueAddress(static_cast<unsigned>(window->m_client) >> 16, 0));
    }
}

void CHBFunctionPropMotherArray::sendWindowError(int windowId, unsigned char code, CHBMessageStream info,
                                                 const int client)
{
    if (!block()) {
        hbAssertFailed(414, sCHBFunctionPropMotherArrayCpp);
        return;
    }
    int fblock = block()->m_fblockId;
    int instance = block()->m_instanceId;
    CHBMessageStream stream;
    stream.write(&code, 1);
    int length = info.m_size;
    if (length > 0 && streamData(&info))
        stream.write(streamData(&info), length);
    unsigned short total = stream.m_size;
    MOSTHeader header(static_cast<unsigned short>(client), fblock, instance, windowId, OPTYPE_ERROR, total);
    int messagePriority = 0;
    if (hasPriority())
        messagePriority = 1;
    CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, stream, messagePriority, 255));
    event->post(currentThread(), CHBQueueAddress(static_cast<unsigned>(client) >> 16, 0));
    errorSent();
}

int CHBFunctionPropMotherArray::getWindow(unsigned short windowId, CHBMessageStream *stream)
{
    CHBTrace trace(&traceGetWindow);
    int result = 1;
    CHBArrayWindowRequest *window = findWindow(windowId);
    if (window) {
        unsigned short tag = 0;
        unsigned char count = 0;
        if (isReadable()) {
            if (stream->m_size != 3) {
                CHBMessageStream info;
                sendWindowError(windowId, ERROR_INVALID_LENGTH, info, window->m_client);
                return 1;
            }
            readPosition(stream, &tag);
            stream->read(&count, 1);
            if (canSendStatus()) {
                trace.info(sSendStatusAfterGet, windowId);
                sendWindowStatus(window, tag, count);
            }
        } else if (isAsynchronous()) {
            CHBMessageStream info;
            info.writeByte(opTypeGet);
            sendWindowError(windowId, ERROR_OPTYPE_NOT_AVAILABLE, info, window->m_client);
        } else {
            setPendingError(ERROR_FUNCTION_SPECIFIC);
            CHBMessageStream info;
            info.writeByte(opTypeGet);
            setPendingErrorInfo(&info);
            sendOpTypeError(OPTYPE_ERROR, window->m_client);
        }
    } else {
        result = 0;
    }
    return result;
}
