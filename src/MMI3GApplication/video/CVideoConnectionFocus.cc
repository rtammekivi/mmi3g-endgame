/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceVideoConnection __asm__("d_09cdbf9c");
extern const char msgErrorVideoFocus[] __asm__("s_09516848");
extern const char msgStopVideoFocus[] __asm__("s_09516878");
extern const char msgStartVideoFocus[] __asm__("s_095168a4");
const char *errorName(int code) __asm__("FUN_08429668");

struct CVideoFocusListener {
    void focusError(const unsigned char *src, const unsigned char *sink, int code) __asm__("FUN_0847bbec");
    void focusStop(const unsigned char *src, const unsigned char *sink) __asm__("FUN_0847bba8");
    void focusStart(const unsigned char *src, const unsigned char *sink) __asm__("FUN_0847bb20");
};

struct CVideoFocusEntry {
    int m_0;
    CVideoFocusListener *m_listener;
};

struct CVideoFocusList {
    int m_count;
    int m_capacity;
    CVideoFocusEntry *m_data;
    CVideoFocusEntry m_default;
    CVideoFocusEntry &at(int i) __asm__("FUN_08433a58");
};

class CVideoConnection {
public:
    void errorVideoFocus(int code) __asm__("FUN_08433b6c");
    void stopVideoFocus() __asm__("FUN_08433c24");
    void startVideoFocus() __asm__("FUN_08433cc4");

private:
    int m_0;
    unsigned char m_src;
    unsigned char m_sink;
    CVideoFocusList m_listeners;
};

void CVideoConnection::errorVideoFocus(int code)
{
    CHBTrace trace(&traceVideoConnection);
    trace.info(msgErrorVideoFocus, m_src, m_sink, errorName(code));
    for (int i = 0; i < m_listeners.m_count; i++) {
        if (m_listeners.at(i).m_listener)
            m_listeners.at(i).m_listener->focusError(&m_src, &m_sink, code);
    }
}

void CVideoConnection::stopVideoFocus()
{
    CHBTrace trace(&traceVideoConnection);
    trace.info(msgStopVideoFocus, m_src, m_sink);
    for (int i = 0; i < m_listeners.m_count; i++) {
        if (m_listeners.at(i).m_listener)
            m_listeners.at(i).m_listener->focusStop(&m_src, &m_sink);
    }
}

void CVideoConnection::startVideoFocus()
{
    CHBTrace trace(&traceVideoConnection);
    trace.info(msgStartVideoFocus, m_src, m_sink);
    for (int i = 0; i < m_listeners.m_count; i++) {
        if (m_listeners.at(i).m_listener)
            m_listeners.at(i).m_listener->focusStart(&m_src, &m_sink);
    }
}
