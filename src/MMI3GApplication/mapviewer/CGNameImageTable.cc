/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-force-mem -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN16CGNameImageMutexC1Eii=0x080847d8 _ZN16CGNameImageTableC1Ei=0x08d2002c pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 */

class CGNameImage;

extern "C" int pthread_mutex_lock(void *mutex);
extern "C" int pthread_mutex_unlock(void *mutex);

class CGNameImageMutex {
public:
    CGNameImageMutex(int isRecursive, int isShared);
    void lock() { pthread_mutex_lock(this); }
    void unlock() { pthread_mutex_unlock(this); }

private:
    int m_mutex[2];
};

class CGNameImageLoader {
public:
    virtual int loadName(unsigned id, CGNameImage **image, int context);
    virtual int loadSymbol(unsigned id, CGNameImage **image, int context);
};

struct CGNameImagePage {
    CGNameImage **slot(unsigned index) { return &m_images[index]; }

    CGNameImage *m_images[64];
};

class CGNameImageTable {
public:
    enum { PageBits = 6, PageSize = 64, MaximumId = 1999 };

    CGNameImageTable(int size);
    CGNameImage *findName(unsigned id, int context, CGNameImageLoader *loader) __asm__("FUN_08d2006c");
    CGNameImage *findSymbol(unsigned id, int context, CGNameImageLoader *loader) __asm__("FUN_08d2012c");

private:
    int reserve(int size) __asm__("FUN_08d1ff04");

    CGNameImagePage **m_pages;
    unsigned short m_pageCount;
    CGNameImageMutex m_mutex;
};

CGNameImageTable::CGNameImageTable(int size) : m_pages(0), m_pageCount(0), m_mutex(1, 0)
{
    reserve(size);
}

CGNameImage *CGNameImageTable::findName(unsigned id, int context, CGNameImageLoader *loader)
{
    CGNameImage *image = 0;
    if (id > 0 && id < MaximumId + 1) {
        m_mutex.lock();
        unsigned page = id >> PageBits;
        if (!m_pages || page >= m_pageCount)
            reserve(id + 1);
        if (m_pages && page < m_pageCount && m_pages[page]) {
            unsigned index = id & (PageSize - 1);
            CGNameImage **slot = &m_pages[page]->m_images[index];
            if (!*slot)
                loader->loadName(id, slot, context);
            image = m_pages[page]->m_images[index];
        }
        m_mutex.unlock();
    }
    return image;
}

CGNameImage *CGNameImageTable::findSymbol(unsigned id, int context, CGNameImageLoader *loader)
{
    CGNameImage *image = 0;
    if (id) {
        m_mutex.lock();
        unsigned page = id >> PageBits;
        if (!m_pages || page >= m_pageCount)
            reserve(id + 1);
        if (m_pages && page < m_pageCount && m_pages[page]) {
            unsigned index = id & (PageSize - 1);
            CGNameImage **slot = &m_pages[page]->m_images[index];
            if (!*slot)
                loader->loadSymbol(id, slot, context);
            image = m_pages[page]->m_images[index];
        }
        m_mutex.unlock();
    }
    return image;
}
