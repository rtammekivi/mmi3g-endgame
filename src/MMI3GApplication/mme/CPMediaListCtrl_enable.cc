/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPMediaListCtrl.h"

extern const CHBTraceInfo traceEnable __asm__("d_09cf77e0");
extern const char sEnable[] __asm__("s_095e7968");
extern const char sDisable[] __asm__("s_095e7988");

enum { NAMESPACE_IOC = 3 };
enum { KEY_CABLE_CODE = 36, KEY_AUX_CODE = 0x140028 };
enum { MODEL_EVENT_0 = 0x80000000, MODEL_EVENT_1 = 0x80000001 };
enum {
    MODEL_STATE_0 = 0xc0000000,
    MODEL_STATE_1 = 0xc0000001,
    MODEL_STATE_2 = 0xc0000002,
    MODEL_STATE_3 = 0xc0000003,
    MODEL_STATE_4 = 0xc0000004,
    MODEL_STATE_5 = 0xc0000005,
    MODEL_STATE_8 = 0xc0000008
};

void CPMediaListCtrl::requestSetEnabled(const int &enabled)
{
    CHBTrace trace(&traceEnable);
    if (m_enabled != enabled) {
        if (enabled == 1) {
            trace.info(sEnable);
            m_syncs.setEnabled(1);
            m_hardware->attach(MODEL_EVENT_1, &m_hardwareListener);
            m_mediastore->attach(MODEL_EVENT_1, &m_mediastoreListener);
            m_mediastore->attach(MODEL_STATE_4, &m_mediastoreListener);
            m_rip->attach(MODEL_EVENT_0, &m_ripListener);
            m_player->attach(MODEL_EVENT_0, &m_playerListener);
            m_player->attach(MODEL_EVENT_1, &m_playerListener);
            m_zone->attach(MODEL_STATE_8, &m_zoneListener);
            m_mediastoreTimer.enable(MODEL_STATE_0);
            m_mediastoreTimer.enable(MODEL_STATE_2);
            m_syncTimer.enable(MODEL_STATE_4);
            m_syncTimer.enable(MODEL_STATE_1);
            m_syncTimer.enable(MODEL_STATE_5);
            m_notifier.setNotification(MODEL_STATE_2, 1);
            m_notifier.setNotification(MODEL_STATE_0, 1);
            m_notifier.setNotification(MODEL_STATE_3, 1);
            m_query.start();
            m_hardware->request(NAMESPACE_IOC, KEY_AUX_CODE);
            m_hardware->request(NAMESPACE_IOC, KEY_CABLE_CODE);
            requestSlots();
            requestMediastores();
        } else {
            trace.info(sDisable);
            m_query.stop();
            m_hardware->detach(&m_hardwareListener);
            m_mediastore->detach(&m_mediastoreListener);
            m_rip->detach(&m_ripListener);
            m_player->detach(&m_playerListener);
            m_zone->detach(&m_zoneListener);
            m_mediastoreTimer.disable();
            m_syncTimer.disable();
            m_notifier.setNotification(MODEL_STATE_2, 0);
            m_notifier.setNotification(MODEL_STATE_0, 0);
            m_syncs.setEnabled(0);
            m_queries.clear();
            m_devices.clear();
            m_media.clear();
            notify(MODEL_STATE_4);
            notify(MODEL_STATE_2);
            notify(MODEL_STATE_0);
        }
        onEnabled(enabled);
    }
}
