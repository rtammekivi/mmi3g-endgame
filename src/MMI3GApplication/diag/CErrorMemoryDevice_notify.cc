/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CDtcListC1Ev=0x08073e7c _ZN8CDtcListC1ERKS_=0x080bbb08 _ZN8CDtcListD1Ev=0x0804d504 _ZN10CDtcBufferC1Ev=0x08c7aa10 _ZN10CDtcBufferC1Ei=0x08c7aa24 _ZN10CDtcBufferD1Ev=0x08c7aa60 _ZN18CErrorMemoryDevice13requestNotifyERK8CDtcListiiRKiRK9CHBStringS4_=0x089bcca8 _ZN18CErrorMemoryDevice15requestDenotifyERK8CDtcListiiRKiRK9CHBStringS4_=0x089bb960 */
#include "CErrorMemoryDevice.h"

extern const CHBTraceInfo denotifyTrace __asm__("d_09d08a40");
extern const CHBTraceInfo notifyTrace __asm__("d_09d08a7c");
extern const char s_denotifyExternal[] __asm__("s_0971ae54");
extern const char s_denotifyInternal[] __asm__("s_0971ae78");
extern const char s_denotifyNoClient[] __asm__("s_0971ae98");
extern const char s_denotifyCheck[] __asm__("s_0971aefc");
extern const char s_unknownExternal[] __asm__("s_0971ade0");
extern const char s_eventType[] __asm__("s_0971b0ec");
extern const char s_notifyNoClient[] __asm__("s_0971b150");
extern const char s_notifyCheck[] __asm__("s_0971b1a8");
extern const char s_unknownDtc[] __asm__("s_0971b204");

void CErrorMemoryDevice::requestDenotify(const CDtcList &dtcs, int, int, const int &, const CHBString &role, const int &idType)
{
    CHBTrace trace(&denotifyTrace);
    CDtcList removed;
    CDtcBuffer data;
    int i;
    for (i = 0; i < DTC_COUNT; i++) {
        for (int j = 0; j < m_statusClients[i].count(); j++) {
            if (m_statusClients[i].at(j) == role) {
                if (idType == 0) {
                    for (int k = 0; k < dtcs.count(); k++) {
                        const unsigned &code = dtcs.at(k);
                        if (i == m_codes.indexOf(code)) {
                            if (trace.isEnabled(64))
                                trace.debug(s_denotifyExternal, role.c_str(), m_codes.indexOf(i));
                            removed.add(i);
                            m_statusClients[i].remove(j, j);
                            break;
                        }
                    }
                } else {
                    for (int k = 0; k < dtcs.count(); k++) {
                        if (i == dtcs.at(k) || dtcs.at(k) == ALL_DTCS) {
                            if (trace.isEnabled(64))
                                trace.debug(s_denotifyInternal, role.c_str(), i);
                            removed.add(i);
                            m_statusClients[i].remove(j, j);
                            break;
                        }
                    }
                }
            }
        }
    }
    CErrorMemoryCtrlClient *client = CErrorMemoryCtrlClient::create(role.c_str(), this);
    if (!client) {
        trace.error(s_denotifyNoClient, role.c_str());
        trace.error(s_denotifyCheck);
    } else {
        for (i = 0; i < removed.count(); i++) {
            unsigned char byte = 0;
            data.write(&byte, 1, 0);
            byte = removed.at(i) >> 8;
            data.write(&byte, 1, 1);
            byte = removed.at(i);
            data.write(&byte, 1, 2);
            byte = m_codes.at(removed.at(i)) >> 16;
            data.write(&byte, 1, 3);
            byte = m_codes.at(removed.at(i)) >> 8;
            data.write(&byte, 1, 4);
            byte = m_codes.at(removed.at(i));
            data.write(&byte, 1, 5);
            const unsigned &code = removed.at(i);
            client->notifyStatus(code, data, 0, 1);
        }
        CErrorMemoryCtrlClient::release(client, this);
    }
}

void CErrorMemoryDevice::requestNotify(const CDtcList &dtcs, int, int, const int &event, const CHBString &role, const int &idType)
{
    CHBTrace trace(&notifyTrace);
    int all = 0;
    CDtcList list(dtcs);
    CDtcBuffer data(7);
    int i;
    int j;
    if (event != 1) {
        trace.info(s_eventType);
        return;
    }
    CErrorMemoryCtrlClient *client = CErrorMemoryCtrlClient::create(role.c_str(), this);
    if (!client) {
        trace.error(s_notifyNoClient, role.c_str());
        trace.error(s_notifyCheck);
        return;
    }
    for (i = 0; i < list.count(); i++) {
        if (idType == 0) {
            list.at(i) = m_codes.indexOf(list.at(i));
            if (list.at(i) == -1) {
                trace.info(s_unknownExternal);
                list.remove(i, i);
                i--;
            }
        } else {
            if (list.at(i) == ALL_DTCS)
                all = 1;
            if (list.at(i) > ALL_DTCS) {
                trace.warning(s_unknownDtc, role.c_str(), list.at(i));
                list.remove(i, i);
                i--;
            }
        }
    }
    if (all == 1) {
        list.resize(0, 0);
        for (i = 0; i < DTC_COUNT; i++) {
            bool found = false;
            for (j = 0; j < m_statusClients[i].count(); j++) {
                if (m_statusClients[i].at(j) == role) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                m_statusClients[i].add(role);
                list.add(i);
            }
        }
    } else {
        for (i = 0; i < list.count(); i++) {
            bool found = false;
            for (j = 0; j < m_statusClients[list.at(i)].count(); j++) {
                if (m_statusClients[list.at(i)].at(j) == role) {
                    found = true;
                list.remove(i, i);
                i--;
                    break;
                }
            }
            if (!found) {
                m_statusClients[list.at(i)].add(role);
            }
        }
    }
    for (i = 0; i < list.count(); i++) {
        unsigned char byte = 0;
        data.write(&byte, 1, 0);
        byte = list.at(i) >> 8;
        data.write(&byte, 1, 1);
        byte = list.at(i);
        data.write(&byte, 1, 2);
        byte = m_codes.at(list.at(i)) >> 16;
        data.write(&byte, 1, 3);
        byte = m_codes.at(list.at(i)) >> 8;
        data.write(&byte, 1, 4);
        byte = m_codes.at(list.at(i));
        data.write(&byte, 1, 5);
        const unsigned &code = m_codes.at(list.at(i));
        client->notifyStatus(code, data, 0, 1);
    }
    CErrorMemoryCtrlClient::release(client, this);
}
