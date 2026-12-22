/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV36CtemicbluetoothdiagnoseserviceReader=0x099e8a3c _ZN12CtemicscpapiD2Ev=0x089ec67c _ZN36CtemicbluetoothdiagnoseserviceReaderD1Ev=0x0922cae0 _ZN36CtemicbluetoothdiagnoseserviceReaderD0Ev=0x0922cb08 _ZdlPv=0x0807e414 */
#pragma interface

struct CtemicscpapiState {
    int m_0[4];
    void *m_listener;
};

class Ctemicscpapi {
public:
    Ctemicscpapi(const char *name);
    virtual ~Ctemicscpapi();

    int m_4[30];
    CtemicscpapiState m_state;
};

class CtemicbluetoothdiagnoseserviceReader : public Ctemicscpapi {
public:
    CtemicbluetoothdiagnoseserviceReader();
    virtual ~CtemicbluetoothdiagnoseserviceReader();
};

CtemicbluetoothdiagnoseserviceReader::~CtemicbluetoothdiagnoseserviceReader()
{
    m_state.m_listener = 0;
}
