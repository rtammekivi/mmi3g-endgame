/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CAudioMediumListC1ERKS_=0x085d6224 _ZN16CAudioMediumListD1Ev=0x085d4978 _ZN12CAudioMediumC1Ev=0x085d42fc _ZN9CHBStringD1Ev=0x08077774 memset=0x0804b7cc */
#include "CGAudioManagementFiles.h"

extern "C" void *memset(void *data, int value, unsigned size);

extern const CHBTraceInfo traceUpdateMedia __asm__("d_09ce1a44");
extern const char sMedium[] __asm__("s_0958e258");
extern const char sDeliverInit[] __asm__("s_0958e2a8");
extern const char sUnreadableDisk[] __asm__("s_0958e2c0");
extern const char sEmpty[] __asm__("s_0958d9f4");

void CGAudioManagementDevCtrl::updateMediaList()
{
    CHBTrace trace(&traceUpdateMedia);
    if (m_player != 0) {
        CAudioMediumList oldMedia(m_media);
        int oldCount = m_media.count();
        m_media.removeAll();
        int countContents = m_player->contents()->m_count;
        for (int i = 0; i < m_player->changer()->m_countMedia; i++) {
            int status = m_player->changer()->status(i);
            const CHBString &title = m_player->changer()->title(i);
            int type = m_player->changer()->type(i);
            CAudioMedium medium;
            medium.m_type = type;
            switch (status) {
            case 0:
                medium.m_state = 6;
                break;
            case 1:
                medium.m_state = 1;
                break;
            case 2:
                medium.m_state = 2;
                break;
            case 3:
                medium.m_state = 4;
                break;
            case 4:
                medium.m_state = 0;
                break;
            case 5:
                medium.m_state = 7;
                break;
            case 6:
                medium.m_state = 0;
                break;
            case 7:
                medium.m_state = 0;
                break;
            default:
                medium.m_state = 0;
                break;
            }
            medium.m_number = i + 1;
            medium.m_name = title;
            if (i < countContents)
                medium.m_contents = m_player->contents()->contents(i);
            else
                medium.m_contents = 0;
            if (trace.isEnabled(64))
                trace.debug(sMedium, medium.m_number, medium.m_name.c_str(), medium.m_contents, medium.m_state, medium.m_type);
            m_media.append(medium);
        }
        for (int i = 0; i < oldMedia.count(); i++) {
            if (i < m_media.count() && oldMedia[i].m_name != m_media[i].m_name) {
                CMediaPathChange change;
                memset(&change, 0, sizeof change);
                change.m_path[0] = sEmpty[0];
                memset(change.m_path + 1, 0, sizeof change.m_path - 1);
                change.m_medium = i;
                mediumPathChanged(change);
            }
        }
        requestLoaderInfo();
        if (oldCount != m_media.count())
            mediaCountChanged();
        if (m_isInitDelivered == 0) {
            trace.info(sDeliverInit);
            CLoaderInfoListener *&listener = m_loaderListener;
            m_isInitDelivered = 1;
            listener->mediaReady();
        }
        requestDeviceState();
        if (m_mediaState != 5) {
            updateMedium();
        } else if (m_activeMedium != 0 && m_media.count() > 0 && m_media[m_activeMedium - 1].m_state == 7) {
            trace.info(sUnreadableDisk);
            updateMedium();
        }
    }
}
