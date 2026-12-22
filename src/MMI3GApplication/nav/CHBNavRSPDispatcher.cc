/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceDispatch __asm__("d_09d11270");
extern const char s_0986c2d8[];

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct SNavMessage {
    int m_size;
    int m_id;
};

class CNavMessageQueue {
public:
    int open() __asm__("FUN_08e460b8");
    SNavMessage *receive(int *size, int flags) __asm__("FUN_08e463a0");
    int close() __asm__("FUN_08e462fc");
};

class CNavMessageHandler {
public:
    virtual void handler0();
    virtual void handler1();
    virtual void handle();
};

class CNavMessageIdList {
public:
    int count() const { return m_count; }
    int &at(int index) __asm__("FUN_08073230");

private:
    int m_count;
    int m_4[3];
};

class CNavMessageHandlerList {
public:
    CNavMessageHandler *&at(int index) __asm__("FUN_0805f3e4");

private:
    int m_0[4];
};

class CHBNavRSPDispatcher {
public:
    void dispatch() __asm__("FUN_08e478bc");

private:
    int m_0[4];
    CNavMessageQueue *m_queue;
    CNavMessageIdList m_ids;
    CNavMessageHandlerList m_handlers;
};

void CHBNavRSPDispatcher::dispatch()
{
    CHBTrace trace(&traceDispatch);
    int size = 0;
    if (m_queue->open()) {
        SNavMessage *message = m_queue->receive(&size, 0);
        if (message) {
            int id = message->m_id;
            int count = m_ids.count();
            for (int i = 0; i < count; i++) {
                if (id == m_ids.at(i)) {
                    CNavMessageHandler *handler = m_handlers.at(i);
                    if (!handler)
                        hbAssertFailed(217, s_0986c2d8);
                    else
                        handler->handle();
                }
            }
        }
        m_queue->close();
    }
}
