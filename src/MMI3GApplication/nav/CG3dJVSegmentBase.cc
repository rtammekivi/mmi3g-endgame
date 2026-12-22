/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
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

void *CG3dJVSegmentBase::getSymbol()
{
    return &m_symbol;
}
