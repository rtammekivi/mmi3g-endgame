/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CTIMMessageC1Ev=0x0907c250 _ZN11CTIMMessageD1Ev=0x08077774 _ZN20CTIMMessageFrequencyC1Ev=0x0907c540 */

#include "CTIMTunerPresCtrlImpl.h"

extern const CHBTraceInfo d_09d07bf4 __asm__("d_09d07bf4");
extern const char s_0970ed60[] __asm__("s_0970ed60");
extern const char s_0970ed90[] __asm__("s_0970ed90");
extern const CHBTraceInfo d_09d07bd0 __asm__("d_09d07bd0");

void CTIMTunerPresCtrl::processStatusTIMMessageList()
{
    CHBTrace trace(&d_09d07bf4);
    CTIMMessage message;
    CSPHTIMTunerStub *stub = this;
    CTIMMessageList &messages = stub->getMessageList();
    CTIMMessageListAttribute &attribute = m_device->getMessageList();
    messages.clear();
    int i;
    for (i = 0; i < attribute.count(); i++) {
        if (!attribute.getId(i) || !attribute.getLength(i))
            continue;
        message.setId(attribute.getId(i));
        message.setLengthSeconds(attribute.getLength(i) % 60u);
        message.setLengthMinutes(attribute.getLength(i) / 60u);
        message.setHour(attribute.getHour(i));
        message.setMinute(attribute.getMinute(i));
        message.setDay(attribute.getDay(i));
        message.setMonth(attribute.getMonth(i));
        message.setYear(attribute.getYear(i));
        message.setPi(attribute.getPi(i));
        message.setStation(attribute.getStation(i));
        messages.add(message);
    }
    for (i = 0; i < messages.count(); i++) {
        int first = i;
        for (int j = i + 1; j < messages.count(); j++) {
            if (messages[first].compare(messages[j]) == -1)
                first = j;
        }
        message = messages[i];
        messages[i] = messages[first];
        messages[first] = message;
    }
    printMessageList();
    stub->notify(0xc0000000);
    if (m_recordState == RECORD_RECORDING) {
        trace.info(s_0970ed60);
        m_recordState = RECORD_WAIT_FOR_STATUS;
    } else if (m_recordState == RECORD_WAIT_FOR_MESSAGE_LIST) {
        trace.info(s_0970ed90);
        updateStatus();
    }
}

void CTIMTunerPresCtrl::processStatusTIMMessageFrequencyList()
{
    CHBTrace trace(&d_09d07bd0);
    CTIMMessageFrequency frequency;
    CTIMMessageFrequencyList &frequencies = getMessageFrequencies();
    CTIMMessageFrequencyListAttribute &attribute = m_device->getMessageFrequencyList();
    frequencies.clear();
    int i;
    for (i = 0; i < attribute.count(); i++) {
        if (attribute.getId(i) != 0xff) {
            frequency.setId(attribute.getId(i));
            frequency.setFrequency(attribute.getFrequency(i));
            frequencies.add(frequency);
        }
    }
    for (i = 0; i < frequencies.count(); i++) {
        int first = i;
        for (int j = i + 1; j < frequencies.count(); j++) {
            if (frequencies[first].compare(frequencies[j]) == -1)
                first = j;
        }
        frequency = frequencies[i];
        frequencies[i] = frequencies[first];
        frequencies[first] = frequency;
    }
    CSPHTIMTunerEngineeringStub::notify(0xc0000000);
}
