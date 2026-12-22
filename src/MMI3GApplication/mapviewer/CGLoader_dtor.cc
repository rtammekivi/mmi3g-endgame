/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN18CGReferenceCountedD2Ev=0x080b6b00 _ZN8CGLoaderD1Ev=0x09246170 _ZTV8CGLoader=0x099f12ac */
#pragma interface

class CGReferenceCounted {
public:
    virtual ~CGReferenceCounted();
    virtual void object2();
    virtual void object3();
    virtual void object4();
    virtual void object5();
    virtual void object6();
    virtual void object7();
    virtual void object8();
    virtual void object9();
    virtual void object10();
    virtual void object11();
    virtual void object12();
    virtual void object13();
    virtual void object14();
    virtual void object15();

private:
    int m_references[6];
};

class CGLoadListener {
public:
    virtual void loaded();
};

class CGLoader : public CGReferenceCounted, public CGLoadListener {
public:
    virtual ~CGLoader();

private:
    void *m_jobs[16];
};

class CGScope {
public:
    CGScope() {}
    ~CGScope() {}
};

CGLoader::~CGLoader()
{
    CGScope scope;
    for (unsigned char i = 0; i <= 15; i++)
        m_jobs[i] = 0;
}
