/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "hsp.h"

#define EMPTY ((const char *)0x083864c4)

struct hsp_msg {
    int type;
    void *data;
    int len;
};

int btpc_send(int p, void *buf, unsigned short len) __asm__("FUN_0820d760");
int btpc_ctlOff(int p) __asm__("FUN_0820d710");
int btpc_ctlOn(int p) __asm__("FUN_0820d6e0");
int btpc_connect(int p, const char *addr) __asm__("FUN_0820db88");
int btpc_disconnect(int p) __asm__("FUN_0820d738");
int btpc_flowOn(int p) __asm__("FUN_0820d788");
int btpc_linkConnect(int p) __asm__("FUN_0820d7b0");
int btpc_sniff(int p) __asm__("FUN_0820d7ec");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");

int hsp_write(struct bt_ioh *h, void *arg) __asm__("FUN_081ddd6c");

int hsp_write(struct bt_ioh *h, void *arg)
{
    int ret = 1;
    int found = 1;
    int slot;
    unsigned int i;
    int pc;
    struct hsp_msg *m;

    if (h == 0)
        return -1;
    if (arg == 0)
        return -1;
    if (hsp_active == 0)
        return -1;
    slot = (int)h->handler;
    m = arg;
    switch (m->type) {
    case 6:
        if ((unsigned int)hsp_slot[slot].f12 > 1)
            ret = -1;
        else if (btpc_send(hsp_conns[hsp_slot[slot].f12].handle, m->data, m->len) != 0)
            ret = -1;
        else
            ret = m->len;
        break;
    case 0:
        for (i = 0; i < 1 && found == 1; i++)
            if (hsp_conns[i].state != 0 && StarRec_PAL_strcmp(m->data, (char *)hsp_conns[i].pad) == 0)
                found = i;
        if (found != 1) {
            hsp_slot[slot].f12 = found;
                hsp_conns[found].f28 = slot;
                if (btpc_ctlOn(hsp_conns[found].handle) != 0) {
                    hsp_slot[slot].f12 = 2;
                    hsp_conns[found].f28 = 1;
                    ret = -1;
                }
        } else
            ret = -1;
        break;
    case 1:
        for (i = 0; i < 1 && found == 1; i++)
            if (hsp_conns[i].state != 0 && StarRec_PAL_strcmp(m->data, (char *)hsp_conns[i].pad) == 0)
                found = i;
        if (found != 1) {
            hsp_slot[slot].f12 = found;
                hsp_conns[found].f28 = slot;
                if (btpc_ctlOff(hsp_conns[found].handle) != 0) {
                    hsp_slot[slot].f12 = 2;
                    hsp_conns[found].f28 = 1;
                    ret = -1;
                }
        } else
            ret = -1;
        break;
    case 2:
        for (i = 0; i < 1 && found == 1; i++)
            if (hsp_conns[i].state != 0 && StarRec_PAL_strcmp(m->data, (char *)hsp_conns[i].pad) == 0)
                found = i;
        if (found != 1) {
            hsp_slot[slot].f12 = found;
            hsp_conns[found].f28 = slot;
            if (btpc_ctlOn(hsp_conns[found].handle) != 0) {
                hsp_slot[slot].f12 = 2;
                hsp_conns[found].f28 = 1;
                ret = -1;
            }
            break;
        }
        for (i = 1; i < 2 && hsp_conns[i].state != 0; i++)
            ;
        if (i == 2) {
            ret = -1;
            break;
        }
        hsp_conns[i].state = 1;
        StarRec_PAL_strncpy((char *)hsp_conns[i].pad, m->data, 18);
        pc = hsp_conns[i].handle;
        hsp_slot[slot].f12 = i;
        hsp_conns[i].f28 = slot;
        if (btpc_connect(pc, m->data) != 0) {
            hsp_conns[i].state = 0;
            StarRec_PAL_strcpy((char *)hsp_conns[i].pad, EMPTY);
            hsp_slot[slot].f12 = 2;
            hsp_conns[i].f28 = 1;
            ret = -1;
        }
        break;
    case 3:
        if (btpc_disconnect(hsp_conns[hsp_slot[slot].f12].handle) != 0)
            ret = -1;
        break;
    case 7:
        if (btpc_flowOn(hsp_conns[hsp_slot[slot].f12].handle) != 0)
            ret = -1;
        break;
    case 4:
        if (btpc_linkConnect(hsp_conns[hsp_slot[slot].f12].handle) != 0)
            ret = -1;
        break;
    case 5:
        if (btpc_sniff(hsp_conns[hsp_slot[slot].f12].handle) != 0)
            ret = -1;
        break;
    default:
        ret = -1;
        break;
    }
    return ret;
}
