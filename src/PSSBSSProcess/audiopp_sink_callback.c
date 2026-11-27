/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "audiopp.h"

void audiopp_sink_callback(const unsigned char *ev)
{
    int status[3];
    int mode;

    switch (ev[0]) {
    case 5:
    case 16:
        if (ev[1] == 0) {
            switch (ev[20]) {
            case 0:
                mode = 1;
                break;
            case 2:
                mode = 2;
                break;
            default:
                mode = 0;
                break;
            }
            if (cvc_connect(cvc_handle, *(const unsigned short *)(ev + 12), 2, 1, 0, 0, mode, 1) != 2)
                status[0] = 1;
        }
        break;
    case 15:
        if (cvc_disconnect(cvc_handle) != 2)
            status[0] = 3;
        break;
    }
}
