/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceDump __asm__("d_09d77474");
extern const CHBTraceInfo traceEnqueue __asm__("d_09d77480");
extern const char msgPosition[] __asm__("s_09940680");
extern const char msgAdd[] __asm__("s_099412c4");
extern const char msgAgain[] __asm__("s_099412e4");

class CSGExternalMediaPlayerEventList {
public:
    int count() const { return m_count; }
    int &operator[](int i) __asm__("FUN_0806baf8");
    int indexOf(const int &ev) const __asm__("FUN_08073e94");
    void append(const int &ev) __asm__("FUN_0806bec8");

private:
    int m_count;
    int m_data[3];
};

class CSGExternalMediaPlayerDevCtrl {
public:
    void dumpQueue() __asm__("FUN_08f90ff4");
    void enqueue(int ev) __asm__("FUN_08f920ec");
    const char *eventName(int ev) __asm__("FUN_08f90010");

private:
    char m_0[0x1b8];
    CSGExternalMediaPlayerEventList m_queue;
};

void CSGExternalMediaPlayerDevCtrl::dumpQueue()
{
    CHBTrace trace(&traceDump);
    for (int i = 0; i < m_queue.count(); i++)
        trace.info(msgPosition, i, eventName(m_queue[i]));
}

void CSGExternalMediaPlayerDevCtrl::enqueue(int ev)
{
    CHBTrace trace(&traceEnqueue);
    if (m_queue.indexOf(ev) == -1) {
        trace.info(msgAdd, eventName(ev));
        m_queue.append(ev);
        dumpQueue();
    } else {
        trace.info(msgAgain, eventName(ev));
    }
}
