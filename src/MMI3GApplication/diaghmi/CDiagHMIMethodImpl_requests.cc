/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 _ZN19CSPHPersistenceDataC1Ev=0x0835cd10 _ZN19CSPHPersistenceDataD1Ev=0x0835cd58 _ZdlPv=0x0807e414 */
#include "CDiagHMIMethodImpl.h"

extern const CHBTraceInfo traceRequests __asm__("d_09d0133c");
extern const char textKey[] __asm__("s_0969f9f0");
extern const char textErrorCode[] __asm__("s_0969fa0c");
extern const char textCompleted[] __asm__("s_0969fa20");
extern const char textWriteDataRequests[] __asm__("s_0969f998");
extern const char textLanguagesRead[] __asm__("s_0969fa54");
extern const char textFirstPart[] __asm__("s_0969fa8c");
extern const char textSecondPart[] __asm__("s_0969faac");
extern const char textThirdPart[] __asm__("s_0969facc");
extern const char textReadFailed[] __asm__("s_0969fae8");
extern const char textReadError[] __asm__("s_0969fb28");
extern const char textReadDataRequests[] __asm__("s_0969fb48");
extern const char textWriteIntRequests[] __asm__("s_0969fb64");
extern const char textReadIntRequests[] __asm__("s_0969fb80");
extern const char textUnexpected[] __asm__("s_0969fb9c");
extern const bool failed __asm__("d_0969f744");
extern const bool succeeded __asm__("d_0969f745");

