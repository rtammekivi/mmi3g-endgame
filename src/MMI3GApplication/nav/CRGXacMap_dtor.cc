/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN19CRGTargetStatusBaseD2Ev=0x082c1af4 _ZN15CRGTargetStatusD1Ev=0x0829abc8 _ZTV15CRGTargetStatus=0x0945cc20 _ZN13CRGXacMapBaseD2Ev=0x082c2e6c _ZN9CRGXacMapD1Ev=0x082c2854 _ZTV9CRGXacMap=0x094674b4 */
#pragma interface

class CRGTargetStatusBase {
public:
    virtual ~CRGTargetStatusBase();
};

class CRGTargetStatus : public CRGTargetStatusBase {
public:
    virtual ~CRGTargetStatus();
};

class CRGXacMapBase {
public:
    virtual ~CRGXacMapBase();
};

class CRGXacMap : public CRGXacMapBase {
public:
    virtual ~CRGXacMap();
};

CRGTargetStatus::~CRGTargetStatus()
{
}

CRGXacMap::~CRGXacMap()
{
}
