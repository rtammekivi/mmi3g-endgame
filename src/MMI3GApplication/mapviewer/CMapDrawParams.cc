/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _Znwj=0x0807e738 _ZN17CMapDrawSelectorsC2Ev=0x08d33710 _ZN17CMapDrawTransformC1Eiif=0x0935edd4 _ZN22CMapDrawSelectorsEntryC1ERKiRKP15CMapDrawAdapter=0x08d33668 _ZN22CMapDrawSelectorsEntryD1Ev=0x08558384 _ZTV22CMapDrawScaleTransform=0x09833748 _ZN14CMapDrawParamsC1Efiii=0x08d33a30 __movstrSI12_i4=0x0804d180 */
#pragma interface
#include "CGMap2DCtrl.h"

struct CMapDrawState {
    CGMapPosition m_center;
    CGMapPoint m_offset;
    short m_rotation;
    float m_scale;
};

class CMapDrawTransform {
public:
    CMapDrawTransform(int first, int last, float scale);
    int transform(short &target, short rotation) const __asm__("FUN_0935ee64");

private:
    int m_data[3];
};

class CMapDrawAdapter {
public:
    virtual int transform(CMapDrawState &target, const CMapDrawState &source) const = 0;
};

class CMapDrawScaleTransform : public CMapDrawAdapter {
public:
    CMapDrawScaleTransform(const CMapDrawTransform &transform) : m_transform(transform) {}
    virtual int transform(CMapDrawState &target, const CMapDrawState &source) const __asm__("FUN_08d33b2c");

private:
    CMapDrawTransform m_transform;
    int m_reserved;
};

int CMapDrawScaleTransform::transform(CMapDrawState &target, const CMapDrawState &source) const
{
    target.m_center = source.m_center;
    int result = m_transform.transform(target.m_rotation, source.m_rotation);
    target.m_scale = source.m_scale;
    int status = 0;
    if (result)
        status = result;
    return status;
}

struct CMapDrawSelectorsEntry {
    CMapDrawSelectorsEntry(const int &key, CMapDrawAdapter *const &adapter);
    ~CMapDrawSelectorsEntry();

    int m_key;
    CMapDrawAdapter *m_adapter;
};

class CMapDrawSelectors {
public:
    CMapDrawSelectors();
    int insert(const CMapDrawSelectorsEntry &entry) __asm__("FUN_08d339ac");

private:
    int m_data[7];
};

struct CMapDrawRange {
    CMapDrawRange() : m_first(0), m_last(0) {}

    int m_first;
    int m_last;
};

class CMapDrawParams : public CMapDrawSelectors {
public:
    CMapDrawParams(float scale, int first, int last, int step);

private:
    int m_step;
    int m_isEnabled;
    CMapDrawRange m_range;
};

CMapDrawParams::CMapDrawParams(float scale, int first, int last, int step) : m_step(step), m_isEnabled(0)
{
    const int key = 0;
    CMapDrawTransform transform(first, last, scale);
    insert(CMapDrawSelectorsEntry(key, new CMapDrawScaleTransform(transform)));
}
