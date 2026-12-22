/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Z10hbListCopyI20CHBSmartSharedMemRefEvPT_PKS1_i=0x083c69a0 _ZN20CHBSmartSharedMemRefC1EP17CHBSmartSharedMem=0x083c67d4 _ZN20CHBSmartSharedMemRefD1Ev=0x083c67f8 _ZN7CHBListI20CHBSmartSharedMemRefE6insertEiiPKS0_=0x083c6cf0 _ZN7CHBListI20CHBSmartSharedMemRefE6removeEii=0x083c6b9c _ZN7CHBListI20CHBSmartSharedMemRefE7squeezeEv=0x083c6a20 _ZN7CHBListI20CHBSmartSharedMemRefEixEi=0x083c6aec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdaPv=0x0807e79c _Znaj=0x0807e760 */
#include "CHBSharedFileManager.h"
#include "CHBTrace.h"

extern const char s_file[] __asm__("s_094f4b14");
extern const char s_notFound[] __asm__("s_094f4b30");
extern const char s_closed[] __asm__("s_094f4b48");

extern const CHBTraceInfo traceSize __asm__("d_09cd9c1c");
extern const CHBTraceInfo traceClose __asm__("d_09cd9c28");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, s_file);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy(CHBSmartSharedMemRef *dst, const CHBSmartSharedMemRef *src, int n);
template void CHBList<CHBSmartSharedMemRef>::insert(int index, int n, const CHBSmartSharedMemRef *values);

template <> void CHBList<CHBSmartSharedMemRef>::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 779))
        return;
    int j = first;
    for (int i = last + 1; i < m_count; i++)
        m_data[j++] = m_data[i];
    m_count += first - last - 1;
}

CHBSmartSharedMemRef &CHBSmartSharedMemRef::operator=(CHBSmartSharedMem *memory)
{
    if (m_memory != memory) {
        if (m_memory)
            m_memory->release();
        m_memory = memory;
        if (memory)
            memory->addReference();
    }
    return *this;
}

int CHBSharedFileManager::size(const CHBString &name)
{
    CHBTrace trace(&traceSize);
    int index = m_names.indexOf(name);
    int size = 0;
    if (index != -1)
        size = m_files[index]->size();
    else
        trace.error(s_notFound);
    return size;
}

void CHBSharedFileManager::close(const CHBString &name)
{
    CHBTrace trace(&traceClose);
    int index = m_names.indexOf(name);
    if (index != -1) {
        if (m_useCounts[index])
            m_useCounts[index]--;
        if (!m_useCounts[index]) {
            m_useCounts.remove(index, index);
            m_names.remove(index, index);
            m_files.remove(index, index);
            m_files.squeeze();
            trace.info(s_closed);
        }
    } else {
        trace.error(s_notFound);
    }
}
