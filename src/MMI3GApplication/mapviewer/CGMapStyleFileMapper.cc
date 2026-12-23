/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __get_errno_ptr=0x0804acc0 open=0x0804cc5c close=0x0804d12c read=0x0804af98 stat=0x0804c55c sprintf=0x0804bf58 memset=0x0804b7cc mmap=0x0804a240 munmap=0x08049344 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 _ZN15CGMapStylePages5clearEv=0x08d1fe58 _ZN15CGMapStylePages7reserveEj=0x08d1ff04 _ZN20CGMapStyleFileMapper3mapEv=0x08d1fb4c _ZN20CGMapStyleFileMapper5unmapEv=0x08d1fb0c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _Znwj=0x0807e738 */
#include "CGMapStyleFileMapper.h"
#include "CHBTrace.h"

struct SGFileStatus {
    int m_0[2];
    unsigned m_size;
    int m_12[20];
};

extern const CHBTraceInfo traceStyleFile __asm__("d_09d0ce1c");
extern const char s_09832384[] __asm__("s_09832384");
extern const char s_09832388[] __asm__("s_09832388");
extern const char s_098323a4[] __asm__("s_098323a4");
extern const char s_098323c8[] __asm__("s_098323c8");
extern const char s_098323e8[] __asm__("s_098323e8");
extern const char s_0983240c[] __asm__("s_0983240c");
extern const char s_09832444[] __asm__("s_09832444");
extern const char s_09832460[] __asm__("s_09832460");
extern const char s_0983247c[] __asm__("s_0983247c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbAssertMessage(int line, const char *file, const char *message) __asm__("FUN_0807eea8");
void *hbMalloc(unsigned size) __asm__("FUN_0807e348");
void hbFree(void *memory, unsigned size) __asm__("FUN_0807e428");
extern "C" int *__get_errno_ptr();
extern "C" int open(const char *path, int flags, ...);
extern "C" int close(int file);
extern "C" int read(int file, void *data, unsigned size);
extern "C" int stat(const char *path, SGFileStatus *status);
extern "C" int sprintf(char *text, const char *format, ...);
extern "C" void *memset(void *memory, int value, unsigned size);
extern "C" void *mmap(void *address, unsigned size, int protection, int flags, int file, int offset);
extern "C" int munmap(void *address, unsigned size);
void *operator new(unsigned size);
void *operator new[](unsigned size);
void operator delete(void *memory);
void operator delete[](void *memory);

struct CGMapStylePage {
    CGMapStylePage() { memset(m_entries, 0, sizeof(m_entries)); }

    int m_entries[64];
};

void CGMapStyleFileMapper::unmap()
{
    if (m_data) {
        if (m_isCopied)
            hbFree(m_data, m_size);
        else
            munmap(m_data, m_size);
        m_data = 0;
    }
}

void CGMapStyleFileMapper::map()
{
    CHBTrace trace(&traceStyleFile);
    trace.info(s_09832384, m_fileName.c_str());
    m_isCopied = 0;
    if (!m_fileName.c_str())
        hbAssertFailed(96, s_09832388);
    if (!m_fileName.c_str()) {
        trace.error(s_098323a4);
    } else {
        int file;
        do {
            file = open(m_fileName.c_str(), 0);
        } while (file < 0 && *__get_errno_ptr() == 4);
        if (file < 0) {
            char message[200];
            sprintf(message, s_098323c8, m_fileName.c_str());
            hbAssertMessage(121, s_09832388, message);
            trace.error(s_098323c8, m_fileName.c_str());
        } else {
            SGFileStatus status;
            m_size = stat(m_fileName.c_str(), &status) ? 0 : status.m_size;
            if (!m_size)
                hbAssertFailed(129, s_09832388);
            if (!m_size) {
                trace.error(s_098323e8, m_fileName.c_str());
            } else {
                if (!m_isCopied) {
                    void *data = mmap(0, m_size, 256, 1, file, 0);
                    if (data == (void *)-1)
                        data = 0;
                    m_data = data;
                    if (!m_data) {
                        trace.warning(s_0983240c);
                        m_isCopied = 1;
                    } else {
                        trace.info(s_09832444);
                        m_isMapped = 1;
                    }
                }
                if (m_isCopied) {
                    trace.info(s_09832460);
                    m_data = hbMalloc(m_size);
                    int count;
                    do {
                        count = read(file, m_data, m_size);
                    } while (count < 0 && *__get_errno_ptr() == 4);
                    if (count != m_size) {
                        trace.error(s_0983247c, count, m_size);
                        unmap();
                    } else {
                        m_isMapped = 1;
                    }
                }
            }
            while (close(file) < 0 && *__get_errno_ptr() == 4)
                ;
        }
    }
}

void CGMapStylePages::clear()
{
    lockMutex(&m_mutex);
    if (m_pages) {
        for (unsigned i = 0; i < m_pageCount; i++)
            delete[] (int *)m_pages[i];
        delete[] m_pages;
        m_pageCount = 0;
        m_pages = 0;
    }
    unlockMutex(&m_mutex);
}

int CGMapStylePages::reserve(unsigned capacity)
{
    int isReserved = 1;
    unsigned count = (capacity + 63) / 64;
    if (count > m_pageCount) {
        CGMapStylePage **pages = new CGMapStylePage *[count];
        if (pages) {
            unsigned i;
            for (i = m_pageCount; i < count; i++) {
                pages[i] = new CGMapStylePage;
                if (!pages[i])
                    break;
            }
            if (i < count) {
                for (unsigned j = m_pageCount; j < i; j++)
                    delete pages[j];
                delete[] pages;
                isReserved = 0;
            } else {
                if (m_pages) {
                    for (i = 0; i < m_pageCount; i++)
                        pages[i] = m_pages[i];
                    delete[] m_pages;
                }
                m_pages = pages;
                m_pageCount = count;
            }
        } else {
            isReserved = 0;
        }
    }
    return isReserved;
}
