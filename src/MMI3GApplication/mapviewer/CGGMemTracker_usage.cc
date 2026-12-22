/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-implicit-templates -DCHBSTRING_INLINE_COMPARE_ASSIGN -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN18CGGMemConsumerListC1Ev=0x080642b0 _ZN18CGGMemConsumerListD1Ev=0x0804d4b0 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 strcmp=0x0804bcd4 _ZN16SGGMemSurfaceKeyC1E9CHBStringPv=0x08cf6460 _ZN15SGGMemBufferKeyC1E9CHBStringPvi=0x08cf63e8 _ZN16SGGMemTextureKeyC1E9CHBStringPvii=0x08cf635c _ZN11CGGMemEntryI16SGGMemSurfaceKeyEC1ERKS0_RKi=0x08cf68bc _ZN11CGGMemEntryI16SGGMemSurfaceKeyED1Ev=0x08cf66a4 _ZN11CGGMemEntryI15SGGMemBufferKeyEC1ERKS0_RKi=0x08cf6b14 _ZN11CGGMemEntryI15SGGMemBufferKeyED1Ev=0x08cf66bc _ZN11CGGMemEntryI16SGGMemTextureKeyEC1ERKS0_RKi=0x08cf6c94 _ZN11CGGMemEntryI16SGGMemTextureKeyED1Ev=0x08cf66d4 _ZN9CGGMemMapI16SGGMemSurfaceKeyEixEi=0x08cf68ec _ZN9CGGMemMapI15SGGMemBufferKeyEixEi=0x08cf6b48 _ZN9CGGMemMapI16SGGMemTextureKeyEixEi=0x08cf6d04 _ZNK9CGGMemMapI16SGGMemSurfaceKeyE9findEntryERK11CGGMemEntryIS0_E=0x08cf7704 _ZNK9CGGMemMapI15SGGMemBufferKeyE9findEntryERK11CGGMemEntryIS0_E=0x08cf777c _ZNK9CGGMemMapI16SGGMemTextureKeyE9findEntryERK11CGGMemEntryIS0_E=0x08cf77f4 _ZN9CGGMemMapI16SGGMemSurfaceKeyE6insertERK11CGGMemEntryIS0_E=0x08cf7dc0 _ZN9CGGMemMapI15SGGMemBufferKeyE6insertERK11CGGMemEntryIS0_E=0x08cf856c _ZN9CGGMemMapI16SGGMemTextureKeyE6insertERK11CGGMemEntryIS0_E=0x08cf8b4c _ZN9CGGMemMapI16SGGMemSurfaceKeyE13removeEntriesEii=0x08cf7938 _ZN9CGGMemMapI15SGGMemBufferKeyE13removeEntriesEii=0x08cf822c _ZN9CGGMemMapI16SGGMemTextureKeyE13removeEntriesEii=0x08cf8804 _ZN9CGGMemMapI16SGGMemSurfaceKeyE6removeERKS0_=0x08cf79b0 _ZN9CGGMemMapI15SGGMemBufferKeyE6removeERKS0_=0x08cf82a4 _ZN9CGGMemMapI16SGGMemTextureKeyE6removeERKS0_=0x08cf887c */
#include "CGGMemTracker.h"

int currentThread() __asm__("FUN_0807543c");
const char *const &threadName(const int &thread) __asm__("FUN_08074a88");

extern const CHBTraceInfo tracePrintMemoryUsage __asm__("d_09d0b568");
extern const char s_file[] __asm__("s_0982d5fc");
extern const char s_consumerUsage[] __asm__("s_0982d610");
extern const char s_eglSurfaceUsage[] __asm__("s_0982d650");
extern const char s_surfaceUsage[] __asm__("s_0982d67c");
extern const char s_textureUsage[] __asm__("s_0982d6a4");
extern const char s_bufferUsage[] __asm__("s_0982d6e0");

void CGGMemTracker::popConsumer()
{
    SGGMemThreadInfo *thread = info();
    if (!thread) {
        hbAssertFailed(110, s_file);
        return;
    }
    if (thread->m_consumers.count())
        thread->m_consumers.removeLast();
    if (thread->m_consumers.count())
        getFullName(thread->m_consumers[thread->m_consumers.count() - 1], thread->m_consumer);
    else
        thread->m_consumer = CHBString(threadName(currentThread()));
}

void CGGMemTracker::pushConsumer(const CHBString &consumer)
{
    SGGMemThreadInfo *thread = info();
    if (!thread) {
        hbAssertFailed(100, s_file);
        return;
    }
    thread->m_consumers.append(consumer);
    if (thread->m_consumers.count())
        getFullName(thread->m_consumers[thread->m_consumers.count() - 1], thread->m_consumer);
    else
        thread->m_consumer = CHBString(threadName(currentThread()));
}

int CGGMemTracker::getSurfaceMemory(const CHBString &consumer, int isFullName)
{
    int memory = 0;
    CHBString fullName;
    if (isFullName)
        fullName = consumer;
    else
        getFullName(consumer, fullName);
    pthread_mutex_lock(&memTrackerMutex);
    for (int i = 0; i < m_surfaces.count(); i++) {
        if (fullName == m_surfaces[i].m_key.m_consumer)
            memory += m_surfaces[i].m_memory;
    }
    pthread_mutex_unlock(&memTrackerMutex);
    return memory;
}

