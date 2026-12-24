/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN26CAddressbookCommandHandlerD0Ev=0x088835e4 _ZN26CAddressbookCommandHandlerD1Ev=0x08883538 _ZN30CAddressbookCommandHandlerStubD2Ev=0x088833b0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV26CAddressbookCommandHandler=0x096834f0 _ZdlPv=0x0807e414 */
#pragma interface

#include "CHBTrace.h"

extern const CHBTraceInfo traceCAddressbookCommandHandlerCmdDeleteEntry __asm__("d_09cff69c");
extern const CHBTraceInfo traceCAddressbookCommandHandlerCmdDeleteAllVoiceTags __asm__("d_09cff678");

class CAddressbookCommand {
public:
    virtual ~CAddressbookCommand();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void performCommand();
};

class CAddressbookDeleteEntry : public CAddressbookCommand {
public:
    void setEntry(const long long &id) __asm__("FUN_0888a704");
};

class CAddressbookCommandHandlerStub {
public:
    virtual ~CAddressbookCommandHandlerStub();
};

class CAddressbookCommandHandler : public CAddressbookCommandHandlerStub {
public:
    virtual ~CAddressbookCommandHandler();
    void cmdDeleteEntry(const long long &id) __asm__("FUN_08883798");
    void cmdDeleteAllVoiceTags() __asm__("FUN_08883874");

private:
    CAddressbookCommand *m_getEntry;
    CAddressbookCommand *m_insertEntry;
    CAddressbookCommand *m_updateEntry;
    CAddressbookDeleteEntry *m_deleteEntry;
    CAddressbookCommand *m_deleteAll;
    CAddressbookCommand *m_deleteVoiceTags;
    CAddressbookCommand *m_deleteAllVoiceTags;
    CAddressbookCommand *m_deleteAllProfileVoiceTags;
};

CAddressbookCommandHandler::~CAddressbookCommandHandler()
{
    delete m_getEntry;
    m_getEntry = 0;
    delete m_insertEntry;
    m_insertEntry = 0;
    delete m_updateEntry;
    m_updateEntry = 0;
    delete m_deleteEntry;
    m_deleteEntry = 0;
    delete m_deleteAll;
    m_deleteAll = 0;
    delete m_deleteVoiceTags;
    m_deleteVoiceTags = 0;
    delete m_deleteAllVoiceTags;
    m_deleteAllVoiceTags = 0;
    delete m_deleteAllProfileVoiceTags;
    m_deleteAllProfileVoiceTags = 0;
}

void CAddressbookCommandHandler::cmdDeleteEntry(const long long &id)
{
    CHBTrace trace(&traceCAddressbookCommandHandlerCmdDeleteEntry);
    m_deleteEntry->setEntry(id);
    m_deleteEntry->performCommand();
}

void CAddressbookCommandHandler::cmdDeleteAllVoiceTags()
{
    CHBTrace trace(&traceCAddressbookCommandHandlerCmdDeleteAllVoiceTags);
    m_deleteAllVoiceTags->performCommand();
}
