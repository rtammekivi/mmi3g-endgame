/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c shm_open=0x080493d0 close=0x0804d12c ftruncate=0x0804a0b8 strerror=0x080491bc mmap=0x0804a240 munmap=0x08049344 memset=0x0804b7cc */
#include "CHBSharedMemory.h"
#include "CHBTrace.h"

enum {
    ENOENT = 2,
    O_RDWR = 2,
    O_CREAT = 0x100,
    PROT_READ = 0x100,
    PROT_WRITE = 0x200,
    MAP_SHARED = 1
};

extern "C" {
int shm_open(const char *name, int flags, unsigned mode);
int close(int handle);
int ftruncate(int handle, int size);
char *strerror(int error);
void *mmap(void *address, unsigned size, int protection, int flags, int handle, int offset);
int munmap(void *address, unsigned size);
void *memset(void *p, int value, unsigned size);
}
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int hbGetErrno() __asm__("FUN_08081b5c");
extern const CHBTraceInfo traceMap __asm__("d_09d0adc4");
extern const CHBTraceInfo traceUnmap __asm__("d_09d0adb8");
extern const char sourceFile[] __asm__("s_09807f58");
extern const char msgCreateFailed[] __asm__("s_09807f70");
extern const char msgMapFailed[] __asm__("s_09807fa4");
extern const char msgUnmapFailed[] __asm__("s_09807fc8");

int CHBSharedMemory::map(int recreate, int readOnly, int clear)
{
    int created = 0;
    CHBTrace trace(&traceMap);
    if (!isMapped()) {
        if (!m_name)
            hbAssertFailed(49, sourceFile);
        else {
            m_handle = shm_open(m_name, O_RDWR, 0777);
            if (recreate && m_handle != -1) {
                close(m_handle);
                m_handle = -1;
                remove();
            }
            if (m_handle == -1 && (hbGetErrno() == ENOENT || recreate)) {
                m_handle = shm_open(m_name, O_CREAT | O_RDWR, 0777);
                created = m_handle != -1;
                if (ftruncate(m_handle, m_size) != 0) {
                    hbAssertFailed(85, sourceFile);
                    close(m_handle);
                    m_handle = -1;
                }
            }
            if (m_handle == -1)
                trace.info(msgCreateFailed, m_name, strerror(hbGetErrno()));
            else {
                m_address = mmap(0, m_size, readOnly ? PROT_READ : PROT_READ | PROT_WRITE, MAP_SHARED, m_handle, 0);
                if (m_address == (void *)-1) {
                    trace.info(msgMapFailed, m_name, strerror(hbGetErrno()));
                    m_address = 0;
                } else if (created) {
                    if (clear)
                        memset(m_address, 0, m_size);
                }
                close(m_handle);
            }
        }
    }
    return created;
}

void CHBSharedMemory::unmap()
{
    CHBTrace trace(&traceUnmap);
    if (isMapped()) {
        if (munmap(m_address, m_size) == -1) {
            hbAssertFailed(157, sourceFile);
            trace.info(msgUnmapFailed, m_name, strerror(hbGetErrno()));
        }
        m_address = 0;
    }
}
