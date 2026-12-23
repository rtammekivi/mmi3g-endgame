#ifndef CGGMEMTRACKER_H
#define CGGMEMTRACKER_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"
#include "CHBList.h"

extern "C" int pthread_mutex_lock(class CHBMutex *mutex);
extern "C" int pthread_mutex_unlock(class CHBMutex *mutex);

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void **hbThreadSlot(int key) __asm__("FUN_08080f34");

class CGGMemConsumerList : public CHBList<CHBString> {
public:
    CGGMemConsumerList();
    ~CGGMemConsumerList();
    CHBString &operator[](int index) __asm__("FUN_080643b4");
    int indexOf(const CHBString &consumer) const __asm__("FUN_080af8b8");
    void insert(int index, int amount, const CHBString *consumers) __asm__("FUN_08064c00");
    void removeLast() __asm__("FUN_080e3b3c");
    void append(const CHBString &consumer) { insert(count(), 1, &consumer); }
};

struct SGGMemThreadInfo {
    CHBString m_consumer;
    CGGMemConsumerList m_consumers;
    void *m_context;
    int m_colorDepth;
    int m_texture;
    int m_buffer;
};

struct SGGMemSurfaceKey {
    SGGMemSurfaceKey(CHBString consumer, void *surface);
    const CHBString &getConsumer() const { return m_consumer; }
    void *const &getSurface() const { return m_surface; }

    CHBString m_consumer;
    void *m_surface;
};

struct SGGMemBufferKey {
    SGGMemBufferKey(CHBString consumer, void *context, int buffer);
    const CHBString &getConsumer() const { return m_consumer; }
    void *const &getContext() const { return m_context; }
    const int &getBuffer() const { return m_buffer; }

    CHBString m_consumer;
    void *m_context;
    int m_buffer;
};

struct SGGMemTextureKey {
    SGGMemTextureKey(CHBString consumer, void *context, int texture, int level);
    const CHBString &getConsumer() const { return m_consumer; }
    void *const &getContext() const { return m_context; }
    const int &getTexture() const { return m_texture; }
    const int &getLevel() const { return m_level; }

    CHBString m_consumer;
    void *m_context;
    int m_texture;
    int m_level;
};

template <class TKey>
struct CGGMemEntry {
    CGGMemEntry(const TKey &key, const int &memory);
    ~CGGMemEntry();
    const TKey &getKey() const { return m_key; }
    const int &getMemory() const { return m_memory; }

    TKey m_key;
    int m_memory;
};

template <class TKey>
class CGGMemMap {
public:
    ~CGGMemMap();
    int count() const { return m_count; }
    CGGMemEntry<TKey> &operator[](int index);
    int findEntry(const CGGMemEntry<TKey> &entry) const;
    int insert(const CGGMemEntry<TKey> &entry);
    void removeEntries(int first, int last);
    int find(const TKey &key) const { return findEntry(CGGMemEntry<TKey>(key, 0)); }
    void add(const TKey &key, const int &memory) { insert(CGGMemEntry<TKey>(key, memory)); }
    int remove(const TKey &key);

    int m_count;
    int m_capacity;
    CGGMemEntry<TKey> *m_data;
    CGGMemEntry<TKey> m_default;
    int m_state[2];
};

template <class TKey>
int CGGMemMap<TKey>::remove(const TKey &key)
{
    int index = find(key);
    int isFound = index != -1;
    if (isFound)
        removeEntries(index, index);
    return isFound;
}

class CGGMemThreadData {
public:
    virtual ~CGGMemThreadData();
    SGGMemThreadInfo *&info() { return *reinterpret_cast<SGGMemThreadInfo **>(hbThreadSlot(m_key)); }

    int m_4;
    int m_8;
    int m_key;
};

class CGGMemTracker : public CGGMemThreadData {
public:
    void pushConsumer(const CHBString &consumer) __asm__("FUN_08cf74ac");
    void popConsumer() __asm__("FUN_08cf67f4");
    void setBuffer(int buffer) __asm__("FUN_08cf65b8");
    void setTexture(unsigned texture) __asm__("FUN_08cf64c4");
    int getSurfaceMemory(const CHBString &consumer, int isFullName) __asm__("FUN_08cf6924");
    int getEglSurfaceMemory(const CHBString &consumer, int isFullName) __asm__("FUN_08cf6a00");
    int getBufferMemory(const CHBString &consumer, int isFullName) __asm__("FUN_08cf6b80");
    int getTextureMemory(const CHBString &consumer, int isFullName) __asm__("FUN_08cf6d3c");
    CGGMemConsumerList getConsumers() __asm__("FUN_08cf7070");
    void printMemoryUsage(int options) __asm__("FUN_08cf71bc");
    void freeMeglSurface(void *surface) __asm__("FUN_08cf7a18");
    void freeMsurface(void *surface) __asm__("FUN_08cf7b2c");
    void allocMeglSurface(void *surface, int width, int height) __asm__("FUN_08cf7e5c");
    void allocMsurface(void *surface, int width, int height) __asm__("FUN_08cf7fdc");
    void freeMglDeleteBuffersOES(int amount, const int *buffers) __asm__("FUN_08cf830c");
    void freeMglDeleteTextures(int amount, const int *textures) __asm__("FUN_08cf88e4");
    void allocMglBufferDataOES(int size) __asm__("FUN_08cf8608");
    void allocMglTexImage2D(int level, int internalFormat, int width, int height, int border, int type)
        __asm__("FUN_08cf8be8");
    static void getFullName(const CHBString &consumer, CHBString &fullName) __asm__("FUN_08cf64e8");

    CGGMemMap<SGGMemTextureKey> m_textures;
    CGGMemMap<SGGMemBufferKey> m_buffers;
    CGGMemMap<SGGMemSurfaceKey> m_surfaces;
    CGGMemMap<SGGMemSurfaceKey> m_eglSurfaces;
};

extern CHBMutex memTrackerMutex __asm__("d_09d0b50c");

#endif
