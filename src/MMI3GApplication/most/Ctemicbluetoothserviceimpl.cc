/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN17CHBMOSTDeviceStubC2Ev=0x08c55ea4 _ZN17CHBMOSTDeviceStubD2Ev=0x08c55ed0 _ZN12CMostSessionC1EPvS0_=0x089eda80 _ZN26CtemicbluetoothserviceStubC2Ev=0x089d6b94 _ZN26CtemicbluetoothserviceStubD2Ev=0x089d6bc0 _ZN28CtemicbluetoothserviceReaderC1EPKcS1_S1_=0x09229590 _ZN16CBluetoothWriterC1EPKc=0x089d2864 _ZTV26Ctemicbluetoothserviceimpl=0x0971e0bc _ZN26CtemicbluetoothserviceimplC1Ev=0x089cbfe8 _ZN26CtemicbluetoothserviceimplD1Ev=0x089cc104 _ZN26CtemicbluetoothserviceimplD0Ev=0x089cc1b0 _ZThn108_N26CtemicbluetoothserviceimplD1Ev=0x089cc0f8 _ZThn108_N26CtemicbluetoothserviceimplD0Ev=0x089cc1a4 _ZThn216_N26CtemicbluetoothserviceimplD1Ev=0x089cc0e8 _ZThn216_N26CtemicbluetoothserviceimplD0Ev=0x089cc194 */
#include "Ctemicbluetoothserviceimpl.h"

const char *bluetoothConnectionType() __asm__("FUN_0897a828");
unsigned bluetoothReaderPriority() __asm__("FUN_0897a83c");
extern const char writerThread[] __asm__("s_0971e10c");
extern const char readerThread[] __asm__("s_0971e124");
extern const char serviceName[] __asm__("d_0971e13c");

Ctemicbluetoothserviceimpl::Ctemicbluetoothserviceimpl()
    : m_writer(0), m_reader(0)
{
    m_writer = new CBluetoothWriter(writerThread);
    m_reader = new CtemicbluetoothserviceReader(readerThread, serviceName, bluetoothConnectionType());
    m_reader->setConnectionType(bluetoothConnectionType());
    m_reader->setPriority(bluetoothReaderPriority());
    m_session = new CMostSession(m_reader, m_writer);
}

Ctemicbluetoothserviceimpl::~Ctemicbluetoothserviceimpl()
{
    if (m_session)
        delete m_session;
    if (m_reader)
        delete m_reader;
    if (m_writer)
        delete m_writer;
}
