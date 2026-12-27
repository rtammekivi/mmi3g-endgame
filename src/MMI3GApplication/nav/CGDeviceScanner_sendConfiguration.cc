/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 */
#include "CGApplicationMonitor.h"

unsigned char hbMostInstanceId() __asm__("FUN_092176e8");
CHBString &toString(const CHBMessageStream &stream, CHBString &text) __asm__("FUN_0807d6fc");

extern const CHBTraceInfo traceSendConfiguration __asm__("d_09d0fde8");
extern const char s_stateNotOk[] __asm__("s_09854ecc");
extern const char s_stateOk[] __asm__("s_09854ee8");
extern const char s_state[] __asm__("s_09854f00");

enum { FBLOCK_NETWORK_MASTER = 2, FUNCTION_CONFIGURATION = 0xa00, OP_STATUS = 12, BROADCAST = 0x3c8 };
enum { CONFIGURATION_NOT_OK, CONFIGURATION_OK, CONFIGURATION_INVALID, CONFIGURATION_NEW };
enum { MAX_DEVICE_ID = 0xefff, DEVICES_PER_MESSAGE = 4 };

void CGDeviceScanner::sendConfiguration(int state, const CHBMOSTServiceAddressList &services)
{
    CHBTrace trace(&traceSendConfiguration);
    CHBMessageStream stream;
    unsigned short i;
    unsigned char count;
    unsigned char instance = hbMostInstanceId();
    unsigned char configuration = state;
    if (m_state != STATE_OFF) {
        unsigned short target = m_nodeCount > 1 ? BROADCAST : 0;
        switch (configuration) {
        case CONFIGURATION_NOT_OK: {
            trace.info(s_stateNotOk, target);
            m_isConfigurationOk = 0;
            m_isRegistryEmpty = 0;
            unsigned char size = stream.write(&configuration, 1);
            m_netService->sendMessage(target, FBLOCK_NETWORK_MASTER, instance, FUNCTION_CONFIGURATION, OP_STATUS, size, streamBytes(&stream));
            m_netService->setConfigurationState(CONFIGURATION_NOT_OK);
            break;
        }
        case CONFIGURATION_OK:
            if (m_state == STATE_COMPLETE) {
                m_isConfigurationOk = 1;
                m_isRegistryEmpty = 0;
                if (m_nodeCount != 1) {
                    m_information->transceiver()->resetAllocation(m_information);
                    m_isAllocationChanged = 0;
                }
                unsigned char size = stream.write(&configuration, 1);
                trace.info(s_stateOk, target);
                m_netService->sendMessage(target, FBLOCK_NETWORK_MASTER, instance, FUNCTION_CONFIGURATION, OP_STATUS, size, streamBytes(&stream));
                setConfigurationOk();
                m_diagnostics->updateConfiguration(state);
                if (m_nodeCount != 1) {
                    m_netService->setConfigurationState(CONFIGURATION_OK);
                    m_netService->setRegistryValid(1);
                }
            }
            break;
        case CONFIGURATION_INVALID:
            if (canSendDevices()) {
                if (m_nodeCount != 1 && m_isAllocationChanged == 1) {
                    m_information->transceiver()->resetAllocation(m_information);
                    m_isAllocationChanged = 0;
                }
                count = 0;
                m_information->dispatcher()->removeServices(services);
                stream.write(&configuration, 1);
                for (i = 0; i < services.count(); i++) {
                    unsigned char bytes[2];
                    const unsigned short &key = const_cast<CHBMOSTServiceAddressList &>(services).at(i).m_fblockKey;
                    if (key <= MAX_DEVICE_ID) {
                        bytes[0] = key >> 8;
                        bytes[1] = key;
                        stream.write(bytes, 2);
                        count++;
                    }
                    if (count == DEVICES_PER_MESSAGE) {
                        m_isRegistryEmpty = 0;
                        CHBString text;
                        toString(stream, text);
                        trace.info(s_state, target, text.c_str());
                        unsigned short size = stream.m_size;
                        m_netService->sendMessage(target, FBLOCK_NETWORK_MASTER, instance, FUNCTION_CONFIGURATION, OP_STATUS, size, streamBytes(&stream));
                        m_netService->setConfigurationState(CONFIGURATION_INVALID);
                        m_diagnostics->updateConfiguration(state);
                        stream.m_size = 0;
                        count = 0;
                        stream.write(&configuration, 1);
                    }
                }
                if ((unsigned)stream.m_size > 1) {
                    m_isRegistryEmpty = 0;
                    CHBString text;
                    toString(stream, text);
                    trace.info(s_state, target, text.c_str());
                    unsigned short size = stream.m_size;
                    m_netService->sendMessage(target, FBLOCK_NETWORK_MASTER, instance, FUNCTION_CONFIGURATION, OP_STATUS, size, streamBytes(&stream));
                    m_netService->setConfigurationState(CONFIGURATION_INVALID);
                    m_diagnostics->updateConfiguration(state);
                }
            }
            break;
        case CONFIGURATION_NEW:
            if (canSendDevices()) {
                count = 0;
                stream.write(&configuration, 1);
                if (m_nodeCount != 1 && m_isAllocationChanged == 1) {
                    m_information->transceiver()->resetAllocation(m_information);
                    m_isAllocationChanged = 0;
                }
                for (i = 0; i < services.count(); i++) {
                    const unsigned short &key = const_cast<CHBMOSTServiceAddressList &>(services).at(i).m_fblockKey;
                    if (key <= MAX_DEVICE_ID) {
                        unsigned char bytes[2];
                        bytes[0] = key >> 8;
                        bytes[1] = key;
                        stream.write(bytes, 2);
                        count++;
                    }
                    if (count == DEVICES_PER_MESSAGE) {
                        m_isRegistryEmpty = 0;
                        CHBString text;
                        toString(stream, text);
                        trace.info(s_state, target, text.c_str());
                        unsigned short size = stream.m_size;
                        m_netService->sendMessage(target, FBLOCK_NETWORK_MASTER, instance, FUNCTION_CONFIGURATION, OP_STATUS, size, streamBytes(&stream));
                        m_netService->setConfigurationState(CONFIGURATION_NEW);
                        m_diagnostics->updateConfiguration(state);
                        count = 0;
                        stream.m_size = 0;
                        stream.write(&configuration, 1);
                    }
                }
                if (services.count() == 0 || count != 0) {
                    m_isRegistryEmpty = 0;
                    CHBString text;
                    toString(stream, text);
                    trace.info(s_state, target, text.c_str());
                    unsigned short size = stream.m_size;
                    m_netService->sendMessage(target, FBLOCK_NETWORK_MASTER, instance, FUNCTION_CONFIGURATION, OP_STATUS, size, streamBytes(&stream));
                    m_netService->setConfigurationState(CONFIGURATION_NEW);
                    m_diagnostics->updateConfiguration(state);
                    if (services.count() == 0)
                        m_diagnostics->updateDevices();
                }
            }
            break;
        }
        if (state != CONFIGURATION_NOT_OK && (m_state == STATE_VALIDATING || m_state == STATE_COMPLETE) && m_isTimerPending == 1) {
            m_rescanTimer.stop();
            m_rescanTimer.start(1, 1);
            m_isTimerPending = 0;
        }
    }
}
