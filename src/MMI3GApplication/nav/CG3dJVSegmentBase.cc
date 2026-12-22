/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN17CG3dJVSegmentBaseD1Ev=0x080c6ce8 _ZTV17CG3dJVSegmentBase=0x093e1c5c */
#pragma interface

class CGJVTexture {
public:
    virtual ~CGJVTexture();
};

class CG3dJVSegmentBase {
public:
    virtual ~CG3dJVSegmentBase();
    void *getSymbol() __asm__("FUN_080c6a3c");

private:
    char m_geometry[2948];
    CGJVTexture *m_texture;
    char m_colors[224];
    int m_symbol;
};

CG3dJVSegmentBase::~CG3dJVSegmentBase()
{
    delete m_texture;
    m_texture = 0;
}

void *CG3dJVSegmentBase::getSymbol()
{
    return &m_symbol;
}
