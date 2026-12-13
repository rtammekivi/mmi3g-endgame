/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _Znwj=0x0807e738 _ZN13CBase08075388C2Ev=0x08075388 _ZN21TDiagPersistenceAgentC1Ev=0x088cb3cc _ZN18CDiagHMIMethodImplC1EP21TDiagPersistenceAgent=0x088ca2fc _ZN12CDiagHMIImplC1Ev=0x088c79e4 _ZTV12CDiagHMIImpl=0x0969f284 */

void *operator new(unsigned size) throw();
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_0969f294[] __asm__("s_0969f294");

class CBase08075388 {
public:
    CBase08075388();
    virtual ~CBase08075388();
    char m_pad[16];
};

class TDiagPersistenceAgent {
public:
    TDiagPersistenceAgent();
    char m_pad[0xec];
};

class CDiagHMIMethodImpl {
public:
    CDiagHMIMethodImpl(TDiagPersistenceAgent *agent);
    char m_pad[0xc4];
};

class CDiagHMIImpl : public CBase08075388 {
public:
    CDiagHMIImpl();
    virtual ~CDiagHMIImpl();

    CDiagHMIMethodImpl *m_method;
    TDiagPersistenceAgent *m_persistence;
};

CDiagHMIImpl::CDiagHMIImpl()
{
    m_persistence = new TDiagPersistenceAgent;
    if (m_persistence == 0)
        hbAssertFailed(31, s_0969f294);
    m_method = new CDiagHMIMethodImpl(m_persistence);
    if (m_method == 0)
        hbAssertFailed(33, s_0969f294);
}
