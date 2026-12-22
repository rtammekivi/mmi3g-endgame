/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN34CtemicbluetoothdiagnoseserviceStubC2Ev=0x089cae5c _ZN34CtemicbluetoothdiagnoseserviceStubD2Ev=0x089cae9c _ZN36CtemicbluetoothdiagnoseserviceClientC2Ev=0x089ca6f4 _ZN36CtemicbluetoothdiagnoseserviceReaderC1EPKcS1_=0x0922ca80 _ZTV34CtemicbluetoothdiagnoseserviceImpl=0x0971db98 _ZN34CtemicbluetoothdiagnoseserviceImplC1Ev=0x089ca70c _ZN34CtemicbluetoothdiagnoseserviceImplD1Ev=0x089ca7e8 _ZN34CtemicbluetoothdiagnoseserviceImplD0Ev=0x089ca868 _ZThn116_N34CtemicbluetoothdiagnoseserviceImplD1Ev=0x089ca7dc _ZThn116_N34CtemicbluetoothdiagnoseserviceImplD0Ev=0x089ca85c _ZN34CtemicbluetoothdiagnoseserviceImpl12RespDiagOpenEi=0x089ca95c _ZThn136_N34CtemicbluetoothdiagnoseserviceImpl12RespDiagOpenEi=0x089ca94c _ZN34CtemicbluetoothdiagnoseserviceImpl13RespDiagCloseEi=0x089caab0 _ZThn136_N34CtemicbluetoothdiagnoseserviceImpl13RespDiagCloseEi=0x089caaa0 _ZN34CtemicbluetoothdiagnoseserviceImpl15RespDiagExecuteERK7CHBListI9CHBStringES4_i=0x089ca9a4 _ZThn136_N34CtemicbluetoothdiagnoseserviceImpl15RespDiagExecuteERK7CHBListI9CHBStringES4_i=0x089ca994 _ZN34CtemicbluetoothdiagnoseserviceImpl15translateResultEi=0x089cab5c _ZN34CtemicbluetoothdiagnoseserviceImpl15requestDiagOpenERKiRK7CHBListI9CHBStringE=0x089caba0 _ZN34CtemicbluetoothdiagnoseserviceImpl18requestDiagExecuteERK7CHBListI9CHBStringE=0x089cacac _ZN34CtemicbluetoothdiagnoseserviceImpl16requestDiagCloseEv=0x089ca9f0 */
#include "CtemicbluetoothdiagnoseserviceImpl.h"

const char *bluetoothConnectionType() __asm__("FUN_0897a828");
unsigned bluetoothReaderPriority() __asm__("FUN_0897a83c");
extern const char readerThread[] __asm__("s_0971dc48");
extern const char closeNotUp[] __asm__("s_0971dca8");
extern const char openNoReader[] __asm__("s_0971dcf4");
extern const char openNotUp[] __asm__("s_0971dd60");
extern const char openUnknownMode[] __asm__("s_0971ddac");
extern const char executeNotUp[] __asm__("s_0971ddfc");
extern const char executeNoReader[] __asm__("s_0971de48");

CtemicbluetoothdiagnoseserviceImpl::CtemicbluetoothdiagnoseserviceImpl()
    : m_reader(0)
{
    m_reader = new CtemicbluetoothdiagnoseserviceReader(readerThread, bluetoothConnectionType());
    if (m_reader) {
        m_reader->setPriority(bluetoothReaderPriority());
        m_reader->addListener(this);
        m_reader->init();
        m_reader->start();
    }
}

CtemicbluetoothdiagnoseserviceImpl::~CtemicbluetoothdiagnoseserviceImpl()
{
    if (m_reader) {
        m_reader->close();
        delete m_reader;
    }
}

int CtemicbluetoothdiagnoseserviceImpl::RespDiagOpen(int result)
{
    int translated = translateResult(result);
    responseDiagOpen(translated, 0);
    return 0;
}

int CtemicbluetoothdiagnoseserviceImpl::RespDiagExecute(const CHBList<CHBString> &names, const CHBList<CHBString> &values, int result)
{
    int translated = translateResult(result);
    responseDiagExecute(translated, 0, names, values);
    return 0;
}

void CtemicbluetoothdiagnoseserviceImpl::requestDiagClose()
{
    CHBTrace trace(&bluetoothDiagnoseTrace);
    if (m_reader && !m_reader->isUp()) {
        trace.error(closeNotUp);
        responseDiagClose(5, 1);
    } else if (!m_reader) {
        trace.error(openNoReader);
        responseDiagClose(5, 3);
    } else {
        m_reader->DiagClose(0);
    }
}

int CtemicbluetoothdiagnoseserviceImpl::RespDiagClose(int result)
{
    int translated = translateResult(result);
    responseDiagClose(translated, 0);
    return 0;
}

int CtemicbluetoothdiagnoseserviceImpl::translateResult(int result)
{
    int translated = 5;
    switch (result) {
    case 0:
        translated = 0;
        break;
    case 1:
        translated = 1;
        break;
    case 2:
        translated = 2;
        break;
    case 3:
        translated = 3;
        break;
    case 4:
        translated = 4;
        break;
    case 5:
        translated = 5;
        break;
    case 6:
        translated = 6;
        break;
    }
    return translated;
}

void CtemicbluetoothdiagnoseserviceImpl::requestDiagOpen(const int &mode, const CHBList<CHBString> &parameters)
{
    CHBTrace trace(&bluetoothDiagnoseTrace);
    if (m_reader && !m_reader->isUp()) {
        trace.error(openNotUp);
        responseDiagOpen(5, 1);
    } else if (!m_reader) {
        trace.error(openNoReader);
        responseDiagOpen(5, 3);
    } else if (mode == 0) {
        m_reader->DiagOpen(0, 0, parameters);
    } else {
        trace.error(openUnknownMode);
        responseDiagOpen(5, 3);
    }
}

void CtemicbluetoothdiagnoseserviceImpl::requestDiagExecute(const CHBList<CHBString> &parameters)
{
    CHBList<CHBString> names(0);
    CHBList<CHBString> values(0);
    CHBTrace trace(&bluetoothDiagnoseTrace);
    if (m_reader && !m_reader->isUp()) {
        trace.error(executeNotUp);
        responseDiagExecute(5, 1, names, values);
    } else if (!m_reader) {
        trace.error(executeNoReader);
        responseDiagExecute(5, 3, names, values);
    } else {
        m_reader->DiagExecute(0, parameters);
    }
}
