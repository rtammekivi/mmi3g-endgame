/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/timemanager */
/* asmtree-syms: _ZN8CVMValueC1Ev=0x0807dd08 _ZN8CVMValueD1Ev=0x0807d524 _ZN7CEvTimeD1Ev=0x08084da2 _ZN19CMapScrollFrameRateC1EPv=0x0856d734 _ZN19CMapScrollFrameRateD1Ev=0x0856d794 _ZN22CMapScrollTimeIntervalC1EPv=0x0856d83c _ZN22CMapScrollTimeIntervalD1Ev=0x0856d89c _ZN16CMapScrollSpeed1C1EPv=0x0856d944 _ZN16CMapScrollSpeed1D1Ev=0x0856d9a4 _ZN16CMapScrollSpeed2C1EPv=0x0856da4c _ZN16CMapScrollSpeed2D1Ev=0x0856daac _ZN16CMapScrollSpeed3C1EPv=0x0856db54 _ZN16CMapScrollSpeed3D1Ev=0x0856dbb4 _ZN14CMapScrollModeC1EPv=0x0856dc5c _ZN14CMapScrollModeD1Ev=0x0856dcb8 */
#include "CMapScrollSettings.h"

enum { FLAGS_NONE = 0, PRIORITY_NORMAL = 3, DATA_ALL = 255 };

void CMapScrollSettings::store()
{
    if (m_listener) {
        CVMValue value;
        pack(value.m_data, m_frameRate);
        send((unsigned char)m_frameRate.id(), m_frameRate.time(), value, FLAGS_NONE, PRIORITY_NORMAL);
        value.clear();
        pack(value.m_data, m_timeInterval);
        send((unsigned char)m_timeInterval.id(), m_timeInterval.time(), value, FLAGS_NONE, PRIORITY_NORMAL);
        value.clear();
        pack(value.m_data, m_speed1);
        send((unsigned char)m_speed1.id(), m_speed1.time(), value, FLAGS_NONE, PRIORITY_NORMAL);
        value.clear();
        pack(value.m_data, m_speed2);
        send((unsigned char)m_speed2.id(), m_speed2.time(), value, FLAGS_NONE, PRIORITY_NORMAL);
        value.clear();
        pack(value.m_data, m_speed3);
        send((unsigned char)m_speed3.id(), m_speed3.time(), value, FLAGS_NONE, PRIORITY_NORMAL);
        value.clear();
        pack(value.m_data, m_mode);
        send((unsigned char)m_mode.id(), m_mode.time(), value, FLAGS_NONE, PRIORITY_NORMAL);
        value.clear();
    }
}

void CMapScrollSettings::onData(const unsigned char &id, const CInterfaceVersion &version, CHBDataStream *data)
{
    if (id == m_frameRate.id()) {
        if (m_frameRate.accepts(id, version)) {
            *data >> m_frameRate;
            if (m_listener)
                m_listener->onFrameRateChanged();
        } else if (version.major() == 0 && version.minor() == 0 && data->size() == 0) {
            m_frameRate = CMapScrollFrameRate(this);
            if (m_listener)
                m_listener->onFrameRateChanged();
        }
    }
    if (id == m_timeInterval.id()) {
        if (m_timeInterval.accepts(id, version)) {
            *data >> m_timeInterval;
            if (m_listener)
                m_listener->onTimeIntervalChanged();
        } else if (version.major() == 0 && version.minor() == 0 && data->size() == 0) {
            m_timeInterval = CMapScrollTimeInterval(this);
            if (m_listener)
                m_listener->onTimeIntervalChanged();
        }
    }
    if (id == m_speed1.id()) {
        if (m_speed1.accepts(id, version)) {
            *data >> m_speed1;
            if (m_listener)
                m_listener->onSpeed1Changed();
        } else if (version.major() == 0 && version.minor() == 0 && data->size() == 0) {
            m_speed1 = CMapScrollSpeed1(this);
            if (m_listener)
                m_listener->onSpeed1Changed();
        }
    }
    if (id == m_speed2.id()) {
        if (m_speed2.accepts(id, version)) {
            *data >> m_speed2;
            if (m_listener)
                m_listener->onSpeed2Changed();
        } else if (version.major() == 0 && version.minor() == 0 && data->size() == 0) {
            m_speed2 = CMapScrollSpeed2(this);
            if (m_listener)
                m_listener->onSpeed2Changed();
        }
    }
    if (id == m_speed3.id()) {
        if (m_speed3.accepts(id, version)) {
            *data >> m_speed3;
            if (m_listener)
                m_listener->onSpeed3Changed();
        } else if (version.major() == 0 && version.minor() == 0 && data->size() == 0) {
            m_speed3 = CMapScrollSpeed3(this);
            if (m_listener)
                m_listener->onSpeed3Changed();
        }
    }
    if (id == m_mode.id()) {
        if (m_mode.accepts(id, version)) {
            *data >> m_mode;
            if (m_listener)
                m_listener->onModeChanged();
        } else if (version.major() == 0 && version.minor() == 0 && data->size() == 0) {
            m_mode = CMapScrollMode(this);
            if (m_listener)
                m_listener->onModeChanged();
        }
    }
    if (id == 0 && version.major() == 0 && version.minor() == 0 && m_listener)
        m_listener->onNoData();
    if (m_listener)
        m_listener->onData(id, version, data);
    if (id == DATA_ALL && version.major() == 0 && version.minor() == 0 && m_listener)
        m_listener->onAllData();
}
