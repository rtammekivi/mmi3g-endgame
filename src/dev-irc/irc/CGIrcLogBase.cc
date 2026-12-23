/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN12CGIrcLogBaseC2Etih=0x08061dbc _ZN20CGIrcLogListenerListC1Ev=0x08061d9c _ZTV12CGIrcLogBase=0x08071994 */
extern const char ircSourceFile[] __asm__("s_08070534");

#include "GIrcLogs.h"

int CGIrcLogListenerList::indexOf(void *const &listener) const
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        while (--i != -1 && listener != m_data[i])
            ;
    }
    return i;
}

int CGIrcLogBase::hasListener(CGIrcLogListener *listener) const
{
    int i = -1;
    if (listener)
        i = m_listeners.indexOf(listener);
    return i != -1;
}

CGIrcLogBase::CGIrcLogBase(unsigned short type, int id, unsigned char flags) : m_type(type), m_id(id), m_flags(flags) {}

void CGIrcLogBase::removeListener(CGIrcLogListener *listener)
{
    if (listener) {
        int i = m_listeners.indexOf(listener);
        if (i != -1)
            m_listeners.remove(i, i);
    }
}

void CGIrcLogBase::notify(const CGIrcLogEntry *e)
{
    for (int i = m_listeners.count() - 1; i >= 0; i--) {
        CGIrcLogListener *listener = (CGIrcLogListener *)m_listeners[i];
        if (listener) {
            if (ircTraceLevel > 9)
                ircTrace("Report new log entry %p to callback %p\n", e, listener);
            listener->logged(this, (CGIrcLogEntry *)e);
        }
    }
}

void CGIrcLogBase::addListener(CGIrcLogListener *listener)
{
    if (listener) {
        if (m_listeners.indexOf(listener) == -1)
            m_listeners.append(listener);
    }
}
