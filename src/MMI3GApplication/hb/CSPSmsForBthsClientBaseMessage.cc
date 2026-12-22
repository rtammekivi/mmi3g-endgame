/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CSPSmsForBthsClientBase.h"

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

extern const char sourceFile[] __asm__("s_096eaa18");

void CSPSmsForBthsClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(172, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    int value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = m_broker->m_availableState;
            smsServiceChanged(m_broker->m_available, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x3:
            vf11(id);
            break;
        case 0x0:
            vf4(id);
            break;
        case 0x1:
            vf6(id);
            break;
        case 0x2:
            vf8(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        bool handled = false;
        switch ((unsigned)code) {
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_errorState;
                const int &first = m_broker->m_error;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_itemsState;
                const CSmsItemList &second = m_broker->items();
                valid = valid && secondState == 2;
                if (valid) {
                    responseList(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_errorState;
                const int &first = m_broker->m_error;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_referenceState;
                const int &second = m_broker->m_reference;
                valid = valid && secondState == 2;
                if (valid) {
                    responseMessageSent(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_changeState;
                const int &first = m_broker->m_change;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_storageState;
                const int &second = m_broker->m_storage;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_indexState;
                const int *const &third = m_broker->m_index;
                valid = valid && thirdState == 2;
                int fourthState = m_broker->m_statusState;
                const int &fourth = m_broker->m_status;
                valid = valid && fourthState == 2;
                int fifthState = m_broker->m_dataState;
                const CHBString &fifth = m_broker->data();
                valid = valid && fifthState == 2;
                int sixthState = m_broker->m_nameState;
                const CHBString &sixth = m_broker->name();
                valid = valid && sixthState == 2;
                if (valid) {
                    entryChanged(first, second, *third, fourth, fifth, sixth);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_errorState;
                const int &first = m_broker->m_error;
                valid = valid && firstState == 2;
                if (valid) {
                    vf7(first);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_errorState;
                const int &first = m_broker->m_error;
                valid = valid && firstState == 2;
                if (valid) {
                    vf9(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf13(code);
        break;
    }
}
