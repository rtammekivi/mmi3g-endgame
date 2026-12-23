/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN17CGMapStyleTextureC1Ev=0x092745d0 _ZN17CGMapStyleTextureC1ERKS_=0x093118ac _ZN14CGMapStyleIconC1Ev=0x08d0e424 _ZN14CGMapStyleIconC1ERKS_=0x093118c2 _Z10hbListCopyI17CGMapStyleTextureEvPT_PKS1_i=0x092747f8 _Z10hbListCopyI14CGMapStyleIconEvPT_PKS1_i=0x08d0e5ec _ZN7CHBListI17CGMapStyleTextureEC1ERKS1_=0x093118d8 _ZN7CHBListI14CGMapStyleIconEC1ERKS1_=0x09312370 */
#include "CHBList.h"

class CGMapStyleTexture {
public:
    CGMapStyleTexture();
    CGMapStyleTexture(const CGMapStyleTexture &other);
    ~CGMapStyleTexture();

private:
    int m_0[2];
};

class CGMapStyleIcon {
public:
    CGMapStyleIcon();
    CGMapStyleIcon(const CGMapStyleIcon &other);
    ~CGMapStyleIcon();

private:
    unsigned short m_kind;
    int m_value;
};

CGMapStyleIcon::CGMapStyleIcon(const CGMapStyleIcon &other) : m_kind(other.m_kind), m_value(other.m_value)
{
}

template <> void hbListCopy(CGMapStyleTexture *dst, const CGMapStyleTexture *src, int n);
template <> void hbListCopy(CGMapStyleIcon *dst, const CGMapStyleIcon *src, int n);

template CHBList<CGMapStyleTexture>::CHBList(const CHBList<CGMapStyleTexture> &other);
template CHBList<CGMapStyleIcon>::CHBList(const CHBList<CGMapStyleIcon> &other);
