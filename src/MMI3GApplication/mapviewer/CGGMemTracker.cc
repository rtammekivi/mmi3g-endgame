/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-implicit-templates -DCHBSTRING_INLINE_COMPARE_ASSIGN -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN18CGGMemConsumerListC1Ev=0x080642b0 _ZN18CGGMemConsumerListD1Ev=0x0804d4b0 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 strcmp=0x0804bcd4 _ZN16SGGMemSurfaceKeyC1E9CHBStringPv=0x08cf6460 _ZN15SGGMemBufferKeyC1E9CHBStringPvi=0x08cf63e8 _ZN16SGGMemTextureKeyC1E9CHBStringPvii=0x08cf635c _ZN11CGGMemEntryI16SGGMemSurfaceKeyEC1ERKS0_RKi=0x08cf68bc _ZN11CGGMemEntryI16SGGMemSurfaceKeyED1Ev=0x08cf66a4 _ZN11CGGMemEntryI15SGGMemBufferKeyEC1ERKS0_RKi=0x08cf6b14 _ZN11CGGMemEntryI15SGGMemBufferKeyED1Ev=0x08cf66bc _ZN11CGGMemEntryI16SGGMemTextureKeyEC1ERKS0_RKi=0x08cf6c94 _ZN11CGGMemEntryI16SGGMemTextureKeyED1Ev=0x08cf66d4 _ZN9CGGMemMapI16SGGMemSurfaceKeyEixEi=0x08cf68ec _ZN9CGGMemMapI15SGGMemBufferKeyEixEi=0x08cf6b48 _ZN9CGGMemMapI16SGGMemTextureKeyEixEi=0x08cf6d04 _ZNK9CGGMemMapI16SGGMemSurfaceKeyE9findEntryERK11CGGMemEntryIS0_E=0x08cf7704 _ZNK9CGGMemMapI15SGGMemBufferKeyE9findEntryERK11CGGMemEntryIS0_E=0x08cf777c _ZNK9CGGMemMapI16SGGMemTextureKeyE9findEntryERK11CGGMemEntryIS0_E=0x08cf77f4 _ZN9CGGMemMapI16SGGMemSurfaceKeyE6insertERK11CGGMemEntryIS0_E=0x08cf7dc0 _ZN9CGGMemMapI15SGGMemBufferKeyE6insertERK11CGGMemEntryIS0_E=0x08cf856c _ZN9CGGMemMapI16SGGMemTextureKeyE6insertERK11CGGMemEntryIS0_E=0x08cf8b4c _ZN9CGGMemMapI16SGGMemSurfaceKeyE13removeEntriesEii=0x08cf7938 _ZN9CGGMemMapI15SGGMemBufferKeyE13removeEntriesEii=0x08cf822c _ZN9CGGMemMapI16SGGMemTextureKeyE13removeEntriesEii=0x08cf8804 _ZN9CGGMemMapI16SGGMemSurfaceKeyE6removeERKS0_=0x08cf79b0 _ZN9CGGMemMapI15SGGMemBufferKeyE6removeERKS0_=0x08cf82a4 _ZN9CGGMemMapI16SGGMemTextureKeyE6removeERKS0_=0x08cf887c */
#include "CGGMemTracker.h"

extern const CHBTraceInfo traceFreeMglDeleteTextures __asm__("d_09d0b514");
extern const CHBTraceInfo traceFreeMglDeleteBuffersOES __asm__("d_09d0b520");
extern const CHBTraceInfo traceFreeMeglSurface __asm__("d_09d0b52c");
extern const CHBTraceInfo traceAllocMeglSurface __asm__("d_09d0b538");
extern const CHBTraceInfo traceFreeMsurface __asm__("d_09d0b544");
extern const CHBTraceInfo traceAllocMsurface __asm__("d_09d0b550");
extern const CHBTraceInfo traceAllocMglBufferDataOES __asm__("d_09d0b55c");
extern const CHBTraceInfo traceAllocMglTexImage2D __asm__("d_09d0b574");
extern const char s_eglSurfaceNotFound[] __asm__("s_0982d710");
extern const char s_surfaceSize[] __asm__("s_0982d740");
extern const char s_surfaceNotFound[] __asm__("s_0982d768");
extern const char s_surfaceFree[] __asm__("s_0982d798");
extern const char s_eglSurfaceAllocated[] __asm__("s_0982d7b0");
extern const char s_memoryNeeded[] __asm__("s_0982d7ec");
extern const char s_consumerSurface[] __asm__("s_0982d808");
extern const char s_surfaceAllocated[] __asm__("s_0982d820");
extern const char s_buffersNotFound[] __asm__("s_0982d85c");
extern const char s_noBuffers[] __asm__("s_0982d888");
extern const char s_bufferAllocated[] __asm__("s_0982d894");
extern const char s_noTextures[] __asm__("s_0982d8d8");
extern const char s_borderNotSupported[] __asm__("s_0982d8e8");
extern const char s_rgbDepthNotSupported[] __asm__("s_0982d904");
extern const char s_textureLevel[] __asm__("s_0982d944");
extern const char s_textureSize[] __asm__("s_0982d974");
extern const char s_colorDepth[] __asm__("s_0982d988");
extern const char s_rgbaDepthNotSupported[] __asm__("s_0982d9a0");
extern const char s_formatNotSupported[] __asm__("s_0982d9e0");
extern const char s_unexpectedType[] __asm__("s_0982da08");

