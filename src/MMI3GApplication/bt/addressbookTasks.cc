/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN16CAddressbookTaskC2EPviii=0x0887a11c _ZN17CAddressbookTaskAC1EPviii=0x0887a1d4 _ZN17CAddressbookTaskBC1EPviii=0x0887a200 _ZTV17CAddressbookTaskA=0x09682de0 _ZTV17CAddressbookTaskB=0x09682dfc */
#pragma interface

class CAddressbookTask {
public:
    CAddressbookTask(void *owner, int a, int b, int c);
    virtual ~CAddressbookTask();
};

class CAddressbookTaskA : public CAddressbookTask {
public:
    CAddressbookTaskA(void *owner, int a, int b, int c);
    virtual ~CAddressbookTaskA();
};

class CAddressbookTaskB : public CAddressbookTask {
public:
    CAddressbookTaskB(void *owner, int a, int b, int c);
    virtual ~CAddressbookTaskB();
};

CAddressbookTaskA::CAddressbookTaskA(void *owner, int a, int b, int c) : CAddressbookTask(owner, a, b, c) {}

CAddressbookTaskB::CAddressbookTaskB(void *owner, int a, int b, int c) : CAddressbookTask(owner, a, b, c) {}
