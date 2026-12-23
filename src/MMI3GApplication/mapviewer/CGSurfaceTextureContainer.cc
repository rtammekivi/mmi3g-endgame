/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __tls=0x0804a908 SyncMutexLock_r=0x0804aeb8 SyncMutexUnlock_r=0x0804a8d0 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN16CGSurfaceTextureC1ERK16CGSurfaceRequestP17CGSurfaceAccessorii=0x09349028 _ZN16CGSurfaceTextureD1Ev=0x09348f48 _ZN24CGSurfaceTextureIteratorC1EjP16CGSurfaceTexture=0x09348aec _ZN13CGSurfaceAreaC1Ev=0x080bbd60 __movstrSI12_i4=0x0804d180 */
#include "CGSurfaceData.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceAddSurfaceTexture __asm__("d_09d8ac20");
extern const CHBTraceInfo traceDeleteElement __asm__("d_09d8ac14");
extern const CHBTraceInfo traceMarkUsed __asm__("d_09d8ac08");
extern const CHBTraceInfo traceSetVisible __asm__("d_09d8abf0");
extern const char textAddedTile[] __asm__("s_09a1331c");
extern const char textDeleteTile[] __asm__("s_09a13354");
extern const char containerSource[] __asm__("s_09a1338c");
extern const char textureSource[] __asm__("s_09a1352c");

void CGSurfaceTextureContainer::addSurfaceTexture(const CGSurfaceRequest &request, CGSurfaceAccessor *accessor, int flags)
{
    CHBTrace trace(&traceAddSurfaceTexture);
    int isVisible = m_visible.find(request) >= 0;
    CGSurfaceTexture *texture = new CGSurfaceTexture(request, accessor, isVisible, flags);
    m_mutex.lock();
    if (!m_first) {
        m_last = texture;
        m_first = texture;
    } else {
        m_first->m_previous = texture;
        texture->m_next = m_first;
        m_first = texture;
    }
    m_count++;
    m_mutex.unlock();
    const CGSurfaceRequest &added = texture->m_request;
    trace.info(textAddedTile, added.m_layer, added.m_container, isVisible, m_count);
}

int CGSurfaceTextureContainer::contains(const CGSurfaceRequest &request) const
{
    CGSyncMutexLock lock(&m_mutex);
    for (const CGSurfaceTexture *texture = m_first; texture; texture = texture->m_next) {
        if (texture->m_request == request)
            return 1;
    }
    return 0;
}

unsigned CGSurfaceTextureContainer::count() const
{
    unsigned count = 0;
    CGSyncMutexLock lock(&m_mutex);
    for (const CGSurfaceTexture *texture = m_first; texture; texture = texture->m_next) {
        if (texture->m_accessor)
            count++;
    }
    return count;
}

void CGSurfaceTextureContainer::deleteElement(CGSurfaceTexture *texture)
{
    CHBTrace trace(&traceDeleteElement);
    CGSyncMutexLock lock(&m_mutex);
    const CGSurfaceRequest &request = texture->m_request;
    trace.info(textDeleteTile, request.m_layer, request.m_container, texture->m_isVisible, m_count - 1);
    if (m_first == texture) {
        m_first = texture->m_next;
        if (m_first)
            m_first->m_previous = 0;
    } else {
        texture->m_previous->m_next = texture->m_next;
    }
    if (m_last == texture) {
        m_last = texture->m_previous;
        if (m_last)
            m_last->m_next = 0;
    } else {
        texture->m_next->m_previous = texture->m_previous;
    }
    if (!m_count)
        hbAssertFailed(232, containerSource);
    m_count--;
    delete texture;
}

void CGSurfaceTextureContainer::markUsed(CGSurfaceTexture *texture)
{
    CHBTrace trace(&traceMarkUsed);
    CGSyncMutexLock lock(&m_mutex);
    if (m_first != texture) {
        if (!m_first) {
            hbAssertFailed(282, containerSource);
        } else {
            texture->m_previous->m_next = texture->m_next;
            if (m_last != texture)
                texture->m_next->m_previous = texture->m_previous;
            else
                m_last = texture->m_previous;
            texture->m_next = m_first;
            m_first->m_previous = texture;
            m_first = texture;
            texture->m_previous = 0;
        }
    }
}

CGSurfaceTextureIterator CGSurfaceTextureContainer::textures(unsigned filter) const
{
    return CGSurfaceTextureIterator(filter, m_first);
}

int CGSurfaceTextureIterator::next()
{
    m_current = 0;
    while (!m_current && m_next) {
        if ((!(m_filter & WithAccessor) || m_next->m_accessor) && (!(m_filter & WithoutAccessor) || !m_next->m_accessor) &&
            (!(m_filter & WithTexture) || m_next->hasTexture()) &&
            (!(m_filter & WithoutTexture) || !m_next->hasTexture()) && (!(m_filter & Visible) || m_next->m_isVisible) &&
            (!(m_filter & Invisible) || !m_next->m_isVisible))
            m_current = m_next;
        m_next = m_next->m_next;
    }
    return m_current != 0;
}

void CGSurfaceTextureContainer::setVisible(const CGSurfaceContainerList *containers)
{
    CHBTrace trace(&traceSetVisible);
    CGSyncMutexLock lock(&m_mutex);
    m_visible.resize(0, CGSurfaceRequest());
    CGSurfaceTexture *texture;
    for (texture = m_first; texture; texture = texture->m_next)
        texture->m_isVisible = 0;
    if (!containers) {
        hbAssertFailed(144, containerSource);
    } else {
        for (int i = containers->count() - 1; i >= 0; i--) {
            texture = m_first;
            while (texture) {
                if (containers->at(i).m_request.m_container == texture->m_request.m_container &&
                    containers->at(i).m_request.m_layer == texture->m_request.m_layer) {
                    texture->m_isVisible = 1;
                    break;
                }
                texture = texture->m_next;
            }
            if (!texture)
                m_visible.append(CGSurfaceRequest(containers->at(i).m_request.m_layer, containers->at(i).m_request.m_container));
        }
    }
}

CGSurfaceTexture::CGSurfaceTexture(const CGSurfaceRequest &request, CGSurfaceAccessor *accessor, int isVisible, int flags)
    : m_next(0), m_previous(0), m_request(request), m_accessor(accessor), m_level(-1), m_texture(0),
      m_isVisible(isVisible), m_flags(flags)
{
    if (!accessor) {
        hbAssertFailed(49, textureSource);
    } else {
        m_level = accessor->level();
        CGSurfaceBox box;
        accessor->getBox(box);
        m_area.setCorner(box.m_first.m_x, box.m_first.m_y);
        m_area.setSize(CGSurfacePoint(box.m_last.m_x - box.m_first.m_x, box.m_last.m_y - box.m_first.m_y));
    }
}
