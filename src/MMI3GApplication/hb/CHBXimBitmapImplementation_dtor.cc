/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN23CHBBitmapImplementationD2Ev=0x08c83900 _ZN26CHBXimBitmapImplementationD1Ev=0x09242c98 _ZTV26CHBXimBitmapImplementation=0x099f0258 */
#pragma interface

class CHBBitmapImplementation {
public:
    virtual ~CHBBitmapImplementation();

private:
    char m_state[52];
};

class CHBXimBitmapImplementation : public CHBBitmapImplementation {
public:
    virtual ~CHBXimBitmapImplementation();

private:
    int m_value56;
    char m_part0[4];
    int m_value64;
    char m_part1[4];
    int m_value72;
    int m_value76;
};

CHBXimBitmapImplementation::~CHBXimBitmapImplementation()
{
    m_value56 = 0;
    m_value64 = 0;
    m_value72 = 0;
    m_value76 = 0;
}
