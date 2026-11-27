/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

int avrcp_connAlloc(struct avrcp_conn **pc, int (*cb)(struct avrcp_msg *msg, void *ctx), void *ctx) __asm__("FUN_082097ec");

int avrcp_connAlloc(struct avrcp_conn **pc, int (*cb)(struct avrcp_msg *msg, void *ctx), void *ctx)
{
    int ret = 0;
    struct avrcp_conn *c;

    if (pc == 0)
        return 11;
    if (cb == 0)
        return 11;
    c = internStarRec_PAL_malloc(sizeof(struct avrcp_conn));
    *pc = c;
    if (c == 0)
        ret = 13;
    else {
        (*pc)->registered = 0;
        (*pc)->cb = cb;
        (*pc)->msg.f4 = 0;
        (*pc)->msg.err = 21;
        (*pc)->msg.status = 0xff;
        (*pc)->ctx = ctx;
        (*pc)->addr[0] = 0;
        (*pc)->active = 1;
        (*pc)->nsent = 0;
        (*pc)->nconnect = 0;
        (*pc)->nchanOpen = 0;
        (*pc)->nchanClose = 0;
        (*pc)->ndisconnect = 0;
        (*pc)->nkey = 0;
        (*pc)->ncompanyIds = 0;
        (*pc)->nevents = 0;
        (*pc)->nlistAttrs = 0;
        (*pc)->nlistValues = 0;
        (*pc)->ngetAttrText = 0;
        (*pc)->nsetValues = 0;
        (*pc)->ngetElementAttrs = 0;
        (*pc)->ngetPlayStatus = 0;
        (*pc)->ninformBattery = 0;
        (*pc)->nregisterEvent = 0;
        (*pc)->event = 0;
        (*pc)->evPlayStatus = 0;
        (*pc)->evPlayStatusReg = 0;
        (*pc)->evPlayStatusOn = 1;
        (*pc)->evTrack = 0;
        (*pc)->evTrackReg = 0;
        (*pc)->evTrackOn = 1;
        (*pc)->evTrackEnd = 0;
        (*pc)->evTrackEndReg = 0;
        (*pc)->evTrackEndOn = 1;
        (*pc)->evTrackStart = 0;
        (*pc)->evTrackStartReg = 0;
        (*pc)->evTrackStartOn = 1;
        (*pc)->evPos = 0;
        (*pc)->evPosReg = 0;
        (*pc)->evPosOn = 1;
        (*pc)->fb30 = 0;
        (*pc)->evBattery = 0;
        (*pc)->evBatteryReg = 0;
        (*pc)->evBatteryOn = 1;
        (*pc)->evSystem = 0;
        (*pc)->evSystemReg = 0;
        (*pc)->evSystemOn = 1;
        (*pc)->evAppSetting = 0;
        (*pc)->evAppSettingReg = 0;
        (*pc)->evAppSettingOn = 1;
    }
    return ret;
}
