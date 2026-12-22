/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CMostMessageC2Ev=0x0806e630 _ZN20CPersistenceResponseC1Ev=0x08707100 _ZTV38CSPPersistenceEngineeringResponseEvent=0x095d7658 _ZN38CSPPersistenceEngineeringResponseEventC1Ev=0x08707204 */
#pragma interface

class CMostMessage {
public:
    CMostMessage();
    virtual ~CMostMessage();

private:
    int m_4[13];
};

class CPersistenceResponse {
public:
    CPersistenceResponse();

private:
    int m_0[7];
};

class CSPPersistenceEngineeringResponseEvent : public CMostMessage {
public:
    CSPPersistenceEngineeringResponseEvent();
    virtual ~CSPPersistenceEngineeringResponseEvent();

private:
    CPersistenceResponse m_56;
};

CSPPersistenceEngineeringResponseEvent::CSPPersistenceEngineeringResponseEvent()
{
}
