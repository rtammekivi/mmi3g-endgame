/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN12CHeapFileJobD2Ev=0x08cc49f8 _ZN26CHeapSingleFileJobInstanceD1Ev=0x08cc4758 _ZTV26CHeapSingleFileJobInstance=0x09826e50 _ZN19CXacFileJobInstanceD1Ev=0x08cf5240 _ZTV19CXacFileJobInstance=0x0982d190 */
#pragma interface

class CHeapFileJob {
public:
    virtual ~CHeapFileJob();

private:
    char m_state[48];
};

class IHeapFileListener {
public:
    virtual void notify0();
};

class CHeapSingleFileJobInstance : public CHeapFileJob, public IHeapFileListener {
public:
    virtual ~CHeapSingleFileJobInstance();
    virtual void handle0();
};

class CXacFileJobInstance : public CHeapFileJob, public IHeapFileListener {
public:
    virtual ~CXacFileJobInstance();
    virtual void handle0();
};

CHeapSingleFileJobInstance::~CHeapSingleFileJobInstance()
{
}

CXacFileJobInstance::~CXacFileJobInstance()
{
}
