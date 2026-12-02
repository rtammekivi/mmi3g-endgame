/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

int bt_loadServices(void) __asm__("FUN_081d5cc4");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int bt_stackEnable(const char *name, int on) __asm__("FUN_082021c0");

int BDM_EnableService(const char *name, int enable) __asm__("FUN_081d7948");

int BDM_EnableService(const char *name, int enable)
{
    int ret = 0;
    unsigned i;
    unsigned j;
    int found;
    int rc;
    struct bt_profile *h;

    if (bt_handlers.pad[0] == 0 && bt_loadServices() != 0)
        ret = 5;
    if (ret == 0) {
        for (i = 0; i < 18; i++) {
            if (StarRec_PAL_strcmp(bt_services[i].name, name) != 0)
                continue;
            if (bt_handlers.pad[0] != 0
                && !((enable == 1 && bt_services[i].value != 1) || (enable == 0 && bt_services[i].value == 1)))
                break;
            h = 0;
            found = 0;
            if (bt_services[i].f16 != 0) {
                for (j = 0; j < 18; j++) {
                    if (i != j && bt_services[j].f16 != 0
                        && StarRec_PAL_strcmp((const char *)bt_services[i].f16, (const char *)bt_services[j].f16) == 0
                        && bt_services[j].value == 1) {
                        found = 1;
                        break;
                    }
                }
                if (found == 0) {
                    for (h = bt_profiles; h->name != 0; h++)
                        if (StarRec_PAL_strcmp(h->name, (const char *)bt_services[i].f16) == 0)
                            break;
                    if (h->name == 0)
                        h = 0;
                }
            }
            if (enable == 1) {
                if (found == 0) {
                    rc = bt_stackEnable((const char *)bt_services[i].f16, 1);
                    if (rc != 0 && rc != 3)
                        ret = 5;
                }
                if (ret == 0) {
                    if (bt_profileEnable(&bt_services[i], 0) != 0)
                        ret = 5;
                    else if (h != 0 && bt_historyOpen(h, 0) != 0)
                        ret = 5;
                }
                if (ret != 0) {
                    bt_profileDisable(&bt_services[i]);
                    if (found == 0)
                        bt_stackEnable((const char *)bt_services[i].f16, 0);
                } else {
                    bt_services[i].def = 1;
                    if (h != 0)
                        h->def = 1;
                }
            } else {
                if (h != 0 && bt_historyClose(h) != 0)
                    ret = 5;
                if (ret == 0) {
                    if (bt_profileDisable(&bt_services[i]) != 0)
                        ret = 5;
                    else if (found == 0) {
                        rc = bt_stackEnable((const char *)bt_services[i].f16, 0);
                        if (rc != 0 && rc != 3)
                            ret = 5;
                    }
                }
                if (ret != 0) {
                    bt_profileEnable(&bt_services[i], 0);
                    if (h != 0 && h->value != 1)
                        bt_historyOpen(h, 0);
                } else {
                    bt_services[i].def = 0;
                    if (h != 0)
                        h->def = 0;
                }
            }
            break;
        }
    }
    return ret;
}
