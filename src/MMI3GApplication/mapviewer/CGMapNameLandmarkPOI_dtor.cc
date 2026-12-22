/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN17CGMapNameIconBaseD2Ev=0x0929d8d4 _ZN20CGMapNameLandmarkPOID1Ev=0x0929d3c4 _ZTV20CGMapNameLandmarkPOI=0x09a00b18 */
#pragma interface

class CGMapNameIconBase {
public:
    virtual ~CGMapNameIconBase();

private:
    char m_state[124];
};

class CGMapNameLandmarkPOI : public CGMapNameIconBase {
public:
    virtual ~CGMapNameLandmarkPOI();

private:
    int m_value128;
};

CGMapNameLandmarkPOI::~CGMapNameLandmarkPOI()
{
    m_value128 = 0;
}
