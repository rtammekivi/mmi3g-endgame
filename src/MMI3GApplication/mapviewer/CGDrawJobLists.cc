/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN16CGMapNamedObjectD1Ev=0x0925a654 _ZN12CGDrawTileIdC1Ev=0x0925a5d0 _ZN12CGDrawTileIdD1Ev=0x0925a604 _ZN7CHBListI12CGDrawTileIdEC1Ei=0x09332fb4 _ZN10CGDrawAreaC1Ev=0x08d35fc8 _ZN10CGDrawAreaC1ERKS_=0x09255f98 _Z10hbListCopyI10CGDrawAreaEvPT_PKS1_i=0x092e6ba4 _ZN7CHBListI10CGDrawAreaEC1ERKS1_=0x093392c0 _Z10hbListCopyI12CGDrawSymbolEvPT_PKS1_i=0x092845b0 _ZN7CHBListI12CGDrawSymbolE6insertEiiPKS0_=0x0933ab18 _ZN7CHBListI12CGDrawSymbolE7reserveEi=0x0933ac68 _ZN11CGDrawLabelC1Ev=0x09336df8 _Z10hbListCopyI11CGDrawLabelEvPT_PKS1_i=0x0933ae10 _ZN7CHBListI11CGDrawLabelE6insertEiiPKS0_=0x0933aee8 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

extern const char drawJobFile[] __asm__("s_09a0fb4c");

struct CGDrawTileId {
    CGDrawTileId();
    ~CGDrawTileId();

    int m_tile;
};

struct CGDrawArea {
    CGDrawArea();
    CGDrawArea(const CGDrawArea &other);
    ~CGDrawArea();

    int m_values[3];
};

template <> void hbListCopy(CGDrawArea *dst, const CGDrawArea *src, int n);

struct CGDrawSymbol {
    CGDrawSymbol() : m_x(0), m_y(0), m_width(0), m_height(0), m_id(0), m_flags(0) {}

    int m_x;
    int m_y;
    short m_width;
    short m_height;
    int m_id;
    int m_flags;
};

template <> void hbListCopy(CGDrawSymbol *dst, const CGDrawSymbol *src, int n);

struct CGMapNamedObject {
    CGMapNamedObject &operator=(const CGMapNamedObject &other) __asm__("FUN_0925a66c");
    ~CGMapNamedObject();

    int m_object;
};

struct CGScreenRect {
    CGScreenRect &operator=(const CGScreenRect &other) __asm__("FUN_080bbd40");

    int m_x;
    int m_y;
    int m_width;
    int m_height;
};

struct CGDrawLabel {
    CGDrawLabel();

    int m_id;
    unsigned long long m_segment;
    int m_priority;
    CGMapNamedObject m_object;
    CGScreenRect m_area;
    int m_flags;
    int m_color;
    int m_width;
    int m_height;
    int m_offsetX;
    int m_offsetY;
    int m_layer;
    int m_group;
    int m_index;
};

static inline const char *listFile(const CGDrawLabel *)
{
    return drawJobFile;
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, listFile(dst));
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template CHBList<CGDrawTileId>::CHBList(int capacity);
template CHBList<CGDrawArea>::CHBList(const CHBList &other);
template void CHBList<CGDrawSymbol>::insert(int index, int n, const CGDrawSymbol *values);
template void CHBList<CGDrawSymbol>::reserve(int n);
template void hbListCopy(CGDrawLabel *dst, const CGDrawLabel *src, int n);
template void CHBList<CGDrawLabel>::insert(int index, int n, const CGDrawLabel *values);