enum {
    GlUnsignedByte = 0x1401,
    GlRgb = 0x1907,
    GlRgba = 0x1908,
    GlUnsignedShort4444 = 0x8033,
    GlUnsignedShort5551 = 0x8034,
    GlUnsignedShort565 = 0x8363,
    TextureLevelAmount = 10
};

inline int alignMemory(int size)
{
    return (size + 63) / 64 * 64;
}

void CGGMemTracker::freeMeglSurface(void *surface)
{
    CHBTrace trace(&traceFreeMeglSurface);
    SGGMemSurfaceKey key(info()->m_consumer, surface);
    pthread_mutex_lock(&memTrackerMutex);
    if (!m_eglSurfaces.remove(key)) {
        trace.warning(s_eglSurfaceNotFound, key.m_consumer.c_str(), key.m_surface);
        for (int i = 0; i < m_eglSurfaces.count(); i++) {
            const SGGMemSurfaceKey &allocated = m_eglSurfaces[i].m_key;
            const char *consumer = m_eglSurfaces[i].m_key.m_consumer.c_str();
            const int &memory = m_eglSurfaces[i].m_memory;
            trace.info(s_surfaceSize, allocated.m_surface, consumer, memory);
        }
    }
    pthread_mutex_unlock(&memTrackerMutex);
}

void CGGMemTracker::freeMsurface(void *surface)
{
    CHBTrace trace(&traceFreeMsurface);
    SGGMemSurfaceKey key(info()->m_consumer, surface);
    pthread_mutex_lock(&memTrackerMutex);
    if (!m_surfaces.remove(key)) {
        trace.warning(s_surfaceNotFound, key.m_consumer.c_str(), key.m_surface);
        trace.info(s_surfaceFree, key.m_surface, key.m_consumer.c_str());
        for (int i = 0; i < m_surfaces.count(); i++) {
            const SGGMemSurfaceKey &allocated = m_surfaces[i].m_key;
            const char *consumer = m_surfaces[i].m_key.m_consumer.c_str();
            const int &memory = m_surfaces[i].m_memory;
            trace.info(s_surfaceSize, allocated.m_surface, consumer, memory);
        }
    }
    pthread_mutex_unlock(&memTrackerMutex);
}

void CGGMemTracker::allocMeglSurface(void *surface, int width, int height)
{
    CHBTrace trace(&traceAllocMeglSurface);
    int pixelSize = info()->m_colorDepth / 8;
    int memory = height * alignMemory(width * pixelSize);
    SGGMemSurfaceKey key(info()->m_consumer, surface);
    pthread_mutex_lock(&memTrackerMutex);
    if (m_eglSurfaces.find(key) != -1) {
        trace.warning(s_eglSurfaceAllocated);
        trace.info(s_memoryNeeded, memory, width, height, pixelSize);
        trace.info(s_consumerSurface, key.m_consumer.c_str(), surface);
        pthread_mutex_unlock(&memTrackerMutex);
        return;
    }
    m_eglSurfaces.add(key, memory);
    pthread_mutex_unlock(&memTrackerMutex);
}

void CGGMemTracker::allocMsurface(void *surface, int width, int height)
{
    CHBTrace trace(&traceAllocMsurface);
    int pixelSize = info()->m_colorDepth / 8;
    int memory = height * alignMemory(width * pixelSize);
    SGGMemSurfaceKey key(info()->m_consumer, surface);
    pthread_mutex_lock(&memTrackerMutex);
    if (m_surfaces.find(key) != -1) {
        trace.warning(s_surfaceAllocated);
        trace.info(s_memoryNeeded, memory, width, height, pixelSize);
        trace.info(s_consumerSurface, key.m_consumer.c_str(), surface);
        pthread_mutex_unlock(&memTrackerMutex);
        return;
    }
    m_surfaces.add(key, memory);
    pthread_mutex_unlock(&memTrackerMutex);
}

