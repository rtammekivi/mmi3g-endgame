/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct avrcp_conn_item {
    int f0;
    int handle;
};

extern int avrcp_count[2] __asm__("d_083b6cc8");
extern void *avrcp_tgList __asm__("d_083b8b84");
extern void *avrcp_ctList __asm__("d_083b8b80");

int StarRec_LL_getFirst(void *list, void *item) __asm__("FUN_080480fc");
int StarRec_LL_getNext(void *list, void *item) __asm__("FUN_08047e5c");
int StarRec_LL_remove(void *list, void *item) __asm__("FUN_08046710");
int avrcp_connUnregister(int handle) __asm__("FUN_082099ac");
int avrcp_connFree(int *handle) __asm__("FUN_082098e8");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

int avrcp_connDeinit(int which) __asm__("FUN_081dc6e8");

int avrcp_connDeinit(int which)
{
    int busy;
    struct avrcp_conn_item *e;
    int ret;
    void *list;
    int *cnt;
    int r;
    int err;

    busy = 0;
    list = 0;
    ret = 0;
    e = 0;
    cnt = 0;

    if (which == 0) {
        list = avrcp_tgList;
        cnt = &avrcp_count[1];
    } else if (which == 1) {
        list = avrcp_ctList;
        cnt = &avrcp_count[0];
    } else
        ret = 21;
    if (ret == 0) {
        for (r = StarRec_LL_getFirst(list, &e); r == 0; r = StarRec_LL_getNext(list, &e))
            if (e->f0 == 1)
                busy = 1;
        if (busy == 1)
            ret = 9;
        else {
            e = 0;
            for (r = StarRec_LL_getFirst(list, &e); r == 0; r = StarRec_LL_getNext(list, &e)) {
                err = avrcp_connUnregister(e->handle);
                if (err != 0)
                    ret = err;
                else {
                    avrcp_connFree(&e->handle);
                    StarRec_LL_remove(list, e);
                    internStarRec_PAL_free(e);
                    e = 0;
                }
            }
            if (ret == 0)
                *cnt = -1;
        }
    }
    return ret;
}
