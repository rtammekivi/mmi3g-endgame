/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN24CGSurfaceTextureIteratorD1Ev=0x09348b02 _ZN13CGSurfaceAreaC1ERKS_=0x08121ba0 _ZN13CGSurfaceAreaC1Ev=0x080bbd60 _ZN13CGSurfaceAreaC1ERK14CGSurfacePointS2_=0x080bc2a0 _ZN19CGSurfaceTextureJobC1Ei=0x093613dc _ZN20SGSurfaceTextureAreaC1ERK19SGSurfaceCoordinateS2_=0x092e54c8 _ZN25CGSurfaceTexturePrimitiveC1EP19CGSurfaceTextureJobjRK13CGSurfaceAreaRK20SGSurfaceTextureArea=0x09361258 _ZN7CHBListIP19CGSurfaceTextureJobE6insertEiiPKS1_=0x093606dc _ZN11CHBMapEntryIh7CHBListI13CGSurfaceAreaEEC1ERKhRKS2_=0x09360348 _ZN11CHBMapEntryIh7CHBListI13CGSurfaceAreaEEC1Ev=0x09360364 _ZN11CHBMapEntryIh7CHBListI13CGSurfaceAreaEED1Ev=0x09360244 _ZN7CHBListI11CHBMapEntryIhS_I13CGSurfaceAreaEEE6resizeEiRKS3_=0x09360c08 _ZN7CHBListI13CGSurfaceAreaE6insertEiiPKS0_=0x09325ae4 _ZN7CHBListI13CGSurfaceAreaED1Ev=0x09323aec _ZN7CHBListI13CGSurfaceAreaEC1Ev=0x09323540 _ZNK13CHBSortedListI11CHBMapEntryIh7CHBListI13CGSurfaceAreaEE17CHBCompareEntriesIS4_14CHBCompareKeysIhEEE4findERKS4_=0x093609c0 _ZNK7CHBListI11CHBMapEntryIhS_I13CGSurfaceAreaEEEixEi=0x092d6a2c */
#include "CGSurfaceTexManager.h"
#include "CGSurfaceTextureJob.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceGetTextures __asm__("d_09d8be74");
extern const CHBTraceInfo traceGetUpdatedAreas __asm__("d_09d8be44");
extern const char textArea[] __asm__("s_09a173ac");
extern const char textureManagerFile[] __asm__("s_09a17350");

template <> void CHBList<CGSurfaceArea>::insert(int index, int n, const CGSurfaceArea *values);

static inline CGSurfacePoint operator-(const CGSurfacePoint &a, const CGSurfacePoint &b)
{
    return CGSurfacePoint(a.x() - b.x(), a.y() - b.y());
}

void CGSurfaceTexManager::getTextures(const CGSurfaceArea &area, unsigned level, CGSurfaceTextureJobList &jobs)
{
    CHBTrace trace(&traceGetTextures);
    trace.info(textArea, area.m_corner.x(), area.m_corner.y(), area.right(), area.bottom(), level);
    CGSurfaceTextureIterator textures = m_textures->textures(WithTexture);
    CGSurfaceTextureJob *job = 0;
    while (textures.next()) {
        CGSurfaceTexture *surface = textures.current();
        if (surface->flags() < 0)
            hbAssertFailed(163, textureManagerFile);
        CGSurfaceArea visible(area);
        if (surface->level() == level) {
            visible.intersect(surface->area());
            if (visible.isEmpty() <= 0) {
                if (!job) {
                    job = new CGSurfaceTextureJob(surface->flags());
                    jobs.append(job);
                }
                new CGSurfaceTexturePrimitive(job, surface->texture(), surface->area(),
                                              SGSurfaceTextureArea(SGSurfaceCoordinate(0, 0), SGSurfaceCoordinate(1, 1)));
                m_textures->markUsed(surface);
            }
        }
    }
}

const CGSurfaceAreaMap &CGSurfaceTexManager::getUpdatedAreas()
{
    CHBTrace trace(&traceGetUpdatedAreas);
    m_updatedAreas.resize(0, CGSurfaceAreaEntry());
    CGSurfaceTextureIterator textures = m_textures->textures(WithAccessor | WithoutTexture | Visible);
    while (textures.next()) {
        CGSurfaceAccessor *accessor = textures.current()->accessor();
        if (!accessor) {
            hbAssertFailed(117, textureManagerFile);
            continue;
        }
        CGSurfaceBox box;
        accessor->getBox(box);
        CGSurfacePoint first(box.m_first.m_x, box.m_first.m_y);
        CGSurfacePoint last(box.m_last.m_x, box.m_last.m_y);
        CGSurfacePoint diff = last - first;
        CGSurfaceArea area(first, CGSurfacePoint(diff.x(), diff.y()));
        int index = m_updatedAreas.findKey(accessor->level());
        if (index < 0) {
            m_updatedAreas.add(accessor->level(), CGSurfaceAreaList());
            index = m_updatedAreas.findKey(accessor->level());
        }
        CGSurfaceAreaList &list = m_updatedAreas.value(index);
        list.insert(list.count(), 1, &area);
    }
    return m_updatedAreas;
}