void CGGMemTracker::freeMglDeleteBuffersOES(int amount, const int *buffers)
{
    CHBTrace trace(&traceFreeMglDeleteBuffersOES);
    if (buffers) {
        SGGMemBufferKey key(info()->m_consumer, info()->m_context, 0);
        pthread_mutex_lock(&memTrackerMutex);
        for (int i = 0; i < amount; i++) {
            key.m_buffer = buffers[i];
            if (!m_buffers.remove(key))
                trace.warning(s_buffersNotFound, key.m_consumer.c_str());
        }
        pthread_mutex_unlock(&memTrackerMutex);
    } else {
        trace.warning(s_noBuffers);
    }
}

void CGGMemTracker::allocMglBufferDataOES(int size)
{
    CHBTrace trace(&traceAllocMglBufferDataOES);
    SGGMemBufferKey key(info()->m_consumer, info()->m_context, info()->m_buffer);
    pthread_mutex_lock(&memTrackerMutex);
    if (m_buffers.find(key) != -1) {
        pthread_mutex_unlock(&memTrackerMutex);
        trace.warning(s_bufferAllocated);
        return;
    }
    m_buffers.add(key, size);
    pthread_mutex_unlock(&memTrackerMutex);
}

void CGGMemTracker::freeMglDeleteTextures(int amount, const int *textures)
{
    CHBTrace trace(&traceFreeMglDeleteTextures);
    if (textures) {
        SGGMemTextureKey key(info()->m_consumer, info()->m_context, 0, 0);
        pthread_mutex_lock(&memTrackerMutex);
        for (int i = 0; i < amount; i++) {
            key.m_texture = textures[i];
            for (int level = 0; level < TextureLevelAmount; level++) {
                key.m_level = level;
                m_textures.remove(key);
            }
        }
        pthread_mutex_unlock(&memTrackerMutex);
    } else {
        trace.warning(s_noTextures);
    }
}

void CGGMemTracker::allocMglTexImage2D(int level, int internalFormat, int width, int height, int border, int type)
{
    CHBTrace trace(&traceAllocMglTexImage2D);
    int colorDepth = info()->m_colorDepth;
    if (border > 0)
        trace.warning(s_borderNotSupported);
    int pixelSize;
    switch (internalFormat) {
    case GlRgb:
        switch (colorDepth) {
        case 16:
            pixelSize = 2;
            break;
        case 32:
            pixelSize = 3;
            break;
        default:
            trace.warning(s_rgbDepthNotSupported, colorDepth);
            trace.info(s_textureLevel, info()->m_context, info()->m_consumer.c_str(), info()->m_texture, level);
            trace.info(s_textureSize, width, height);
            trace.info(s_colorDepth, colorDepth);
            return;
        }
        break;
    case GlRgba:
        switch (colorDepth) {
        case 16:
            pixelSize = 2;
            break;
        case 32:
            pixelSize = 4;
            break;
        default:
            trace.warning(s_rgbaDepthNotSupported, colorDepth);
            trace.info(s_textureLevel, info()->m_context, info()->m_consumer.c_str(), info()->m_texture, level);
            trace.info(s_textureSize, width, height);
            trace.info(s_colorDepth, colorDepth);
            return;
        }
        break;
    default:
        trace.warning(s_rgbaDepthNotSupported, colorDepth);
        trace.warning(s_textureLevel, info()->m_context, info()->m_consumer.c_str(), info()->m_texture, level);
        trace.warning(s_textureSize, width, height);
        trace.warning(s_colorDepth, colorDepth);
        trace.warning(s_formatNotSupported, internalFormat);
        return;
    }
    if (int isPacked = (type == GlUnsignedShort4444 || type == GlUnsignedShort5551 || type == GlUnsignedShort565))
        if (pixelSize > 2)
            pixelSize = 2;
    if (int isUnknown = (type != GlUnsignedShort4444 && type != GlUnsignedShort5551 && type != GlUnsignedShort565))
        if (type != GlUnsignedByte)
        trace.warning(s_unexpectedType, type);
    if (pixelSize == 3)
        pixelSize = 2;
    int memory = alignMemory(height * width * pixelSize);
    SGGMemTextureKey key(info()->m_consumer, info()->m_context, info()->m_texture, level);
    pthread_mutex_lock(&memTrackerMutex);
    m_textures.remove(key);
    m_textures.add(key, memory);
    pthread_mutex_unlock(&memTrackerMutex);
}
