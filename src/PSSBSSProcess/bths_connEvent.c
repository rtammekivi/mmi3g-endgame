/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct bths_slot {
    int used;
    int (*fn)(void *ev, void *ctx);
    void *ctx;
    int f12;
};

struct bths_conn {
    int state;
    int handle;
    char addr[20];
    int slot;
};

struct bths_serEv {
    int code;
    const char *addr;
};

struct bths_ctlEv {
    int code;
    char *addr;
    void *cfg;
    int pad[3];
};

extern void *bths_config __asm__("d_083b8b90");
extern struct bths_slot bths_slots[2] __asm__("d_083b8b94");
extern struct bths_conn bths_conns[4] __asm__("d_083b8bb4");
extern const char bths_empty[] __asm__("d_083864c0");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void bthsctrl_notify(void *ev) __asm__("FUN_081dd608");
int bths_connNotify(struct bths_conn *c, void *ev) __asm__("FUN_081dd628");

int bths_connEvent(struct bths_serEv *ev, unsigned int idx) __asm__("FUN_081dd64c");

int bths_connEvent(struct bths_serEv *ev, unsigned int idx)
{
    int ret = 1;
    struct bths_ctlEv e;

    StarRec_PAL_memset(&e, 0, sizeof e);
    switch (ev->code) {
    case 1:
        bths_conns[idx].state = 1;
        StarRec_PAL_strcpy(bths_conns[idx].addr, ev->addr);
        e.code = 34;
        e.addr = bths_conns[idx].addr;
        e.cfg = bths_config;
        bthsctrl_notify(&e);
        break;
    case 2:
        e.code = 35;
        e.addr = bths_conns[idx].addr;
        e.cfg = bths_config;
        bthsctrl_notify(&e);
        ret = bths_connNotify(&bths_conns[idx], ev);
        break;
    case 3:
        ret = bths_connNotify(&bths_conns[idx], ev);
        bths_slots[bths_conns[idx].slot].f12 = 4;
        bths_conns[idx].slot = 2;
        StarRec_PAL_strcpy(bths_conns[idx].addr, bths_empty);
        bths_conns[idx].state = 0;
        break;
    case 5:
        e.code = 36;
        e.addr = bths_conns[idx].addr;
        e.cfg = bths_config;
        bthsctrl_notify(&e);
        if (bths_conns[idx].slot != 2) {
            ret = bths_connNotify(&bths_conns[idx], ev);
            bths_slots[bths_conns[idx].slot].f12 = 4;
        }
        bths_conns[idx].slot = 2;
        StarRec_PAL_strcpy(bths_conns[idx].addr, bths_empty);
        bths_conns[idx].state = 0;
        break;
    case 8:
    case 11: {
        register int sh __asm__("r1") = 5;
        __asm__ ("" : "+r"(sh));
        idx <<= sh;
    notify:
        ret = bths_connNotify((struct bths_conn *)((char *)bths_conns + idx), ev);
        break;
    }
    case 6:
    case 10: {
        register int sh __asm__("r0") = 5;
        __asm__ ("" : "+r"(sh));
        idx <<= sh;
        goto notify;
    }
    case 9:
    case 12: {
        register int sh __asm__("r2") = 5;
        __asm__ ("" : "+r"(sh));
        idx <<= sh;
        goto notify;
    }
    case 14:
        if (bths_conns[idx].slot != 2)
            ret = bths_connNotify(&bths_conns[idx], ev);
        break;
    case 13:
        if (bths_conns[idx].slot != 2)
            ret = bths_connNotify(&bths_conns[idx], ev);
        break;
    }
    return ret;
}
