/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

struct CSecureConnectionQuestion {
    int m_0[5];
    int m_window;
};

CHBString messageText(const void *text) __asm__("FUN_083a89e8");

class CBrowserMutex {
public:
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");

private:
    int m_0;
};

class CBrowserLock {
public:
    CBrowserLock(CBrowserMutex *mutex) : m_mutex(mutex) { m_mutex->lock(); }
    ~CBrowserLock() { m_mutex->unlock(); }

private:
    CBrowserMutex *m_mutex;
};

class CBrowserWindow {
public:
    void askWhenLeavingSecureConnection(const CHBString &text) __asm__("FUN_083aadd8");
};

class CBrowserEventListener {
public:
    void askWhenLeavingSecureConnection(const CSecureConnectionQuestion *question) __asm__("FUN_083a8e14");
    CBrowserWindow *findWindow(int id) __asm__("FUN_083a8d6c");

private:
    int m_0[4];
    CBrowserMutex m_mutex;
};

extern const CHBTraceInfo traceBrowserEvents __asm__("d_09cd990c");
extern const char textAsk[] __asm__("s_094eb6f8");
extern const char textNoWindow[] __asm__("s_094eb71c");
extern const char textNoHandle[] __asm__("s_094eb750");

void CBrowserEventListener::askWhenLeavingSecureConnection(const CSecureConnectionQuestion *question)
{
    CBrowserLock lock(&m_mutex);
    const void *message = &question->m_window;
    CHBTrace trace(&traceBrowserEvents);
    if (question->m_window) {
        if (CBrowserWindow *window = findWindow(question->m_window)) {
            trace.info(textAsk);
            window->askWhenLeavingSecureConnection(messageText(message));
        } else {
            trace.warning(textNoWindow);
        }
    } else {
        trace.warning(textNoHandle);
    }
}
