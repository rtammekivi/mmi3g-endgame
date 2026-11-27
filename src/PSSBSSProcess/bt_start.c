/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

struct bt_device {
    unsigned char addr[6];
    int f8;
    int f12;
    char name[17];
};

extern struct bt_device bt_devices[10] __asm__("d_083b89f0");

int bt_loadServices(void) __asm__("FUN_081d5cc4");
void StarRec_PAL_srand(int seed) __asm__("FUN_08047804");
int bt_stackStart(int arg) __asm__("FUN_08201c48");
int bt_stackSetCallback(void (*cb)(void *ev), int arg) __asm__("FUN_08202270");
void bt_stackEvent(void *ev) __asm__("FUN_081d7044");


int bt_start(int arg)
{
    int ret = 0;
    unsigned i;
    int j;
    int k;

    if (bt_loadServices() != 0)
        return 5;
    bt_handlers.pad[1] = ret;
    for (i = 0; i < 3; i++) {
        bt_handlers.e[i].fn = 0;
        bt_handlers.e[i].ctx = 0;
    }
    for (i = 0; i < 7; i++)
        bt_named[i].used = 0;
    StarRec_PAL_srand(StarRec_PAL_getCurrentTime());
    if (bt_stackStart(arg) != 0)
        ret = 5;
    else {
        bt_stackSetCallback(bt_stackEvent, 0);
        for (j = 0; j < 10; j++) {
            StarRec_PAL_memset(bt_devices[j].addr, 0, 6);
            bt_devices[j].f12 = 0;
            bt_devices[j].f8 = 0;
            StarRec_PAL_memset(bt_devices[j].name, 0, 17);
        }
        for (k = 0; k < 5; k++)
            bt_resetEntry(k);
        for (i = 0; i < 18; i++)
            if (bt_services[i].value == 1)
                bt_profileEnable(&bt_services[i], 1);
        for (i = 0; bt_profiles[i].name; i++)
            if (bt_profiles[i].value == 1)
                bt_historyOpen(&bt_profiles[i], 1);
    }
    if (ret != 0)
        bt_handlers.pad[0] = 0;
    else if (bt_handlers.pad[0] == 0)
        bt_handlers.pad[0] = 1;
    return ret;
}
