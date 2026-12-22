/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10WndSessionC1ERK9CHBStringiii19CWndSessionCallback=0x083ab528 _ZN19CWndSessionCallbackC1ERKS_=0x0839ef20 _ZN19CWndSessionCallbackD1Ev=0x0839ef38 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "AllWindows.h"

extern const char s_addFailed[] __asm__("s_094ebff0");

void AllWindows::redraw(const int &id)
{
    CHBMutexGuard guard(&m_mutex);
    WndSession *window = find(id);
    if (window)
        window->redraw();
}

int AllWindows::hasWindow(int id)
{
    CHBMutexGuard guard(&m_mutex);
    WndSession *window = 0;
    int count = m_windows.count();
    for (int i = 0; i < count; i++) {
        window = m_windows.at(i);
        if (window && window->id() == id)
            return 1;
    }
    return 0;
}

void AllWindows::deleteAll()
{
    CHBMutexGuard guard(&m_mutex);
    while (m_windows.count() > 0) {
        WndSession *window = m_windows.first();
        if (window)
            window->destroy();
        m_windows.removeFirst();
    }
}

void AllWindows::addWindow(const CHBString &role, int width, int height, int cid, const CWndSessionCallback &callback)
{
    CHBMutexGuard guard(&m_mutex);
    WndSession *window = new WndSession(role, width, height, cid, callback);
    if (window)
        m_windows.add(window);
    else {
        CHBTrace trace(&traceAdd);
        trace.warning(s_addFailed);
    }
}