int CGGMemTracker::getEglSurfaceMemory(const CHBString &consumer, int isFullName)
{
    int memory = 0;
    CHBString fullName;
    if (isFullName)
        fullName = consumer;
    else
        getFullName(consumer, fullName);
    pthread_mutex_lock(&memTrackerMutex);
    for (int i = 0; i < m_eglSurfaces.count(); i++) {
        if (fullName == m_eglSurfaces[i].m_key.m_consumer)
            memory += m_eglSurfaces[i].m_memory;
    }
    pthread_mutex_unlock(&memTrackerMutex);
    return memory;
}

int CGGMemTracker::getBufferMemory(const CHBString &consumer, int isFullName)
{
    int memory = 0;
    CHBString fullName;
    if (isFullName)
        fullName = consumer;
    else
        getFullName(consumer, fullName);
    pthread_mutex_lock(&memTrackerMutex);
    for (int i = 0; i < m_buffers.count(); i++) {
        if (fullName == m_buffers[i].m_key.m_consumer)
            memory += m_buffers[i].m_memory;
    }
    pthread_mutex_unlock(&memTrackerMutex);
    return memory;
}

int CGGMemTracker::getTextureMemory(const CHBString &consumer, int isFullName)
{
    int memory = 0;
    CHBString fullName;
    if (isFullName)
        fullName = consumer;
    else
        getFullName(consumer, fullName);
    pthread_mutex_lock(&memTrackerMutex);
    for (int i = 0; i < m_textures.count(); i++) {
        if (fullName == m_textures[i].m_key.m_consumer)
            memory += m_textures[i].m_memory;
    }
    pthread_mutex_unlock(&memTrackerMutex);
    return memory;
}

CGGMemConsumerList CGGMemTracker::getConsumers()
{
    CGGMemConsumerList consumers;
    pthread_mutex_lock(&memTrackerMutex);
    for (int i = 0; i < m_textures.count(); i++) {
        if (consumers.indexOf(m_textures[i].m_key.m_consumer) == -1)
            consumers.append(m_textures[i].m_key.m_consumer);
    }
    for (int i = 0; i < m_buffers.count(); i++) {
        if (consumers.indexOf(m_buffers[i].m_key.m_consumer) == -1)
            consumers.append(m_buffers[i].m_key.m_consumer);
    }
    for (int i = 0; i < m_surfaces.count(); i++) {
        if (consumers.indexOf(m_surfaces[i].m_key.m_consumer) == -1)
            consumers.append(m_surfaces[i].m_key.m_consumer);
    }
    for (int i = 0; i < m_eglSurfaces.count(); i++) {
        if (consumers.indexOf(m_eglSurfaces[i].m_key.m_consumer) == -1)
            consumers.append(m_eglSurfaces[i].m_key.m_consumer);
    }
    pthread_mutex_unlock(&memTrackerMutex);
    return consumers;
}

void CGGMemTracker::printMemoryUsage(int)
{
    CHBTrace trace(&tracePrintMemoryUsage);
    pthread_mutex_lock(&memTrackerMutex);
    CGGMemConsumerList consumers = getConsumers();
    for (int i = 0; i < consumers.count(); i++) {
        int surfaces = getSurfaceMemory(consumers[i], true);
        int eglSurfaces = getEglSurfaceMemory(consumers[i], true);
        int buffers = getBufferMemory(consumers[i], true);
        int textures = getTextureMemory(consumers[i], true);
        int memory = eglSurfaces + surfaces + buffers + textures;
        trace.info(s_consumerUsage, consumers[i].c_str(), memory / (1024.0 * 1024.0), surfaces / (1024.0 * 1024.0),
                   eglSurfaces / (1024.0 * 1024.0), buffers / (1024.0 * 1024.0), textures / (1024.0 * 1024.0));
    }
    for (int i = 0; i < m_eglSurfaces.count(); i++) {
        const SGGMemSurfaceKey &allocated = m_eglSurfaces[i].m_key;
        const char *consumer = m_eglSurfaces[i].m_key.m_consumer.c_str();
        const int &memory = m_eglSurfaces[i].m_memory;
        trace.info(s_eglSurfaceUsage, allocated.m_surface, consumer, memory);
    }
    for (int i = 0; i < m_surfaces.count(); i++) {
        const SGGMemSurfaceKey &allocated = m_surfaces[i].m_key;
        const char *consumer = m_surfaces[i].m_key.m_consumer.c_str();
        const int &memory = m_surfaces[i].m_memory;
        trace.info(s_surfaceUsage, allocated.m_surface, consumer, memory);
    }
    for (int i = 0; i < m_textures.count(); i++) {
        const SGGMemTextureKey &allocated = m_textures[i].m_key;
        const char *consumer = m_textures[i].m_key.m_consumer.c_str();
        const SGGMemTextureKey &texture = m_textures[i].m_key;
        const SGGMemTextureKey &level = m_textures[i].m_key;
        const int &memory = m_textures[i].m_memory;
        trace.info(s_textureUsage, allocated.m_context, consumer, texture.m_texture, level.m_level, memory);
    }
    for (int i = 0; i < m_buffers.count(); i++) {
        const SGGMemBufferKey &allocated = m_buffers[i].m_key;
        const char *consumer = m_buffers[i].m_key.m_consumer.c_str();
        const SGGMemBufferKey &buffer = m_buffers[i].m_key;
        const int &memory = m_buffers[i].m_memory;
        trace.info(s_bufferUsage, allocated.m_context, consumer, buffer.m_buffer, memory);
    }
    pthread_mutex_unlock(&memTrackerMutex);
}
