/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGCollector.h"

extern const CHBTraceInfo traceDeleteTile __asm__("d_09d837f4");
extern const char s_collectors[] __asm__("s_099f7d1c");
extern const char s_deleteTile[] __asm__("s_099f7d30");

struct CGTileDeletion {
    int m_type;
    CGCollector *m_collector;
    IGHydraTile *m_tile;
};

struct CGTileDeletionEvent {
    enum { DeleteTile = 512 };

    int type() const { return m_deletion.m_type; }
    const CGTileDeletion &deletion() const { return m_deletion; }

    int m_header[5];
    CGTileDeletion m_deletion;
};

void CGCollector::handleTileDeletion(const CGTileDeletionEvent &event)
{
    CHBTrace trace(&traceDeleteTile);
    const CGTileDeletion &deletion = event.deletion();
    trace.info(s_collectors, this, deletion.m_collector);
    if (event.type() == CGTileDeletionEvent::DeleteTile) {
        CGCollector *collector = deletion.m_collector;
        if (collector == this) {
            trace.info(s_deleteTile);
            collector->m_client->releaseTile(deletion.m_tile);
        }
    }
}
