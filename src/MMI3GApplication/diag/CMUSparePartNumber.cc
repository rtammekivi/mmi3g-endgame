/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN19CPersistenceRequestC1Ex=0x0895419c _ZN28CMUSparePartNumberFileReaderD1Ev=0x08955370 _ZN25CMUSparePartNumberHandlerD1Ev=0x08954aa4 _ZN17CReferenceCounterI28CMUSparePartNumberFileReaderED1Ev=0x089549e8 _ZN17CReferenceCounterI25CMUSparePartNumberHandlerED1Ev=0x08954ab4 _ZN17CReferenceCounterI7CFileIOED1Ev=0x089552c8 _ZN17CReferenceCounterI28CMUSparePartNumberFileReaderE7releaseEv=0x08954a14 _ZN17CReferenceCounterI25CMUSparePartNumberHandlerE7releaseEv=0x08954ae0 _ZN17CReferenceCounterI7CFileIOE7releaseEv=0x089552f4 _ZN22CSparePartNumberResultC1EP13CDiagResponse=0x08954d64 _ZN24CSparePartNumberListenerC2Ev=0x08955010 _ZN17CSparePartNumbersC2Ev=0x08954278 _ZN14CReaderPointerC1EP28CMUSparePartNumberFileReader=0x0895476c _ZN20CDiagResponsePointerC1EP13CDiagResponse=0x089547c4 _ZN28CMUSparePartNumberFileReaderC1Ev=0x089553c8 _ZN18CMUSparePartNumberD1Ev=0x08954ca4 _ZN18CMUSparePartNumberD0Ev=0x08954bc8 _ZTV18CMUSparePartNumber=0x096e6c58 _ZN24CPersistenceRequestQueueD1Ev=0x089541e8 _ZN22CSparePartEventHandlerD2Ev=0x089542b8 _ZN25CSPHPersistenceClientBaseD2Ev=0x087189b4 _ZN22CSparePartNumberResultD2Ev=0x08954b70 _ZThn16_N18CMUSparePartNumberD1Ev=0x08954c98 _ZThn16_N18CMUSparePartNumberD0Ev=0x08954bbc _ZThn44_N18CMUSparePartNumberD1Ev=0x08954c8c _ZThn44_N18CMUSparePartNumberD0Ev=0x08954bb0 */
#include "CMUSparePartNumber.h"

extern const CHBTraceInfo traceDtor __asm__("d_09d04e54");
extern const char sCMUSparePartNumberDeleted[] __asm__("s_096e6dd8");
extern const CHBTraceInfo traceRequestNumbers __asm__("d_09d04e48");
extern const CHBTraceInfo traceResponseReadString __asm__("d_09d04e30");
extern const CHBTraceInfo traceToString __asm__("d_09d04e3c");
extern const CHBTraceInfo traceResponseReadArray __asm__("d_09d04e30");
extern const char sMuSparePartNumberInEeprom[] __asm__("s_096e6d78");
extern const char sCharactersInHWKeyBuffer[] __asm__("s_096e6d9c");
extern const char sMuHwNumberInEeprom[] __asm__("s_096e6dbc");

void CPersistenceRequestQueue::append(CPersistenceRequest *request)
{
    if (request || hbListAssert(1, 190)) {
        if (m_count == 0) {
            m_first = request;
            m_last = request;
        } else {
            m_last->setNext(request);
            m_last = request;
        }
        ++m_count;
        if (m_last->next() == 0)
            m_last->next();
        else
            hbListAssert(1, 207);
        m_last->setNext(reinterpret_cast<CPersistenceRequest *>(-1));
    }
}

CSparePartNumberResult::CSparePartNumberResult(CDiagResponse *response)
    : m_reader(new CMUSparePartNumberFileReader), m_response(response)
{
}

CMUSparePartNumber::~CMUSparePartNumber()
{
    CHBTrace trace(&traceDtor);
    trace.info(sCMUSparePartNumberDeleted);
    while (m_requests.count())
        delete m_requests.removeFirst();
    unregister();
}

void CMUSparePartNumber::requestNumbers()
{
    CHBTrace trace(&traceRequestNumbers);
    if (m_requests.count() == 0) {
        request(0x80000003, true);
        request(0x80000005, true);
        requestReadArray(3, PERSISTENCE_HARDWARE_NUMBER);
        m_requests.append(new CPersistenceRequest(PERSISTENCE_HARDWARE_NUMBER));
        requestReadString(3, PERSISTENCE_SPARE_PART_NUMBER);
        m_requests.append(new CPersistenceRequest(PERSISTENCE_SPARE_PART_NUMBER));
    }
}

void CMUSparePartNumber::responseReadString(int, long long key, const CHBString &value, const int &error)
{
    CHBTrace trace(&traceResponseReadString);
    if (m_requests.count()) {
        long long request = m_requests.first()->m_key;
        if (request == key) {
            delete m_requests.removeFirst();
            if (error)
                m_failed = 1;
            if (request == PERSISTENCE_SPARE_PART_NUMBER) {
                m_sparePartNumber = value;
                trim(m_sparePartNumber);
                if (trace.isEnabled(64))
                    trace.debug(sMuSparePartNumberInEeprom, m_sparePartNumber.c_str());
            }
        }
        if (m_requests.count() == 0) {
            if (m_failed) {
                CHBString empty;
                (*m_response)(DIAG_KEY_SPARE_PART_NUMBER, empty, 4);
                return;
            }
            m_reader.get()->read(m_hardwareNumber);
        }
    }
}

void CMUSparePartNumber::toString(const CByteList &value, CHBString &text)
{
    CHBTrace trace(&traceToString);
    int count = value.count();
    char character[2] = {0};
    for (int i = 0; i < count; ++i) {
        trace.info(sCharactersInHWKeyBuffer, value[i]);
        character[0] = value[i];
        text += character;
    }
    trim(text);
}

void CMUSparePartNumber::responseReadArray(int, long long key, const CByteList &value, const int &error)
{
    CHBTrace trace(&traceResponseReadArray);
    if (m_requests.count()) {
        long long request = m_requests.first()->m_key;
        if (request == key) {
            delete m_requests.removeFirst();
            if (error)
                m_failed = 1;
            if (request == PERSISTENCE_HARDWARE_NUMBER) {
                toString(value, m_hardwareNumber);
                if (trace.isEnabled(64))
                    trace.debug(sMuHwNumberInEeprom, m_hardwareNumber.c_str());
            }
        }
        if (m_requests.count() == 0) {
            if (m_failed) {
                CHBString empty;
                (*m_response)(DIAG_KEY_SPARE_PART_NUMBER, empty, 4);
                return;
            }
            m_reader.get()->read(m_hardwareNumber);
        }
    }
}

template <class T> void CReferenceCounter<T>::release()
{
    if (!isShared()) {
        dispose(m_object);
        delete this;
    }
}

template void CReferenceCounter<CMUSparePartNumberFileReader>::release();
template void CReferenceCounter<CMUSparePartNumberHandler>::release();
template void CReferenceCounter<CFileIO>::release();
