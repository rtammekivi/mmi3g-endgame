/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN23CHBBitmapImplementationC1Ev=0x08c83810 _ZN23CHBBitmapImplementationC2Ev=0x08c83844 _ZTV23CHBBitmapImplementation=0x09808da8 */
#pragma interface

class CHBBitmapSize {
public:
    CHBBitmapSize() : m_width(0), m_height(0) {}

    int m_width;
    int m_height;
};

class CHBBitmapImplementation {
public:
    CHBBitmapImplementation();
    virtual ~CHBBitmapImplementation();

    int m_4;
    int m_8;
    CHBBitmapSize m_size;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
};

CHBBitmapImplementation::CHBBitmapImplementation()
    : m_4(0), m_8(0), m_20(0), m_24(0), m_28(0), m_32(0), m_36(1), m_40(0), m_44(0)
{
}
