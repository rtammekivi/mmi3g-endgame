/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpdev.h"

struct avrcp_conn_item {
    int f0;
    int handle;
    int type;
    char addr[20];
    int f32;
    int f36;
};

extern int avrcp_tgActive __asm__("d_083b6cc0");
extern void *avrcpconf_current __asm__("d_083b6cd8");
extern int avrcp_count[2] __asm__("d_083b6cc8");
extern void *avrcp_tgCfg __asm__("d_083b8b7c");
extern void *avrcp_tgList __asm__("d_083b8b84");
extern struct a2dp_slot *avrcp_tgStreams __asm__("d_083b8b8c");

extern const char grp_avrcp[] __asm__("s_083863bc");
extern const char key_tgCount[] __asm__("s_083863e0");

void *internStarRec_PAL_malloc(unsigned int n) __asm__("FUN_08047b68");
int avrcp_connCreate(int *handle, void (*cb)(void *ev), void *ctx) __asm__("FUN_082097ec");
void avrcp_connEvent(void *ev) __asm__("FUN_081dc940");
int avrcp_connRegister(int handle, int type) __asm__("FUN_08209948");
int StarRec_LL_addLast(void *list, void *item) __asm__("FUN_080481a4");

int avrcp_tgInit(void *cfg) __asm__("FUN_081db12c");

int avrcp_tgInit(void *cfg)
{
    int ret = 0;
    int i;
    struct avrcp_conn_item *c;

    if (avrcp_tgActive != 1) {
        if (avrcpconf_current != 0) {
            if (ConfigMgr_GetValueIntegerElemDef(avrcpconf_current, grp_avrcp, key_tgCount, 0, 0, 4, 0, &avrcp_count[1]) == 0
                && avrcp_count[1] > 0) {
                if (cfg == 0) {
                    ret = 3;
                } else {
                    avrcp_tgCfg = cfg;
                    if (StarRec_LL_init(&avrcp_tgList) == 0) {
                        avrcp_tgStreams = internStarRec_PAL_calloc(avrcp_count[1], sizeof(*avrcp_tgStreams));
                        if (avrcp_tgStreams != 0) {
                            for (i = 0; i < avrcp_count[1]; i++) {
                                avrcp_tgStreams[i].active = 0;
                                avrcp_tgStreams[i].ctx = 0;
                                avrcp_tgStreams[i].fn = 0;
                            }
                            for (i = 0; i < avrcp_count[1]; i++) {
                                c = internStarRec_PAL_malloc(sizeof(*c));
                                c->handle = 0;
                                c->f0 = 0;
                                c->f32 = 0;
                                c->type = 0;
                                c->addr[0] = 0;
                                if (avrcp_connCreate(&c->handle, avrcp_connEvent, c) != 0)
                                    break;
                                if (avrcp_connRegister(c->handle, c->type) != 0)
                                    break;
                                StarRec_LL_addLast(avrcp_tgList, c);
                            }
                        }
                        avrcp_tgActive = 1;
                        ret = 0;
                    } else {
                        ret = 5;
                    }
                }
            } else {
                ret = 5;
            }
        }
    } else {
        ret = 8;
    }
    return ret;
}
