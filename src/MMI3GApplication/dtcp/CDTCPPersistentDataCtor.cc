/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CDTCPPersistentDataC1EPv=0x08441a20 _ZTV19CDTCPPersistentData=0x0951aff0 _ZN20CDMSPersistentObjectC2EiRK7CEvTimeiiPv=0x085236bc _ZN7CEvTimeC1Eii=0x08084d62 _ZN7CEvTimeD1Ev=0x08084da2 _ZN13CHBByteBufferC1Ei=0x0807dc60 */
#pragma interface

class CEvTime {
public:
    CEvTime(int seconds, int nanoseconds);
    ~CEvTime();

private:
    int m_seconds;
    int m_nanoseconds;
};

class CHBByteBuffer {
public:
    CHBByteBuffer(int size);

private:
    int m_0[6];
};

class CDMSPersistentObject {
public:
    CDMSPersistentObject(int id, const CEvTime &delay, int version, int count, void *owner);
    virtual ~CDMSPersistentObject();

private:
    char m_4[20];
};

class CDTCPPersistentData : public CDMSPersistentObject {
public:
    CDTCPPersistentData(void *owner);
    virtual ~CDTCPPersistentData();

private:
    CHBByteBuffer m_certificates;
    CHBByteBuffer m_seed;
    CHBByteBuffer m_srmList;
};

CDTCPPersistentData::CDTCPPersistentData(void *owner)
    : CDMSPersistentObject(1, CEvTime(1, 0), 1, 4, owner), m_certificates(0), m_seed(0), m_srmList(0)
{
}