void CDiagHMIMethodImpl::processPPCRequests(const SPersistenceResponse &response)
{
    CHBTrace trace(&traceRequests);
    int result = response.m_result;
    result >>= 8;
    unsigned short domain = result;
    if (domain != 0) {
        releaseStreams();
        m_readIntRequests = 0;
        m_writeIntRequests = 0;
        m_writeDataRequests = 0;
        m_readDataRequests = 0;
        m_agent->cancelWriteData();
        m_agent->cancelReadData();
        m_agent->cancelWriteInt();
        m_agent->cancelReadInt();
        return;
    }
    switch (response.m_id) {
    case 0x80000002:
        switch (response.m_key) {
        case 0x20639 ... 0x2063b:
            if (trace.isEnabled(64)) {
                CHBFormatString text(textKey, response.m_nameSpace, response.m_key);
                trace.debug(text.c_str());
            }
            trace.info(textErrorCode, response.m_result);
            if (response.m_result == 0) {
                if (++m_languageResponses == 3) {
                    trace.info(textCompleted);
                    m_languageResponses = 0;
                    responseSetAllLanguages(succeeded);
                    m_writeDataRequests -= 3;
                    m_timer->stop();
                }
            }
            break;
        }
        trace.info(textWriteDataRequests, m_writeDataRequests);
        if (m_writeDataRequests == 0)
            m_agent->cancelWriteData();
        break;
    case 0x80000003:
        switch (response.m_key) {
        case 0x14002a:
            if (trace.isEnabled(64)) {
                CHBFormatString text(textKey, response.m_nameSpace, response.m_key);
                trace.debug(text.c_str());
            }
            trace.info(textErrorCode, response.m_result);
            if (response.m_result == 0) {
                trace.info(textLanguagesRead);
                CSPHPersistenceData languages;
                CSPHPersistenceData part;
                languages = response.m_data;
                char text[6] = {0};
                unsigned i;
                for (i = 0; i < 5; ++i) {
                    part.append(languages.at(i));
                    text[i] = languages.at(i);
                }
                text[i] = 0;
                trace.info(textFirstPart, text);
                m_agent->writeData(0, 0x20639, part);
                m_writeDataRequests++;
                part.resize(0, 0);
                unsigned position = 5;
                for (i = 0; i < 5; ++i) {
                    part.append(languages.at(position));
                    text[i] = languages.at(position++);
                }
                text[i] = 0;
                trace.info(textSecondPart, text);
                m_agent->writeData(0, 0x2063a, part);
                m_writeDataRequests++;
                part.resize(0, 0);
                position = 10;
                for (i = 0; i < 5; ++i) {
                    part.append(languages.at(position));
                    text[i] = languages.at(position++);
                }
                text[i] = 0;
                trace.info(textThirdPart, text);
                m_agent->writeData(0, 0x2063b, part);
                m_writeDataRequests++;
                m_timer->start(5000, 1);
            } else {
                trace.error(textReadFailed);
                trace.error(textReadError, response.m_result);
                responseSetAllLanguages(failed);
            }
            m_readDataRequests--;
            break;
        }
        trace.info(textReadDataRequests, m_readDataRequests);
        if (m_readDataRequests == 0)
            m_agent->cancelReadData();
        break;
    case 0x80000000:
        switch (response.m_key) {
        case 0x2063e:
            if (trace.isEnabled(64)) {
                CHBFormatString text(textKey, response.m_nameSpace, response.m_key);
                trace.debug(text.c_str());
            }
            trace.info(textErrorCode, response.m_result);
            responseSetPopupFlag(response.m_result);
            m_writeIntRequests--;
            break;
        case 0x1002:
            if (trace.isEnabled(64)) {
                CHBFormatString text(textKey, response.m_nameSpace, response.m_key);
                trace.debug(text.c_str());
            }
            trace.info(textErrorCode, response.m_result);
            responseSetTrafficProgramState(response.m_result);
            m_writeIntRequests--;
            break;
        case 0x1001:
            if (trace.isEnabled(64)) {
                CHBFormatString text(textKey, response.m_nameSpace, response.m_key);
                trace.debug(text.c_str());
            }
            trace.info(textErrorCode, response.m_result);
            responseSetMenuTimeOut(response.m_result);
            m_writeIntRequests--;
            break;
        case 0x1004:
            if (trace.isEnabled(64)) {
                CHBFormatString text(textKey, response.m_nameSpace, response.m_key);
                trace.debug(text.c_str());
            }
            trace.info(textErrorCode, response.m_result);
            responseSetEngineeringMenuState(response.m_result);
            m_writeIntRequests--;
            break;
        }
        trace.info(textWriteIntRequests, m_writeIntRequests);
        if (m_writeIntRequests == 0)
            m_agent->cancelWriteInt();
        break;
    case 0x80000001:
        switch (response.m_key) {
        case 0x2063e: {
            if (!m_pending.isEmpty()) {
                m_attribs->setPopupFlag(int(response.m_int));
                m_pending.clear(8);
                if (m_pending.isEmpty())
                    postInitializeAttributes();
            }
            int index = m_queues.find(13);
            if (m_queues.at(index)->m_queue.count() != 0) {
                if (trace.isEnabled(64)) {
                    CHBFormatString text(textKey, response.m_nameSpace, response.m_key);
                    trace.debug(text.c_str());
                }
                trace.info(textErrorCode, response.m_result);
                CRequest *request = m_queues.at(index)->m_queue.remove();
                activateStream(request->m_stream);
                responseGetPopupFlag(int(response.m_int), response.m_result);
                delete request;
                m_readIntRequests--;
            }
            break;
        }
        case 0x1002: {
            if (!m_pending.isEmpty()) {
                m_attribs->setTrafficProgramState(int(response.m_int));
                m_pending.clear(4);
                if (m_pending.isEmpty())
                    postInitializeAttributes();
            }
            int index = m_queues.find(11);
            if (m_queues.at(index)->m_queue.count() != 0) {
                if (trace.isEnabled(64)) {
                    CHBFormatString text(textKey, response.m_nameSpace, response.m_key);
                    trace.debug(text.c_str());
                }
                trace.info(textErrorCode, response.m_result);
                CRequest *request = m_queues.at(index)->m_queue.remove();
                activateStream(request->m_stream);
                responseGetTrafficProgramState(int(response.m_int), response.m_result);
                delete request;
                m_readIntRequests--;
            }
            break;
        }
        case 0x1001: {
            if (!m_pending.isEmpty()) {
                m_attribs->setMenuTimeOut(response.m_int);
                m_pending.clear(1);
                if (m_pending.isEmpty())
                    postInitializeAttributes();
            }
            int index = m_queues.find(17);
            if (m_queues.at(index)->m_queue.count() != 0) {
                if (trace.isEnabled(64)) {
                    CHBFormatString text(textKey, response.m_nameSpace, response.m_key);
                    trace.debug(text.c_str());
                }
                trace.info(textErrorCode, response.m_result);
                CRequest *request = m_queues.at(index)->m_queue.remove();
                activateStream(request->m_stream);
                responseGetMenuTimeOut(int(response.m_int), response.m_result);
                delete request;
                m_readIntRequests--;
            }
            break;
        }
        case 0x1004: {
            if (!m_pending.isEmpty()) {
                m_attribs->setEngineeringMenuState(int(response.m_int));
                m_pending.clear(2);
                if (m_pending.isEmpty())
                    postInitializeAttributes();
            }
            int index = m_queues.find(18);
            if (m_queues.at(index)->m_queue.count() != 0) {
                if (trace.isEnabled(64)) {
                    CHBFormatString text(textKey, response.m_nameSpace, response.m_key);
                    trace.debug(text.c_str());
                }
                trace.info(textErrorCode, response.m_result);
                CRequest *request = m_queues.at(index)->m_queue.remove();
                activateStream(request->m_stream);
                responseGetEngineeringMenuState(int(response.m_int), response.m_result);
                delete request;
                m_readIntRequests--;
            }
            break;
        }
        }
        if (m_readIntRequests == 0)
            trace.info(textReadIntRequests, m_readIntRequests);
        break;
    default:
        trace.error(textUnexpected, response.m_id);
        break;
    }
}
