/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

int avrcp_connInformBattery(struct avrcp_conn *c, unsigned int status) __asm__("FUN_08209f34");

int avrcp_connInformBattery(struct avrcp_conn *c, unsigned int status)
{
    int ret = 0;
    int s = 0;

    if (c == 0)
        ret = 11;
    else {
        switch (status) {
        case 0:
            s = 0;
            break;
        case 1:
            s = 1;
            break;
        case 2:
            s = 2;
            break;
        case 3:
            s = 3;
            break;
        case 4:
            s = 4;
            break;
        default:
            ret = 11;
            break;
        }
        if (ret == 0) {
            if (avrcp_informBattery(c, s) != 2) {
                switch (status) {
                case 13:
                    ret = 15;
                    break;
                case 11:
                    ret = 3;
                    break;
                case 18:
                    ret = 11;
                    break;
                default:
                    ret = 21;
                    break;
                }
            } else {
                c->ninformBattery++;
                c->nsent++;
            }
        }
    }
    return ret;
}
