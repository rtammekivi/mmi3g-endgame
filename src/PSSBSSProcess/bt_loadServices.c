/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

extern const char key_bluetooth[] __asm__("s_08385bdc");
extern const char key_services[] __asm__("s_08385be8");

int bt_loadServices(void) __asm__("FUN_081d5cc4");

static inline void bt_resetServices(void)
{
    struct bt_service *e;
    struct bt_profile *p;
    unsigned j;

    for (j = 0, e = bt_services; j < 18; j++, e++)
        e->value = e->def;
    for (p = bt_profiles; p->name; p++)
        p->value = p->def;
}

int bt_loadServices(void)
{
    struct bt_profile *p;
    void *cfg;
    unsigned n;
    unsigned i;
    unsigned j;
    const char *s;
    int len;

    if (bt_config == 0)
        return 5;
    bt_resetServices();
    cfg = bt_config;
    n = 0;
    if (ConfigMgr_GetNumValueElems(cfg, key_bluetooth, key_services, &n) != 0)
        return 0;
    for (i = 0; i < n; i++) {
        s = 0;
        len = 0;
        if (ConfigMgr_GetValueStringElem(cfg, key_bluetooth, key_services, i, &s, &len) != 0)
            continue;
        p = bt_profiles;
        for (j = 0; j < 18; j++)
            if (StarRec_PAL_strlen(bt_services[j].name) == len
                && StarRec_PAL_strncmp(bt_services[j].name, s, len) == 0 && bt_services[j].value == -1)
                bt_services[j].value = 1;
        for (; p->name; p++)
            if (StarRec_PAL_strlen(p->name) == len && StarRec_PAL_strncmp(p->name, s, len) == 0 && p->value == -1)
                p->value = 1;
    }
    return 0;
}
