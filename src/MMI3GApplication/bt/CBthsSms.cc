/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8SABEntryC1Ev=0x085bf2b0 _ZN8SABEntryD1Ev=0x085bd820 _ZN9SABNumberC1Ev=0x085bd1a8 _ZN9SABNumberD1Ev=0x085bd210 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringaSERKS_=0x080641d0 _ZN9CHBStringaSEPKc=0x0806a1b8 _ZN9CHBStringpLERKS_=0x0806a1f4 _ZN12CBthsIntListC1Ev=0x08073e7c _ZN12CBthsIntListD1Ev=0x0804d504 _ZN15CBthsStringListC1Ev=0x080642b0 _ZN15CBthsStringListD1Ev=0x0804d4b0 _ZN14SCategoryListsC1Ev=0x088393a0 _ZN14SCategoryListsD1Ev=0x0882c4e0 _ZN13SCategoryListC1ERKS_=0x0882cb0c _ZN13SCategoryListD1Ev=0x0882c4b8 _ZN12SABViewEntryC1ERKS_=0x08837ef0 _ZN10SBookEntryC1Ev=0x08837b9c _ZN10SBookEntryD1Ev=0x08839334 _ZN14SSmsStatusListC1Ev=0x08832c80 _ZN14SSmsStatusListD1Ev=0x088341fc _ZN15SSmsStorageListC1ERKS_=0x088343e4 _ZN15SSmsStorageListD1Ev=0x08834018 memset=0x0804b7cc */
#include "CBthsHmiCtrlClass.h"

extern "C" void *memset(void *, int, unsigned);

extern const CHBTraceInfo traceChanged __asm__("d_09cfd160");
extern const char msgChanged[] __asm__("s_09661e20");

void CBthsSms::informationChanged(const int &change, const int &, int index, const int &status,
                                  const CHBString &number, const CHBString &text)
{
    CHBTrace trace(&traceChanged);
    trace.info(msgChanged, change, index, status);
    CBthsStringList numbers;
    CBthsIntList indices;
    CBthsStringList texts;
    SSmsStatusList states;
    indices.append(int(index));
    texts.append(text);
    if (change != 3) {
        numbers.append(number);
        switch (status) {
        case 1:
            states.append(0);
            break;
        case 2:
            states.append(1);
            break;
        case 3:
            states.append(3);
            break;
        case 4:
            states.append(2);
            if (m_sending) {
                if (m_ctrl->m_access.api())
                    m_ctrl->m_access.api()->respSmsSend(index, 1, m_ctrl->m_request.m_userData);
                m_sentIndex = 0;
                m_ctrl->endRequest();
            } else {
                m_sentIndex = index;
            }
            break;
        default:
            states.append(4);
            break;
        }
        if (change == 0) {
            if (m_ctrl->m_access.api())
                m_ctrl->m_access.api()->eventSmsReceived(index, 0);
        }
        if (m_ctrl->m_access.api())
            m_ctrl->m_access.api()->eventSmsChanged(0, numbers.count(), indices, numbers, texts, states);
    } else {
        if (m_ctrl->m_access.api())
            m_ctrl->m_access.api()->eventSmsDeleted(0, indices.count(), indices);
    }
}

extern const CHBTraceInfo traceReadStorages __asm__("d_09cfd2e0");
extern const char msgReadStorages[] __asm__("s_09661c38");
extern const char msgStorage[] __asm__("s_09661c5c");
extern const char msgNotAvailable[] __asm__("s_09661ca4");
extern const char msgNotValid[] __asm__("s_09661ce8");

int CBthsSms::readStorages()
{
    CHBTrace trace(&traceReadStorages);
    if (trace.isEnabled(64))
        trace.debug(msgReadStorages, m_ctrl->bthsId());
    int result = 1;
    SApiSmsStorage storages[3];
    memset(storages, 0, sizeof(storages));
    storages[1].m_location = result;
    storages[2].m_location = 2;
    const CSmsData &data = *m_stub.m_data;
    if (data.storagesState() == 2) {
        SSmsStorageList list(data.m_storages);
        int i = 0;
        while (i < list.count() && list[i].m_location != 1) {
            i++;
            if (trace.isEnabled(64)) {
                const SSmsStorage &storage = list[i];
                trace.debug(msgStorage, m_ctrl->bthsId(), i, storage.m_location);
            }
        }
        if (i < list.count()) {
            for (unsigned j = 0; j < 3; j++) {
                storages[j].m_used = list[i].m_used;
                storages[j].m_total = list[i].m_total;
            }
        } else {
            result = 14;
            if (trace.isEnabled(64))
                trace.debug(msgNotAvailable, m_ctrl->bthsId());
        }
    } else {
        result = 14;
        if (trace.isEnabled(64))
            trace.debug(msgNotValid, m_ctrl->bthsId());
    }
    if (m_ctrl->m_access.api()) {
        int userData = m_ctrl->m_request.m_userData;
        m_ctrl->m_access.api()->respSmsReadStorages(3, storages, result, userData);
    }
    m_ctrl->endRequest();
    return 1;
}

extern const CHBTraceInfo traceGetList __asm__("d_09cfd1c0");
extern const char msgGetList[] __asm__("s_09661e64");
extern const char msgSetRead[] __asm__("s_09661e88");

void CBthsSms::responseGetList(const int &, const SSmsPduList &messages)
{
    CHBTrace trace(&traceGetList);
    if (trace.isEnabled(64))
        trace.debug(msgGetList, m_ctrl->bthsId());
    CBthsStringList numbers;
    CBthsIntList indices;
    CBthsStringList texts;
    SSmsStatusList states;
    if (m_request == 3) {
        int i = 0;
        while (i < messages.count() && messages[i].m_index != m_index)
            i++;
        if (i < messages.count()) {
            numbers.append(messages[i].m_number);
            texts.append(messages[i].m_text);
            indices.append(int(messages[i].m_index));
            switch (messages[i].m_status) {
            case 1:
                states.append(0);
                break;
            case 2:
                states.append(1);
                break;
            case 3:
                states.append(3);
                break;
            case 4:
                states.append(2);
                break;
            default:
                states.append(4);
                break;
            }
            if (m_markRead) {
                int index = messages[i].m_index;
                m_unread.append(index);
            }
        }
    } else {
        for (int i = 0; i < messages.count(); i++) {
            if (m_statusFilter == 0 || m_statusFilter == messages[i].m_status) {
                numbers.append(messages[i].m_number);
                indices.append(int(messages[i].m_index));
                texts.append(messages[i].m_text);
                switch (messages[i].m_status) {
                case 1:
                    states.append(0);
                    break;
                case 2:
                    states.append(1);
                    break;
                case 3:
                    states.append(3);
                    break;
                case 4:
                    states.append(2);
                    break;
                default:
                    states.append(4);
                    break;
                }
                if (m_markRead) {
                    int index = messages[i].m_index;
                    m_unread.append(index);
                }
            }
        }
    }
    if (m_ctrl->m_access.api()) {
        int userData = m_ctrl->m_request.m_userData;
        m_ctrl->m_access.api()->respSmsReadList(0, numbers.count(), indices, numbers, texts, states, 1, userData);
    }
    if (m_markRead && m_unread.count() > 0) {
        m_stub.setRead(m_unread.last());
        if (trace.isEnabled(64))
            trace.debug(msgSetRead, m_ctrl->bthsId(), m_unread.last());
    }
    m_ctrl->endRequest();
    m_request = 0;
}
