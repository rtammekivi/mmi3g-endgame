/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CHBTrace.h"

extern "C" int pthread_mutex_lock(void *mutex) __asm__("FUN_0804c770");
extern CHBTraceInfo traceLockBuffer __asm__("d_09d8547c");

class CAreaStyleContext {
public:
    unsigned *lockBuffer(unsigned size) __asm__("FUN_0926b7f0");

private:
    int m_0;
    int m_mutex[2];
    unsigned *m_buffer;
    unsigned m_capacity;
};

unsigned *CAreaStyleContext::lockBuffer(unsigned size)
{
    CHBTrace trace(&traceLockBuffer);
    pthread_mutex_lock(m_mutex);
    if (size > m_capacity) {
        unsigned *buffer = new unsigned[size];
        if (buffer) {
            if (m_buffer)
                delete[] m_buffer;
            m_capacity = size;
            m_buffer = buffer;
        }
    }
    return size > m_capacity ? 0 : m_buffer;
}
