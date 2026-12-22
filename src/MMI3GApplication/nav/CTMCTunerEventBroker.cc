/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 memcpy=0x08049910 */
#include "CTMCTunerEventBroker.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char setNotificationsText[] __asm__("s_09409478");
extern const char deleteNotificationsText[] __asm__("s_094094ac");
extern const char activateText[] __asm__("s_094094e4");
extern const char brokerFile[] __asm__("s_0940955c");

int CTmcFilterFunction::setMode(int record, int mode)
{
    int changed = setRecord44((CHBValueParameterList *)&m_modes, record, mode);
    if (!m_setMask.isSet(record * m_recordWidth) && changed)
        m_setMask.set(record * m_recordWidth);
    return changed;
}

int CTmcFilterFunction::setQuality(int record, int quality)
{
    int changed = setRecord40((CHBValueParameterList *)&m_qualities, record, (unsigned char)quality);
    if (!m_setMask.isSet(record * m_recordWidth + 3) && changed)
        m_setMask.set(record * m_recordWidth + 3);
    return changed;
}

void CTMCTunerEventBroker::setNotifications(CTMCTunerFblock *tuner)
{
    if (tuner->isConnected()) {
        tuner->setNotifications(514, 515, 516, 517);
        tuner->statusFunction()->setNotification();
        m_logger.info(2, setNotificationsText, tuner->address());
    }
}

void CTMCTunerEventBroker::deleteNotifications(CTMCTunerFblock *tuner)
{
    if (tuner->isConnected()) {
        tuner->clearNotifications(514, 515, 516, 517);
        tuner->statusFunction()->clearNotification();
        m_logger.info(2, deleteNotificationsText, tuner->address());
    }
}

void CTMCTunerEventBroker::activate(CTMCTunerFblock *tuner)
{
    m_tuner = tuner;
    if (tuner)
        m_logger.info(2, activateText, tuner->address());
}

void CTMCTunerEventBroker::onData()
{
    if (m_tuner) {
        const CHBMessageStream &data = m_tuner->dataFunction()->m_data.value();
        updateData(data);
    }
}

void CTMCTunerEventBroker::requestSelectionFilter(const unsigned char &index, const CTmcSelectionFilter &filter)
{
    activateRequests();
    if (m_tuner) {
        CTmcFilterFunction *function = m_tuner->filterFunction();
        if (m_tuner->isConnected()) {
            function->setMode(index, filter.m_mode);
            function->setIdentification(index, filter.m_identification);
            function->setQuality(index, filter.m_24);
            CHBMessageStream data;
            writeFilterData((int *)&data + 1, filter.m_data);
            function->setData(index, data);
            function->startNotificationCheck();
        }
    }
}

void CTMCTunerEventBroker::requestSwitch(const int &on)
{
    activateRequests();
    if (m_tuner) {
        CTmcSwitchFunction *function = m_tuner->switchFunction();
        if (m_tuner->isConnected()) {
            function->set(on);
            function->startNotificationCheck();
        }
    }
}

void copyTmcSelectionFilters(CTmcSelectionFilter *destination, const CTmcSelectionFilter *source, int count)
{
    if ((destination == 0 || source == 0 || count < 0) != 0) {
        hbAssertFailed(51, brokerFile);
        return;
    }
    while (count-- > 0)
        destination[count] = source[count];
}
