/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _Znwj=0x0807e738 _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBParaNumberC1EtRK17CHBParaNumberInfo=0x0809cc98 _ZN13CHBParaNumberC1EhRK17CHBParaNumberInfo=0x0809ca50 _ZN13CHBParaNumberC1EjRK17CHBParaNumberInfo=0x0809cf20 _ZN13CHBParaNumberC1EiRK17CHBParaNumberInfo=0x0809cdf4 _ZN13CHBParaStreamC1Ej=0x0809b8c0 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 */
#include "CNavSessionMethods.h"
#include "CHBParaNumber.h"
#include "CHBParaStream.h"
#include "CHBParaString.h"

extern const CHBParaNumberInfo uint8Info __asm__("d_09a6ba18");
extern const CHBParaNumberInfo uint16Info __asm__("d_09a6b9f8");
extern const CHBParaNumberInfo uint32Info __asm__("d_09a6b9d8");
extern const CHBParaNumberInfo int32Info __asm__("d_09a6b9c8");
extern const CHBParaNumberInfo valueKindInfo __asm__("d_09d10538");

void CNavTripChangeMethod::resetSession(CHBMethodSession *session)
{
    if (session) {
        session->m_parameters.at(0)->initialize();
        session->m_parameters.at(1)->initialize();
        session->m_parameters.at(2)->initialize();
        session->m_parameters.at(3)->initialize();
        session->m_parameters.at(4)->initialize();
    }
}

int CNavTripChangeMethod::setResult(unsigned long long id, unsigned short result)
{
    int isChanged = 0;
    CHBMethodSession *current = session(id);
    if (current && static_cast<CHBParaNumber *>(current->m_resultParams.at(0))->set(result)
        && markResult(id, current->m_resultParams.at(0))) {
        isChanged = 1;
        if (!current->m_resultMask.isSet(0))
            current->m_resultMask.set(0);
    }
    return isChanged;
}

void CNavRouteStopMethod::initializeSession(CHBMethodSession *session)
{
    if (session) {
        CHBParaNumber *routeHandle = new CHBParaNumber((unsigned short)0, uint16Info);
        session->m_parameters.append(routeHandle);
        session->m_resultParams.reserve(2);
        session->m_resultParams.append(routeHandle);
        session->m_startAckParams.reserve(2);
        session->m_startAckParams.append(routeHandle);
        session->m_startResultAckParams.reserve(0);
        session->m_abortAckParams.reserve(0);
        session->m_resultMask.resize(2, 0);
    }
}

int CNavRouteStopMethod::setRouteHandle(unsigned long long id, unsigned short routeHandle)
{
    int isChanged = 0;
    CHBMethodSession *current = session(id);
    if (current && static_cast<CHBParaNumber *>(current->m_resultParams.at(0))->set(routeHandle)
        && markResult(id, current->m_resultParams.at(0))) {
        isChanged = 1;
        if (!current->m_resultMask.isSet(0))
            current->m_resultMask.set(0);
    }
    return isChanged;
}

void CNavMethoddf2::initializeSession(CHBMethodSession *session)
{
    if (session) {
        CHBParaNumber *type = new CHBParaNumber((unsigned char)0, uint8Info);
        session->m_parameters.append(type);
        CHBParaStream *request = new CHBParaStream(1024);
        session->m_parameters.append(request);
        CHBParaStream *response = new CHBParaStream(1024);
        session->m_parameters.append(response);
        session->m_resultParams.reserve(3);
        session->m_resultParams.append(type);
        session->m_resultParams.append(response);
        session->m_startAckParams.reserve(3);
        session->m_startAckParams.append(type);
        session->m_startAckParams.append(request);
        session->m_startResultAckParams.reserve(0);
        session->m_abortAckParams.reserve(0);
        session->m_resultMask.resize(3, 0);
    }
}

int CNavMethoddf2::setType(unsigned long long id, unsigned char type)
{
    int isChanged = 0;
    CHBMethodSession *current = session(id);
    if (current && static_cast<CHBParaNumber *>(current->m_resultParams.at(0))->set(type)
        && markResult(id, current->m_resultParams.at(0))) {
        isChanged = 1;
        if (!current->m_resultMask.isSet(0))
            current->m_resultMask.set(0);
    }
    return isChanged;
}

int CNavMethoddf2::setResponse(unsigned long long id, const CHBMessageStream &response)
{
    int isChanged = 0;
    CHBMethodSession *current = session(id);
    if (current && static_cast<CHBParaStream *>(current->m_resultParams.at(1))->setValue(response)
        && markResult(id, current->m_resultParams.at(1))) {
        isChanged = 1;
        if (!current->m_resultMask.isSet(1))
            current->m_resultMask.set(1);
    }
    return isChanged;
}

