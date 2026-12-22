/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN11CMediumListC1ERKS_=0x0876f624 _ZN11CMediumListD1Ev=0x0876e40c */
#include "CPMediaListCtrl.h"

extern const CHBTraceInfo tracePlayableFiles __asm__("d_09cf77bc");
extern const char sPlayableFailed[] __asm__("s_095e70bc");
extern const char sNoMsid[] __asm__("s_095e7110");
extern const char sFinishedWithError[] __asm__("s_095e7144");
extern const char sNoFilesOnDrive[] __asm__("s_095e7184");
extern const char sNoFilesOnUSB[] __asm__("s_095e71e8");
extern const char sNoFilesOnSD[] __asm__("s_095e7240");
extern const char sUnreadable[] __asm__("s_095e729c");
extern const char sMsidFailed[] __asm__("s_095e72e8");

enum { SLOT_USB = 1, SLOT_INTERNAL_DRIVE = 2, SLOT_SD = 8 };
enum { MEDIUM_NOT_PLAYABLE = 1 };

inline int isMedium(unsigned long long mediumMsid, unsigned long long msid)
{
    return (mediumMsid == msid) & (msid != 0);
}

inline int hasFailed(const int &result) { return result != 0; }

void CPMediaListCtrl::onPlayableFiles(const int &result, CMediaResultSet *rows)
{
    CHBTrace trace(&tracePlayableFiles);
    unsigned count = rows->rowCount();
    if (hasFailed(result) == 1) {
        trace.error(sPlayableFailed, result);
        return;
    }
    if (count > 1) {
        CMediaRow row;
        CHBVariant64 value;
        int i;
        unsigned long long msid = 0;
        int playable = 0;
        for (i = 0; (i < (int)count) & (i < 2); i++) {
            rows->row(i, row);
            value = row.get(2);
            if (value.toInt() == 1) {
                value = row.get(1);
                playable = value.toInt();
                if (playable > 0)
                    playable--;
            } else {
                value = row.get(0);
                msid = value.toUInt64();
            }
        }
        if (msid == 0) {
            trace.warning(sNoMsid);
            return;
        }
        trace.info(sFinishedWithError, msid, playable);
        int cards = 0;
        CMediumList media(m_media);
        for (i = 0; i < media.size(); i++) {
            SMedium &medium = media[i];
            if (medium.slotType == SLOT_SD)
                cards++;
            if (isMedium(medium.msid, msid)) {
                switch (medium.slotType) {
                case SLOT_INTERNAL_DRIVE:
                    if (playable <= 0) {
                        trace.info(sNoFilesOnDrive, i, medium.msid, medium.deviceId, medium.path.c_str(), medium.type);
                        medium.flags |= MEDIUM_NOT_PLAYABLE;
                        publish(media);
                    }
                    break;
                case SLOT_USB:
                    if (playable <= 0) {
                        trace.info(sNoFilesOnUSB, i, medium.msid, medium.deviceId, medium.path.c_str(), medium.type);
                        medium.flags |= MEDIUM_NOT_PLAYABLE;
                        publish(media);
                    }
                    break;
                case SLOT_SD:
                    if ((playable <= 0) & (cards <= 2)) {
                        trace.info(sNoFilesOnSD, cards, i, medium.msid, medium.deviceId, medium.path.c_str(), medium.type);
                        medium.flags |= MEDIUM_NOT_PLAYABLE;
                        publish(media);
                    }
                    break;
                default:
                    trace.info(sUnreadable, i, medium.msid, medium.deviceId, medium.path.c_str(), medium.type);
                    break;
                }
                break;
            }
        }
    } else {
        trace.warning(sMsidFailed);
    }
}
