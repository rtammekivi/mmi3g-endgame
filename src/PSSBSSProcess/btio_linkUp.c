/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

int bt_linkDrop(void *l) __asm__("FUN_081e7d00");
int bt_linkStop(void *l) __asm__("FUN_081e7d80");
int bt_linkFree(void *l) __asm__("FUN_081e7bb8");
int btio_linkUp(struct btio_dev *d, void *addr) __asm__("FUN_0822744c");
char *btmgr_getLocalInfo(void) __asm__("FUN_08201c34");
int bt_linkAdd(void *l, void (*cb)(void)) __asm__("FUN_081e7adc");
int bt_linkOpen(void *l, void *addr) __asm__("FUN_081e7c08");
int bt_linkStart(void *l, int keep) __asm__("FUN_081e7fbc");
int bt_linkSetTimeout(void *l, void *param, int ms) __asm__("FUN_081e8094");
int bt_linkSetF5d(void *l, unsigned char v) __asm__("FUN_081e8168");
void btio_cbNop(void) __asm__("FUN_08227210");

struct btio_info {
    unsigned char f0[8];
    int f8;
    unsigned char fc;
};

int btio_linkUp(struct btio_dev *d, void *addr0)
{
    register void *addr __asm__("r11") = addr0;
    int ret = 0;
    struct btio_info *info = (struct btio_info *)btmgr_getLocalInfo();
    void *l = d->lk;

    if (bt_linkAdd(l, btio_cbNop) == 18)
        goto fail;
    if (bt_linkOpen(l, addr) != 0)
        goto free;
    if (bt_linkStart(l, 0) != 0) {
        bt_linkStop(l);
        goto free;
    }
    if (bt_linkSetTimeout(l, info, info->f8) == 0 && bt_linkSetF5d(l, info->fc) == 0)
        goto out;
    bt_linkStop(l);
    bt_linkDrop(l);
free:
    bt_linkFree(l);
fail:
    ret = 1;
out:
    return ret;
}