void CNavMethoddf3::initializeSession(CHBMethodSession *session)
{
    if (session) {
        CHBParaNumber *group = new CHBParaNumber(0u, uint32Info);
        session->m_parameters.append(group);
        CHBParaNumber *item = new CHBParaNumber(0u, uint32Info);
        session->m_parameters.append(item);
        CHBParaNumber *total = new CHBParaNumber(0u, uint32Info);
        session->m_parameters.append(total);
        CHBParaNumber *type = new CHBParaNumber((unsigned char)0, uint8Info);
        session->m_parameters.append(type);
        CHBParaNumber *kind = new CHBParaNumber((unsigned char)0, valueKindInfo);
        session->m_parameters.append(kind);
        CHBParaNumber *count = new CHBParaNumber(0u, uint32Info);
        session->m_parameters.append(count);
        CHBParaStream *request = new CHBParaStream(4005);
        session->m_parameters.append(request);
        CHBParaNumber *resultPosition = new CHBParaNumber(0u, uint32Info);
        session->m_parameters.append(resultPosition);
        CHBParaNumber *resultCount = new CHBParaNumber(0u, uint32Info);
        session->m_parameters.append(resultCount);
        CHBParaNumber *resultType = new CHBParaNumber((unsigned char)0, uint8Info);
        session->m_parameters.append(resultType);
        CHBParaStream *response = new CHBParaStream(4005);
        session->m_parameters.append(response);
        session->m_resultParams.reserve(7);
        session->m_resultParams.append(group);
        session->m_resultParams.append(item);
        session->m_resultParams.append(resultPosition);
        session->m_resultParams.append(resultCount);
        session->m_resultParams.append(resultType);
        session->m_resultParams.append(response);
        session->m_startAckParams.reserve(8);
        session->m_startAckParams.append(group);
        session->m_startAckParams.append(item);
        session->m_startAckParams.append(total);
        session->m_startAckParams.append(type);
        session->m_startAckParams.append(kind);
        session->m_startAckParams.append(count);
        session->m_startAckParams.append(request);
        session->m_startResultAckParams.reserve(0);
        session->m_abortAckParams.reserve(0);
        session->m_resultMask.resize(7, 0);
    }
}

void CNavMethoddf3::resetSession(CHBMethodSession *session)
{
    if (session) {
        session->m_parameters.at(0)->initialize();
        session->m_parameters.at(1)->initialize();
        session->m_parameters.at(2)->initialize();
        session->m_parameters.at(3)->initialize();
        session->m_parameters.at(4)->initialize();
        session->m_parameters.at(5)->initialize();
        session->m_parameters.at(6)->initialize();
        session->m_parameters.at(7)->initialize();
        session->m_parameters.at(8)->initialize();
        session->m_parameters.at(9)->initialize();
        session->m_parameters.at(10)->initialize();
    }
}

int CNavMethoddf3::setGroup(unsigned long long id, unsigned group)
{
    int isChanged = 0;
    CHBMethodSession *current = session(id);
    if (current && static_cast<CHBParaNumber *>(current->m_resultParams.at(0))->set(group)
        && markResult(id, current->m_resultParams.at(0))) {
        isChanged = 1;
        if (!current->m_resultMask.isSet(0))
            current->m_resultMask.set(0);
    }
    return isChanged;
}

int CNavMethoddf3::setItem(unsigned long long id, unsigned item)
{
    int isChanged = 0;
    CHBMethodSession *current = session(id);
    if (current && static_cast<CHBParaNumber *>(current->m_resultParams.at(1))->set(item)
        && markResult(id, current->m_resultParams.at(1))) {
        isChanged = 1;
        if (!current->m_resultMask.isSet(1))
            current->m_resultMask.set(1);
    }
    return isChanged;
}

int CNavMethoddf3::setPosition(unsigned long long id, unsigned position)
{
    int isChanged = 0;
    CHBMethodSession *current = session(id);
    if (current && static_cast<CHBParaNumber *>(current->m_resultParams.at(2))->set(position)
        && markResult(id, current->m_resultParams.at(2))) {
        isChanged = 1;
        if (!current->m_resultMask.isSet(2))
            current->m_resultMask.set(2);
    }
    return isChanged;
}

int CNavMethoddf3::setCount(unsigned long long id, unsigned count)
{
    int isChanged = 0;
    CHBMethodSession *current = session(id);
    if (current && static_cast<CHBParaNumber *>(current->m_resultParams.at(3))->set(count)
        && markResult(id, current->m_resultParams.at(3))) {
        isChanged = 1;
        if (!current->m_resultMask.isSet(3))
            current->m_resultMask.set(3);
    }
    return isChanged;
}

