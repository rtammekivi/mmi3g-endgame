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

extern int avrcp_ctActive __asm__("d_083b6cc4");
extern void *avrcpconf_current __asm__("d_083b6cd8");
extern int avrcp_count[2] __asm__("d_083b6cc8");
extern void *avrcp_ctCfg __asm__("d_083b8b78");
extern void *avrcp_ctList __asm__("d_083b8b80");
extern struct a2dp_slot *avrcp_ctStreams __asm__("d_083b8b88");

extern const char grp_avrcp[] __asm__("s_083863bc");
extern const char key_ctCount[] __asm__("s_083863c8");

void *internStarRec_PAL_malloc(unsigned int n) __asm__("FUN_08047b68");
int avrcp_connCreate(int *handle, void (*cb)(void *ev), void *ctx) __asm__("FUN_082097ec");
void avrcp_connEvent(void *ev) __asm__("FUN_081dc940");
int avrcp_connRegister(int handle, int type) __asm__("FUN_08209948");
int StarRec_LL_addLast(void *list, void *item) __asm__("FUN_080481a4");

int avrcp_ctInit(void *cfg) __asm__("FUN_081daffc");

int avrcp_ctInit(void *cfg)
{
    int ret = 0;
    int i;
    struct avrcp_conn_item *c;

    if (avrcp_ctActive != 1) {
        if (avrcpconf_current != 0) {
            if (ConfigMgr_GetValueIntegerElemDef(avrcpconf_current, grp_avrcp, key_ctCount, 0, 0, 4, 0, &avrcp_count[0]) == 0
                && avrcp_count[0] > 0) {
                if (cfg == 0) {
                    ret = 3;
                } else {
                    avrcp_ctCfg = cfg;
                    if (StarRec_LL_init(&avrcp_ctList) == 0) {
                        avrcp_ctStreams = internStarRec_PAL_calloc(avrcp_count[0], sizeof(*avrcp_ctStreams));
                        if (avrcp_ctStreams != 0) {
                            for (i = 0; i < avrcp_count[0]; i++) {
                                avrcp_ctStreams[i].active = 0;
                                avrcp_ctStreams[i].ctx = 0;
                                avrcp_ctStreams[i].fn = 0;
                            }
                            for (i = 0; i < avrcp_count[0]; i++) {
                                c = internStarRec_PAL_malloc(sizeof(*c));
                                c->handle = 0;
                                c->f0 = 0;
                                c->f32 = 0;
                                c->type = 1;
                                c->addr[0] = 0;
                                if (avrcp_connCreate(&c->handle, avrcp_connEvent, c) != 0)
                                    break;
                                if (avrcp_connRegister(c->handle, c->type) != 0)
                                    break;
                                StarRec_LL_addLast(avrcp_ctList, c);
                            }
                        }
                        avrcp_ctActive = 1;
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
