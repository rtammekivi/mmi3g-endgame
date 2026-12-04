/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

struct btio_req {
    unsigned int op;
    int f4;
    void *data;
};

struct btio_addr {
    unsigned char b[6];
};

int btio_devPut(struct btio_dev *d, void *buf, int *n) __asm__("FUN_08226ed0");
int btio_devIsOpen(struct btio_dev *d) __asm__("FUN_08226778");
int btio_cbClose(int on, const char *addr, struct btio_dev *d) __asm__("FUN_08226914");
struct btio_addr bt_strToAddr(const char *s) __asm__("FUN_081e981c");
int btio_devConnect(struct btio_dev *d, void *addr) __asm__("FUN_0820e934");

int btio_devCtl(struct bt_ioh *h, struct btio_req *r, int n) __asm__("FUN_0820e578");

static int btio_ctlConnect(struct btio_dev *d, const char *a)
{
    int ret = -1;

    if (btio_devIsOpen(d)) {
        if (btio_cbClose(1, a, d) == 0)
            ret = 0;
    } else {
        *(struct btio_addr *)d->addr = bt_strToAddr(a);
        ret = btio_devConnect(d, d->addr);
    }
    return ret;
}

int btio_devCtl(struct bt_ioh *h, struct btio_req *r, int n)
{
    struct btio_dev *d = h->handler;
    int ret = -1;

    if (d == 0)
        return -1;
    switch (r->op) {
    case 0:
        ret = btio_devPut(d, r->data, &n);
        if (ret != 0)
            ret = btio_status(ret);
        else
            ret = n;
        break;
    case 1:
        ret = btio_ctlConnect(d, r->data);
        break;
    case 2:
        ret = btio_devDisconnect(d, 0);
        break;
    }
    return ret;
}
