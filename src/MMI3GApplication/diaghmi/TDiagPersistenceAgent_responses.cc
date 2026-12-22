/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20SPersistenceResponseC1Ev=0x088cb534 _ZN20SPersistenceResponseD1Ev=0x088cb4f0 */
#include "CDiagHMIMethodImpl.h"

template <class T, class V> static inline int copy(int validity, T &to, const V &from)
{
    to = from;
    return validity;
}

extern const CHBTraceInfo traceFlushSQLinFlash __asm__("d_09d01390");
extern const CHBTraceInfo traceReadString __asm__("d_09d0139c");
extern const CHBTraceInfo traceWriteString __asm__("d_09d013a8");
extern const CHBTraceInfo traceReadInt __asm__("d_09d013b4");
extern const CHBTraceInfo traceWriteInt __asm__("d_09d013c0");
extern const CHBTraceInfo traceReadBuffer __asm__("d_09d013cc");
extern const CHBTraceInfo traceWriteBuffer __asm__("d_09d013d8");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d013f0");

void TDiagPersistenceAgent::handleWriteBufferResponse()
{
    CHBTrace trace(&traceWriteBuffer);
    SPersistenceResponse response;
    response.m_id = 0x80000002;
    bool valid = true;
    int validity = copy(m_broker->m_resultValidity, response.m_result, m_broker->result());
    valid = valid && validity == 2;
    validity = copy(m_broker->m_keyValidity, response.m_key, m_broker->key());
    valid = valid && validity == 2;
    validity = copy(m_broker->m_nameSpaceValidity, response.m_nameSpace, m_broker->nameSpace());
    valid = valid && validity == 2;
    if (!valid)
        response.m_result = 0x201;
    respond(response);
}

void TDiagPersistenceAgent::handleReadBufferResponse()
{
    CHBTrace trace(&traceReadBuffer);
    SPersistenceResponse response;
    response.m_id = 0x80000003;
    bool valid = true;
    int validity = copy(m_broker->m_resultValidity, response.m_result, m_broker->result());
    valid = valid && validity == 2;
    validity = copy(m_broker->m_keyValidity, response.m_key, m_broker->key());
    valid = valid && validity == 2;
    validity = copy(m_broker->m_nameSpaceValidity, response.m_nameSpace, m_broker->nameSpace());
    valid = valid && validity == 2;
    validity = copy(m_broker->m_dataValidity, response.m_data, m_broker->data());
    valid = valid && validity == 2;
    if (!valid)
        response.m_result = 0x201;
    respond(response);
}

void TDiagPersistenceAgent::handleWriteIntResponse()
{
    CHBTrace trace(&traceWriteInt);
    SPersistenceResponse response;
    response.m_id = 0x80000000;
    bool valid = true;
    int validity = copy(m_broker->m_resultValidity, response.m_result, m_broker->result());
    valid = valid && validity == 2;
    validity = copy(m_broker->m_keyValidity, response.m_key, m_broker->key());
    valid = valid && validity == 2;
    validity = copy(m_broker->m_nameSpaceValidity, response.m_nameSpace, m_broker->nameSpace());
    valid = valid && validity == 2;
    if (!valid)
        response.m_result = 0x201;
    respond(response);
}

void TDiagPersistenceAgent::handleReadIntResponse()
{
    CHBTrace trace(&traceReadInt);
    SPersistenceResponse response;
    response.m_id = 0x80000001;
    bool valid = true;
    int validity = copy(m_broker->m_resultValidity, response.m_result, m_broker->result());
    valid = valid && validity == 2;
    validity = copy(m_broker->m_keyValidity, response.m_key, m_broker->key());
    valid = valid && validity == 2;
    validity = copy(m_broker->m_nameSpaceValidity, response.m_nameSpace, m_broker->nameSpace());
    valid = valid && validity == 2;
    validity = copy(m_broker->m_intValidity, response.m_int, m_broker->intValue());
    valid = valid && validity == 2;
    if (!valid)
        response.m_result = 0x201;
    respond(response);
}

void TDiagPersistenceAgent::handleWriteStringResponse()
{
    CHBTrace trace(&traceWriteString);
    SPersistenceResponse response;
    response.m_id = 0x80000004;
    bool valid = true;
    int validity = copy(m_broker->m_resultValidity, response.m_result, m_broker->result());
    valid = valid && validity == 2;
    validity = copy(m_broker->m_keyValidity, response.m_key, m_broker->key());
    valid = valid && validity == 2;
    validity = copy(m_broker->m_nameSpaceValidity, response.m_nameSpace, m_broker->nameSpace());
    valid = valid && validity == 2;
    if (!valid)
        response.m_result = 0x201;
    respond(response);
}

void TDiagPersistenceAgent::handleReadStringResponse()
{
    CHBTrace trace(&traceReadString);
    SPersistenceResponse response;
    response.m_id = 0x80000005;
    bool valid = true;
    int validity = copy(m_broker->m_resultValidity, response.m_result, m_broker->result());
    valid = valid && validity == 2;
    validity = copy(m_broker->m_keyValidity, response.m_key, m_broker->key());
    valid = valid && validity == 2;
    validity = copy(m_broker->m_nameSpaceValidity, response.m_nameSpace, m_broker->nameSpace());
    valid = valid && validity == 2;
    validity = copy(m_broker->m_stringValidity, response.m_string, m_broker->string());
    valid = valid && validity == 2;
    if (!valid)
        response.m_result = 0x201;
    respond(response);
}

void TDiagPersistenceAgent::handleFlushSQLinFlashResponse()
{
    CHBTrace trace(&traceFlushSQLinFlash);
    SPersistenceResponse response;
    response.m_id = 0x8000000d;
    bool valid = true;
    int validity = copy(m_broker->m_resultValidity, response.m_result, m_broker->result());
    valid = valid && validity == 2;
    if (!valid)
        response.m_result = 0x201;
    respond(response);
}

void TDiagPersistenceAgent::processEvent(CPersistenceMessage *msg)
{
    CHBTrace trace(&traceProcessEvent);
    if (!m_broker) {
        hbAssertFailed(342, fileName);
    } else {
        int result = msg->m_result;
        int id = msg->m_id;
        switch (id) {
        case 0x80000002:
            if (result == 0x200 || result == 0x201)
                handleWriteBufferResponse();
            else
                handleAllErrors(result, id);
            break;
        case 0x80000003:
            if (result == 0x200 || result == 0x201)
                handleReadBufferResponse();
            else
                handleAllErrors(result, id);
            break;
        case 0x80000000:
            if (result == 0x200 || result == 0x201)
                handleWriteIntResponse();
            else
                handleAllErrors(result, id);
            break;
        case 0x80000001:
            if (result == 0x200 || result == 0x201)
                handleReadIntResponse();
            else
                handleAllErrors(result, id);
            break;
        case 0x80000004:
            if (result == 0x200 || result == 0x201)
                handleWriteStringResponse();
            else
                handleAllErrors(result, id);
            break;
        case 0x80000005:
            if (result == 0x200 || result == 0x201)
                handleReadStringResponse();
            else
                handleAllErrors(result, id);
            break;
        case 0x8000000d:
            if (result == 0x200 || result == 0x201)
                handleFlushSQLinFlashResponse();
            else
                handleAllErrors(result, id);
            break;
        }
    }
}
