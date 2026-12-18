/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-mv2trace/hb */
/* asmtree-syms: memcpy=0x0804223c _ZN9C080449c4aSERKS_=0x080449a8 _Z10hbListCopyI9C080449c4EvPT_PKS1_i=0x080449c4 _ZN9C08044d40aSERKS_=0x08044d1c _Z10hbListCopyI9C08044d40EvPT_PKS1_i=0x08044d40 _ZN9C08048800aSERKS_=0x080487d4 _Z10hbListCopyI9C08048800EvPT_PKS1_i=0x08048800 _Z10hbListCopyIiEvPT_PKS0_i=0x08046a04 _Z10hbListCopyIjEvPT_PKS0_i=0x0804c07c _Z10hbListCopyIcEvPT_PKS0_i=0x08047994 */
#include "CHBList.h"

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    bool ok = dst != 0 && src != 0 && n >= 0;
    if (ok) {
        while (n-- > 0)
            dst[n] = src[n];
    }
}

extern "C" void *memcpy(void *dst, const void *src, unsigned int n);

struct C080449c4 {
    char m_d[8];
    C080449c4 &operator=(const C080449c4 &);
};
template void hbListCopy(C080449c4 *dst, const C080449c4 *src, int n);

struct C08044d40 {
    char m_d[16];
    C08044d40 &operator=(const C08044d40 &);
};
template void hbListCopy(C08044d40 *dst, const C08044d40 *src, int n);

struct C08048800 {
    char m_d[64];
    C08048800 &operator=(const C08048800 &);
};
template void hbListCopy(C08048800 *dst, const C08048800 *src, int n);

template <> void hbListCopy<int>(int *dst, const int *src, int n)
{
    bool ok = dst != 0 && src != 0 && n >= 0;
    if (ok) {
        if (n > 0)
            memcpy(dst, src, n * sizeof(int));
    }
}

template <> void hbListCopy<unsigned int>(unsigned int *dst, const unsigned int *src, int n)
{
    bool ok = dst != 0 && src != 0 && n >= 0;
    if (ok) {
        if (n > 0)
            memcpy(dst, src, n * sizeof(unsigned int));
    }
}

template <> void hbListCopy<char>(char *dst, const char *src, int n)
{
    bool ok = dst != 0 && src != 0 && n >= 0;
    if (ok) {
        if (n > 0)
            memcpy(dst, src, n);
    }
}
