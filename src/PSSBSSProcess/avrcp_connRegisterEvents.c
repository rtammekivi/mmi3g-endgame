/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

int avrcp_connRegisterEvents(struct avrcp_conn *c) __asm__("FUN_0820a2ac");

int avrcp_connRegisterEvents(struct avrcp_conn *c)
{
    int ret = 0;

    if (c == 0)
        ret = 11;
    else {
        if (avrcp_connSetEvent(c, 1, 0) != 2) {
            c->evPlayStatus = 1;
            if (avrcp_connSetEvent(c, 2, 0) != 2) {
                c->evTrack = 1;
                if (avrcp_connSetEvent(c, 3, 0) != 2) {
                    c->evTrackEnd = 1;
                    if (avrcp_connSetEvent(c, 4, 0) != 2) {
                        c->evTrackStart = 1;
                        if (avrcp_connSetEvent(c, 5, 1) != 2) {
                            c->evPos = 1;
                            if (avrcp_connSetEvent(c, 6, 0) != 2) {
                                c->evBattery = 1;
                                if (avrcp_connSetEvent(c, 7, 0) != 2) {
                                    c->evSystem = 1;
                                    if (avrcp_connSetEvent(c, 8, 0) != 2) {
                                        ret = 16;
                                        c->evAppSetting = 1;
                                    } else
                                        c->evAppSetting = 1;
                                } else
                                    c->evSystem = 1;
                            } else
                                c->evBattery = 1;
                        } else
                            c->evPos = 1;
                    } else
                        c->evTrackStart = 1;
                } else
                    c->evTrackEnd = 1;
            } else
                c->evTrack = 1;
        } else
            c->evPlayStatus = 1;
    }
    return ret;
}
