/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN7CHBListI13CTmcEventLineE6removeEii=0x080e9100 _ZN7CHBListI16CTmcEventDetailsE6removeEii=0x080e9480 _ZN7CHBListI14CTmcStorageKeyE7reserveEi=0x080db304 _ZN14CTmcStorageKeyC1Ev=0x080fa5a0 _Z10hbListCopyI14CTmcStorageKeyEvPT_PKS1_i=0x080db288 _ZN7CHBListI12CTmcListItemE7reserveEi=0x0810e6f4 _Z10hbListCopyI12CTmcListItemEvPT_PKS1_i=0x080d8544 _Z10hbListCopyIPvEvPT_PKS1_i=0x0810f414 */
#include "CHBList.h"

extern "C" void *memcpy(void *dst, const void *src, unsigned size);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sMapViewerFile[] __asm__("s_093e90f4");

struct CTmcEventLine {
    int m_0[5];
};

template <> void CHBList<CTmcEventLine>::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 779))
        return;
    int i = last + 1;
    int j = first;
    while (i < m_count)
        m_data[j++] = m_data[i++];
    m_count += first - last - 1;
}

class CTmcEventDetails {
public:
    CTmcEventDetails &operator=(const CTmcEventDetails &other) __asm__("FUN_080e9428");

private:
    int m_0[49];
};

template void CHBList<CTmcEventDetails>::remove(int first, int last);

class CTmcStorageKey {
public:
    CTmcStorageKey();
    virtual ~CTmcStorageKey();

private:
    int m_4[3];
};

template void CHBList<CTmcStorageKey>::reserve(int n);

struct CTmcListItem {
    int m_0[4];
};

template void CHBList<CTmcListItem>::reserve(int n);

template <> void hbListCopy(void **dst, void *const *src, int n)
{
    bool isMissing = dst == 0 || src == 0;
    if (isMissing || n < 0) {
        hbAssertFailed(186, sMapViewerFile);
        return;
    }
    if (n > 0)
        memcpy(dst, src, n * sizeof(void *));
}
