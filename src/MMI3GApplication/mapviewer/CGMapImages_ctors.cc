/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN14CGMapNameImageC2Ev=0x0929a340 _ZN12CGMapImageIdC1Ev=0x092a3134 _ZN12CGMapImageIdC2Ev=0x092a3134 _ZTV19CGMapAnimationImage=0x09a01384 _ZN19CGMapAnimationImageC1Ev=0x092a336c _ZTV19CGMapNameStyleImage=0x09a0135c _ZN19CGMapNameStyleImageC1Ev=0x092a31ec _ZN17CGMapStyleFillingC2Ev=0x092a2720 _ZTV21CGMapStyleAreaFilling=0x099fe718 _ZN21CGMapStyleAreaFillingC1Ev=0x092a1f6c */
#define MAPNAME_FILE "s_09a00120"
#include "CGMapName.h"

class CGMapImageId {
public:
    CGMapImageId();

private:
    int m_id;
    int m_type;
};

class CGMapNameImage {
public:
    enum { TypeStyle = 9 };

    CGMapNameImage();
    virtual ~CGMapNameImage();

protected:
    int m_type;
    int m_8;
};

struct SGMapImageState {
    SGMapImageState() : m_first(0), m_second(0), m_isEmpty(1), m_index(0), m_16(0) {}

    int m_first;
    int m_second;
    int m_isEmpty;
    short m_index;
    int m_16;
};

class CGMapNameStyleImage : public CGMapNameImage {
public:
    CGMapNameStyleImage();
    virtual ~CGMapNameStyleImage();

private:
    int m_12;
    SGMapImageState m_state;
};

CGMapNameStyleImage::CGMapNameStyleImage() : m_12(0)
{
    m_type = TypeStyle;
}

class CGMapAnimationImage : public CGMapImageId {
public:
    CGMapAnimationImage();
    virtual ~CGMapAnimationImage();

private:
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    short m_36;
    int m_40;
    int m_44;
    SGMapNamePoint m_48;
    unsigned long long m_tile;
    unsigned short m_element;
    int m_68;
    int m_72;
};

CGMapAnimationImage::CGMapAnimationImage()
    : m_12(0), m_16(0), m_20(-1), m_24(0), m_28(0), m_32(0), m_36(-1), m_40(0), m_44(0), m_48(0, 0), m_tile(0), m_element(0), m_68(0), m_72(0)
{
}

class CGMapStyleFilling {
public:
    CGMapStyleFilling();
    virtual ~CGMapStyleFilling();

private:
    CGMapImageId m_id;
    int m_12;
    int m_16;
};

class CGMapStyleAreaFilling : public CGMapStyleFilling {
public:
    CGMapStyleAreaFilling();
    virtual ~CGMapStyleAreaFilling();

private:
    int m_20;
    SGMapNamePoint m_24;
    int m_32;
};

CGMapStyleAreaFilling::CGMapStyleAreaFilling() : m_20(0), m_24(0, 0), m_32(0)
{
}