int CNavMethoddf3::setType(unsigned long long id, unsigned char type)
{
    int isChanged = 0;
    CHBMethodSession *current = session(id);
    if (current && static_cast<CHBParaNumber *>(current->m_resultParams.at(4))->set(type)
        && markResult(id, current->m_resultParams.at(4))) {
        isChanged = 1;
        if (!current->m_resultMask.isSet(4))
            current->m_resultMask.set(4);
    }
    return isChanged;
}

int CNavMethoddf3::setResponse(unsigned long long id, const CHBMessageStream &response)
{
    int isChanged = 0;
    CHBMethodSession *current = session(id);
    if (current && static_cast<CHBParaStream *>(current->m_resultParams.at(5))->setValue(response)
        && markResult(id, current->m_resultParams.at(5))) {
        isChanged = 1;
        if (!current->m_resultMask.isSet(5))
            current->m_resultMask.set(5);
    }
    return isChanged;
}

void CNavDiagnosisMethod::initializeSession(CHBMethodSession *session)
{
    if (session) {
        CHBParaString *text = new CHBParaString(CHBString(), 255, 0, 0, 0, '?');
        session->m_parameters.append(text);
        session->m_resultParams.reserve(2);
        session->m_resultParams.append(text);
        session->m_startAckParams.reserve(2);
        session->m_startAckParams.append(text);
        session->m_startResultAckParams.reserve(0);
        session->m_abortAckParams.reserve(0);
        session->m_resultMask.resize(2, 0);
    }
}

int CNavDiagnosisMethod::setResult(unsigned long long id, const CHBString &result)
{
    int isChanged = 0;
    CHBMethodSession *current = session(id);
    if (current && static_cast<CHBParaString *>(current->m_resultParams.at(0))->setValueString(result)
        && markResult(id, current->m_resultParams.at(0))) {
        isChanged = 1;
        if (!current->m_resultMask.isSet(0))
            current->m_resultMask.set(0);
    }
    return isChanged;
}

void CNavRouteSegmentsMethod::initializeSession(CHBMethodSession *session)
{
    if (session) {
        CHBParaNumber *routeHandle = new CHBParaNumber((unsigned short)0, uint16Info);
        session->m_parameters.append(routeHandle);
        CHBParaNumber *size = new CHBParaNumber((unsigned short)0, uint16Info);
        session->m_parameters.append(size);
        CHBParaNumber *mode = new CHBParaNumber((unsigned char)0, uint8Info);
        session->m_parameters.append(mode);
        CHBParaStream *request = new CHBParaStream(128);
        session->m_parameters.append(request);
        CHBParaNumber *state = new CHBParaNumber((unsigned char)0, uint8Info);
        session->m_parameters.append(state);
        CHBParaStream *segments = new CHBParaStream(4019);
        session->m_parameters.append(segments);
        session->m_resultParams.reserve(4);
        session->m_resultParams.append(routeHandle);
        session->m_resultParams.append(state);
        session->m_resultParams.append(segments);
        session->m_startAckParams.reserve(5);
        session->m_startAckParams.append(routeHandle);
        session->m_startAckParams.append(size);
        session->m_startAckParams.append(mode);
        session->m_startAckParams.append(request);
        session->m_startResultAckParams.reserve(0);
        session->m_abortAckParams.reserve(0);
        session->m_resultMask.resize(4, 0);
    }
}

void CNavRouteSegmentsMethod::resetSession(CHBMethodSession *session)
{
    if (session) {
        session->m_parameters.at(0)->initialize();
        session->m_parameters.at(1)->initialize();
        session->m_parameters.at(2)->initialize();
        session->m_parameters.at(3)->initialize();
        session->m_parameters.at(4)->initialize();
        session->m_parameters.at(5)->initialize();
    }
}

int CNavRouteSegmentsMethod::setRouteHandle(unsigned long long id, unsigned short routeHandle)
{
    int isChanged = 0;
    CHBMethodSession *current = session(id);
    if (current && static_cast<CHBParaNumber *>(current->m_resultParams.at(0))->set(routeHandle)
        && markResult(id, current->m_resultParams.at(0))) {
        isChanged = 1;
        if (!current->m_resultMask.isSet(0))
            current->m_resultMask.set(0);
    }
    return isChanged;
}

