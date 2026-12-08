/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN9CHBStringD1Ev=0x08077774 _ZN9CPlaylistC1Ev=0x08774414 _ZN9CPlaylistD1Ev=0x08776d68 */
#include "CHBTrace.h"
#include "CPMediaSubCtrl.h"

extern const CHBTraceInfo traceAutoplayFlush __asm__("d_09cf8b68");

class CPIPodAutoplaySink {
public:
    virtual void deliver(int a, CPlaylistEntry &entry, CHBString &name, CPlaylist &list, int c);
};

struct CPIPodAutoplayFlush {
    void flush() __asm__("FUN_0878c620");

    char m_pad0[0x188];
    CPIPodAutoplaySink *m_sink;
};

void CPIPodAutoplayFlush::flush()
{
    CHBTrace trace(&traceAutoplayFlush);
    CPIPodAutoplaySink *sink = m_sink;
    m_sink = 0;
    if (sink) {
        CPlaylistEntry entry;
        CPlaylist list;
        CHBString name;
        entry.m_id = 0;
        sink->deliver(0, entry, name, list, -1);
    }
}
