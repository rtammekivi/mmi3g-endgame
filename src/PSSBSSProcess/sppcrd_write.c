/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppcrd.h"

#define EMPTY ((const char *)0x083866b4)

struct sppcrd_msg {
    int type;
    void *data;
    int len;
};

int crdser_ctlOn(int s) __asm__("FUN_08211ec0");
int crdser_ctlOff(int s) __asm__("FUN_08211f1c");
int crdser_disconnect(int s) __asm__("FUN_08211f44");
int crdser_send(int s, void *buf, unsigned short len) __asm__("FUN_08211f6c");
int crdser_flowOn(int s) __asm__("FUN_08211f94");
int crdser_linkConnect(int s) __asm__("FUN_08211fbc");
int crdser_sniff(int s) __asm__("FUN_08211ff4");
int crdser_nop(void *arg) __asm__("FUN_08212058");
int crdser_setSniff(int mode, unsigned int intv) __asm__("FUN_08212068");
int crdser_setMode(int s, int mode) __asm__("FUN_082120d8");
int crdser_connect(int s, const char *addr) __asm__("FUN_08212524");

int sppcrd_write(struct bt_ioh *h, void *arg) __asm__("FUN_081e0088");

int sppcrd_write(struct bt_ioh *h, void *arg)
{
    int ret = 1;
    int found = 1;
    int slot;
    unsigned int i;
    int pc;
    struct sppcrd_msg *m;
    if (h == 0)
        return -1;
    if (arg == 0)
        return -1;
    if (sppcrd_active == 0)
        return -1;
    slot = (int)h->handler;
    m = arg;
    switch (m->type) {
    case 7:
        if (crdser_setSniff((int)m->data, m->len) != 0)
            ret = -1;
        break;
    case 8:
        if ((unsigned int)sppcrd_slot[slot].f12 > 1)
            ret = -1;
        else if (crdser_setMode(sppcrd_conns[sppcrd_slot[slot].f12].handle, (int)m->data) != 1)
            ret = -1;
        break;
    case 4:
        if ((unsigned int)sppcrd_slot[slot].f12 > 1)
            ret = -1;
        else if (crdser_send(sppcrd_conns[sppcrd_slot[slot].f12].handle, m->data, m->len) != 0)
            ret = -1;
        else
            ret = m->len;
        break;
    case 0:
        for (i = 0; i < 1 && found == 1; i++)
            if (sppcrd_conns[i].state != 0 && StarRec_PAL_strcmp(m->data, (char *)sppcrd_conns[i].pad) == 0)
                found = i;
        if (found != 1) {
            sppcrd_slot[slot].f12 = found;
            sppcrd_conns[found].f28 = slot;
            if (crdser_ctlOn(sppcrd_conns[found].handle) != 0)
                ret = -1;
            break;
        }
        for (i = 1; i < 2 && sppcrd_conns[i].state != 0; i++)
            ;
        if (i == 2) {
            ret = -1;
            break;
        }
        sppcrd_conns[i].state = 1;
        StarRec_PAL_strncpy((char *)sppcrd_conns[i].pad, m->data, 18);
        pc = sppcrd_conns[i].handle;
        sppcrd_slot[slot].f12 = i;
        sppcrd_conns[i].f28 = slot;
        if (crdser_connect(pc, m->data) != 0) {
            sppcrd_conns[i].state = 0;
            StarRec_PAL_strcpy((char *)sppcrd_conns[i].pad, EMPTY);
            sppcrd_slot[slot].f12 = 2;
            sppcrd_conns[i].f28 = 1;
            ret = -1;
        }
        break;
    case 1:
        for (i = 0; i < 1 && found == 1; i++)
            if (sppcrd_conns[i].state != 0 && StarRec_PAL_strcmp(m->data, (char *)sppcrd_conns[i].pad) == 0)
                found = i;
        if (found != 1 && sppcrd_conns[found].f28 == 1) {
            pc = sppcrd_conns[found].handle;
            sppcrd_slot[slot].f12 = found;
            sppcrd_conns[found].f28 = slot;
            if (crdser_ctlOff(pc) != 0)
                ret = -1;
        } else if ((unsigned int)sppcrd_slot[slot].f12 > 1
                   || crdser_disconnect(sppcrd_conns[sppcrd_slot[slot].f12].handle) != 0)
            ret = -1;
        break;
    case 5:
        if (crdser_flowOn(sppcrd_conns[sppcrd_slot[slot].f12].handle) != 0)
            ret = -1;
        break;
    case 2:
        if (crdser_linkConnect(sppcrd_conns[sppcrd_slot[slot].f12].handle) != 0)
            ret = -1;
        break;
    case 3:
        if (crdser_sniff(sppcrd_conns[sppcrd_slot[slot].f12].handle) != 0)
            ret = -1;
        break;
    case 9:
        if (crdser_nop(&m->data) != 0)
            ret = -1;
        break;
    case 6:
    default:
        ret = -1;
        break;
    }
    return ret;
}