int CNavRouteSegmentsMethod::setState(unsigned long long id, unsigned char state)
{
    int isChanged = 0;
    CHBMethodSession *current = session(id);
    if (current && static_cast<CHBParaNumber *>(current->m_resultParams.at(1))->set(state)
        && markResult(id, current->m_resultParams.at(1))) {
        isChanged = 1;
        if (!current->m_resultMask.isSet(1))
            current->m_resultMask.set(1);
    }
    return isChanged;
}

int CNavRouteSegmentsMethod::setSegments(unsigned long long id, const CHBMessageStream &segments)
{
    int isChanged = 0;
    CHBMethodSession *current = session(id);
    if (current && static_cast<CHBParaStream *>(current->m_resultParams.at(2))->setValue(segments)
        && markResult(id, current->m_resultParams.at(2))) {
        isChanged = 1;
        if (!current->m_resultMask.isSet(2))
            current->m_resultMask.set(2);
    }
    return isChanged;
}

void CNavMethodf7a::initializeSession(CHBMethodSession *session)
{
    if (session) {
        CHBParaStream *key = new CHBParaStream(16);
        session->m_parameters.append(key);
        CHBParaNumber *longitude = new CHBParaNumber((int)0x80000000, int32Info);
        session->m_parameters.append(longitude);
        CHBParaNumber *latitude = new CHBParaNumber((int)0x80000000, int32Info);
        session->m_parameters.append(latitude);
        CHBParaNumber *mode = new CHBParaNumber((unsigned char)0, uint8Info);
        session->m_parameters.append(mode);
        CHBParaStream *request = new CHBParaStream(128);
        session->m_parameters.append(request);
        CHBParaNumber *state = new CHBParaNumber((unsigned char)0, uint8Info);
        session->m_parameters.append(state);
        CHBParaStream *response = new CHBParaStream(4021);
        session->m_parameters.append(response);
        session->m_resultParams.reserve(3);
        session->m_resultParams.append(state);
        session->m_resultParams.append(response);
        session->m_startAckParams.reserve(6);
        session->m_startAckParams.append(key);
        session->m_startAckParams.append(longitude);
        session->m_startAckParams.append(latitude);
        session->m_startAckParams.append(mode);
        session->m_startAckParams.append(request);
        session->m_startResultAckParams.reserve(0);
        session->m_abortAckParams.reserve(0);
        session->m_resultMask.resize(3, 0);
    }
}

void CNavMethodf7a::resetSession(CHBMethodSession *session)
{
    if (session) {
        session->m_parameters.at(0)->initialize();
        session->m_parameters.at(1)->initialize();
        session->m_parameters.at(2)->initialize();
        session->m_parameters.at(3)->initialize();
        session->m_parameters.at(4)->initialize();
        session->m_parameters.at(5)->initialize();
        session->m_parameters.at(6)->initialize();
    }
}

int CNavMethodf7a::setState(unsigned long long id, unsigned char state)
{
    int isChanged = 0;
    CHBMethodSession *current = session(id);
    if (current && static_cast<CHBParaNumber *>(current->m_resultParams.at(0))->set(state)
        && markResult(id, current->m_resultParams.at(0))) {
        isChanged = 1;
        if (!current->m_resultMask.isSet(0))
            current->m_resultMask.set(0);
    }
    return isChanged;
}

int CNavMethodf7a::setResponse(unsigned long long id, const CHBMessageStream &response)
{
    int isChanged = 0;
    CHBMethodSession *current = session(id);
    if (current && static_cast<CHBParaStream *>(current->m_resultParams.at(1))->setValue(response)
        && markResult(id, current->m_resultParams.at(1))) {
        isChanged = 1;
        if (!current->m_resultMask.isSet(1))
            current->m_resultMask.set(1);
    }
    return isChanged;
}

void CNavMethodc00::initializeSession(CHBMethodSession *session)
{
    if (session) {
        CHBParaNumber *value = new CHBParaNumber((unsigned short)0, uint16Info);
        session->m_parameters.append(value);
        session->m_resultParams.reserve(2);
        session->m_resultParams.append(value);
        session->m_startAckParams.reserve(0);
        session->m_startResultAckParams.reserve(1);
        session->m_abortAckParams.reserve(0);
        session->m_resultMask.resize(2, 0);
    }
}

void CNavMethodc01::initializeSession(CHBMethodSession *session)
{
    if (session) {
        CHBParaNumber *value = new CHBParaNumber((unsigned short)0, uint16Info);
        session->m_parameters.append(value);
        session->m_resultParams.reserve(2);
        session->m_resultParams.append(value);
        session->m_startAckParams.reserve(0);
        session->m_startResultAckParams.reserve(2);
        session->m_startResultAckParams.append(value);
        session->m_abortAckParams.reserve(0);
        session->m_resultMask.resize(2, 0);
    }
}
