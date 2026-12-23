/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN11CScreenRectC1Ev=0x080bbd60 _ZN11CGTileEventC1EiPvP11IGHydraTile=0x09263778 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN6CGTile8nullTileE=0x09d838a0 _ZN6CGTileD1Ev=0x09262d08 _ZdlPv=0x0807e414 _ZN15CGLayerAccessorD1Ev=0x092644ec */
#include "CGCollector.h"

class CGTileEvent {
public:
    CGTileEvent(int type, void *receiver, IGHydraTile *tile);
    void post() __asm__("FUN_092631e8");

private:
    int m_type;
    void *m_receiver;
    IGHydraTile *m_tile;
};

enum { TileEvent_Release = 512 };

extern const CHBTraceInfo traceIsReleasable __asm__("d_09d83978");
extern const CHBTraceInfo traceReleaseExternal __asm__("d_09d83984");
extern const CHBTraceInfo traceRelease __asm__("d_09d83990");
extern const CHBTraceInfo traceDestroy __asm__("d_09d8399c");
extern const char s_CGTile_cpp[] __asm__("s_099f939c");
extern const char s_isOutdated[] __asm__("s_099f9368");
extern const char s_released[] __asm__("s_099f93a8");
extern const char s_releasedExternally[] __asm__("s_099f946c");
extern const char s_countDecreased[] __asm__("s_099f9338");
extern int tileCounts[4] __asm__("d_09a5f138");

unsigned atomic_sub_value(volatile unsigned *target, unsigned value) __asm__("FUN_0804aac8");

CGTile::~CGTile()
{
    CHBTrace trace(&traceDestroy);
    if (trace.isEnabled(8))
        trace.info(s_countDecreased, tileCounts[0] + tileCounts[1] + tileCounts[2] + tileCounts[3], tileCounts[0], tileCounts[1], tileCounts[2], tileCounts[3]);
}

int CGTile::isReleasable() const
{
    CHBTrace trace(&traceIsReleasable);
    if (m_source->isOutdated())
        trace.info(s_isOutdated, this, m_layer->description()->type(), m_layer->description()->id(), m_id, isValid(), m_references);
    return (m_references == 0 && m_source->isOutdated()) || m_layer->isDiscarded() || !isValid();
}

inline int CGTile::removeReference()
{
    return atomic_sub_value(&m_externalReferences, 1) != 1;
}

void CGTile::release()
{
    CHBTrace trace(&traceRelease);
    if (m_references == 0 && isValid())
        hbAssertFailed(227, s_CGTile_cpp);
    if (isValid() && --m_references == 0 && !removeReference()) {
        tileCounts[m_layer->description()->m_type]--;
        if (trace.isEnabled(8)) {
            trace.info(s_released, m_bounds.x(), m_bounds.y(), m_bounds.right(), m_bounds.bottom(), this, m_layer->description()->type(), m_layer->description()->id(), m_id,
                m_layer->description()->minScale(), m_layer->description()->maxScale(), m_source->isOutdated());
        }
        m_client->releaseTile(m_source);
        delete this;
    }
}

void CGTile::releaseExternal()
{
    CHBTrace trace(&traceReleaseExternal);
    if (isValid() && !removeReference()) {
        if (m_references || m_externalReferences)
            hbAssertFailed(260, s_CGTile_cpp);
        tileCounts[m_layer->description()->m_type]--;
        if (trace.isEnabled(8)) {
            trace.info(s_releasedExternally, m_bounds.x(), m_bounds.y(), m_bounds.right(), m_bounds.bottom(), this, m_layer->description()->type(), m_layer->description()->id(), m_id,
                m_layer->description()->minScale(), m_layer->description()->maxScale(), m_source->isOutdated());
        }
        CGTileEvent event(TileEvent_Release, m_collector, m_source);
        event.post();
        delete this;
    }
}
