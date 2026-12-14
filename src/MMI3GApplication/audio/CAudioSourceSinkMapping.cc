/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo traceAudioSourceSinkMappingAll __asm__("d_09cd9568");
extern const char msgNoLogical[] __asm__("s_094e23d4");
extern const char msgNoSourceSink[] __asm__("s_094e242c");

struct ASMap {
    int logical;
    int source;
    int sink;
};

extern const ASMap g_asMap[243] __asm__("d_09a36b94");

bool asMapLogical(const int &source, const int &sink, int &logical) __asm__("FUN_08381d78");
bool asMapLogical(const int &source, const int &sink, int &logical)
{
    bool ok = false;
    CHBTrace trace(&traceAudioSourceSinkMappingAll);
    unsigned last = 242;
    unsigned i = 0;
    const ASMap *p = g_asMap;
    int more;
    do {
        const ASMap *e = p;
        i++;
        p++;
        if (e->source == source && e->sink == sink) {
            logical = e->logical;
            ok = true;
        }
        more = last >= i;
        more &= !ok;
    } while (more);
    if (!ok)
        trace.error(msgNoLogical, source, sink);
    return ok;
}

bool asMapSourceSink(const int &logical, int &source, int &sink) __asm__("FUN_08381e10");
bool asMapSourceSink(const int &logical, int &source, int &sink)
{
    bool ok = false;
    CHBTrace trace(&traceAudioSourceSinkMappingAll);
    unsigned last = 242;
    unsigned i = 0;
    const ASMap *p = g_asMap;
    int more;
    do {
        const ASMap *e = p;
        i++;
        p++;
        if (e->logical == logical) {
            source = e->source;
            sink = e->sink;
            ok = true;
        }
        more = last >= i;
        more &= !ok;
    } while (more);
    if (!ok)
        trace.error(msgNoSourceSink, logical);
    return ok;
}

bool asMapGet(const unsigned &index, int &logical, int &source, int &sink) __asm__("FUN_08381ea0");
bool asMapGet(const unsigned &index, int &logical, int &source, int &sink)
{
    bool ok = false;
    CHBTrace trace(&traceAudioSourceSinkMappingAll);
    if (index <= 0xf2) {
        const ASMap &e = g_asMap[index];
        logical = e.logical;
        source = e.source;
        sink = e.sink;
        ok = true;
    }
    return ok;
}
