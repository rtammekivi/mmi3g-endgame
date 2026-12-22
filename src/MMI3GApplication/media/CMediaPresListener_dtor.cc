/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN22CMediaPresListenerBaseD2Ev=0x09186948 _ZN18CMediaPresListenerD1Ev=0x0877b8b8 _ZTV18CMediaPresListener=0x095f03e0 */
#pragma interface

class CMediaPresListenerBase {
public:
    virtual ~CMediaPresListenerBase();
};

class CMediaPresListener : public CMediaPresListenerBase {
public:
    virtual ~CMediaPresListener();
};

CMediaPresListener::~CMediaPresListener()
{
}
