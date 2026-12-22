/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN14CHBInstanceKeyD2Ev=0x080830c8 _ZN23CHBMOSTConfigManagerKeyD1Ev=0x08c59afc _ZTV23CHBMOSTConfigManagerKey=0x09801c0c _ZN18CHBDmsSqlFacadeKeyD1Ev=0x08f60df4 _ZTV18CHBDmsSqlFacadeKey=0x099306fc _ZN19CHBDmsSqlServiceKeyD1Ev=0x0831ed84 _ZTV19CHBDmsSqlServiceKey=0x0948831c _ZdlPv=0x0807e414 */
#pragma interface

class CHBInstanceKey {
public:
    virtual ~CHBInstanceKey();
};

class CHBMOSTConfigManagerKey : public CHBInstanceKey {
public:
    virtual ~CHBMOSTConfigManagerKey();
};

CHBMOSTConfigManagerKey::~CHBMOSTConfigManagerKey()
{
}

class CHBDmsSqlFacadeKey : public CHBInstanceKey {
public:
    virtual ~CHBDmsSqlFacadeKey();
};

CHBDmsSqlFacadeKey::~CHBDmsSqlFacadeKey()
{
}

class CHBDmsSqlServiceKey : public CHBInstanceKey {
public:
    virtual ~CHBDmsSqlServiceKey();
};

CHBDmsSqlServiceKey::~CHBDmsSqlServiceKey()
{
}
