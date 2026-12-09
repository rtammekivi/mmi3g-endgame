/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sdap.h"
#include "obexlink.h"

struct bt_bdaddr {
    unsigned char b[6];
};

enum sdap_evt { SDAP_EV0 };

struct sdap_ev {
    enum sdap_evt type;
    void *a;
    void *b;
    int pad[3];
};

struct sdap_msg {
    int type;
    union {
        int arg;
        const void *data;
    } u;
    unsigned len;
};

struct sdap_iter {
    int count;
    void *svc;
    int idx;
};

struct sdap_record {
    const unsigned char *rec;
    unsigned short len;
};

extern struct sdap_iter sdap_iter __asm__("d_083b9794");
extern unsigned char sdap_tmp[16] __asm__("d_083b6e24");
extern const unsigned char sdap_req2[7] __asm__("d_083864e0");

struct bt_bdaddr bt_strToAddr(const char *s) __asm__("FUN_081e981c");
char *btmgr_getLocalInfo(void) __asm__("FUN_08201c34");
int obex_linkAdd(struct obex_link *l, void (*cb)(void)) __asm__("FUN_081e7adc");
void sdap_nop(void) __asm__("FUN_081df080");
int obex_linkOpen(struct obex_link *l, const unsigned char *addr) __asm__("FUN_081e7c08");
int obex_linkSetTimeout(struct obex_link *l, const void *param, unsigned int ms) __asm__("FUN_081e8094");
int obex_linkSetF5d(struct obex_link *l, unsigned char v) __asm__("FUN_081e8168");
int obex_linkClose(struct obex_link *l) __asm__("FUN_081e7d80");
int bt_linkFree(void *l) __asm__("FUN_081e7bb8");
void sdapctrl_notify(void *ev) __asm__("FUN_081df0fc");
void sdap_connNotify(struct sdap_conn *c) __asm__("FUN_081debac");
void sdap_sendRequest(struct sdap_conn *c) __asm__("FUN_081df11c");
void sdap_sendNext(unsigned idx) __asm__("FUN_081df4b4");
struct sdap_record *sdap_nextRecord(void) __asm__("FUN_081df21c");
int sdap_search(int handle, int n, const unsigned char *req, unsigned short len) __asm__("FUN_08210858");
int sdap_cancel(int handle) __asm__("FUN_08210518");
int sdap_uuidCmp(struct sdap_uuid *a, struct sdap_uuid *b) __asm__("FUN_081df090");
int sdp_parse(const unsigned char *buf, int len, struct sdp_list **out) __asm__("FUN_08210e70");
int sdp_listFree(struct sdp_list **l) __asm__("FUN_08210e50");
int sdp_parse2(const unsigned char *buf, int len, struct sdp_list2 **out) __asm__("FUN_08210910");
int sdp_list2Free(struct sdp_list2 **l) __asm__("FUN_082109ac");
int sdp_uuidCopy(struct sdap_uuid *src, struct sdap_uuid **dst) __asm__("FUN_082109ec");
int sdp_refCopy(struct sdp_ref *src, struct sdp_ref **dst) __asm__("FUN_08210a44");
int sdp_uuidFree(struct sdap_uuid **u) __asm__("FUN_08210ab8");
int sdp_refFree(struct sdp_ref **r) __asm__("FUN_08210b18");

void sdap_event(struct sdap_msg *m, unsigned idx) __asm__("FUN_081df560");

void sdap_event(struct sdap_msg *m, unsigned idx)
{
    struct sdap_ev ev;
    struct bt_bdaddr addr;
    struct sdp_list *list;
    unsigned i, j;
    int type;

    list = 0;
    ev.type = 0;
    switch (m->type) {
    case 1: {
        char *info;
        struct sdap_conn *c;
        struct obex_link *l;

        ev.type = 35;
        ev.a = sdap_conns[idx].fa0;
        ev.b = sdap_config;
        sdap_iter.idx = 0;
        addr = bt_strToAddr(sdap_conns[idx].fa0);
        c = &sdap_conns[idx];
        info = btmgr_getLocalInfo();
        l = (struct obex_link *)c->pad4;
        if (obex_linkAdd(l, sdap_nop) != 18) {
            if (obex_linkOpen(l, addr.b) != 0)
                bt_linkFree(l);
            else if (obex_linkSetTimeout(l, info, *(unsigned int *)(info + 8)) != 0
                     || obex_linkSetF5d(l, info[12]) != 0) {
                obex_linkClose(l);
                bt_linkFree(l);
            }
        }
        sdapctrl_notify(&ev);
        switch (sdap_conns[idx].f98) {
        case 1:
            sdap_conns[idx].f4cc = 0;
            if (sdap_search(sdap_conns[idx].handle, 2, sdap_req2, 7) != 0) {
                sdap_conns[idx].info = 2;
                sdap_cancel(sdap_conns[idx].handle);
            }
            break;
        case 2:
            sdap_sendRequest(&sdap_conns[idx]);
            break;
        }
        break;
    }
    case 2:
        if (m->u.arg == 4 && sdap_conns[idx].fb8 <= 1) {
            sdap_conns[idx].fb8++;
            sdap_conns[idx].fb4 = 1;
            break;
        }
        switch (sdap_conns[idx].f98) {
        case 1:
            sdap_conns[idx].info = 2;
            sdap_conns[idx].fc0 = sdap_conns[idx].fa0;
            break;
        case 2:
            sdap_conns[idx].info = 4;
            break;
        }
        sdap_connNotify(&sdap_conns[idx]);
        sdap_conns[idx].f98 = 0;
        break;
    case 3: {
        struct sdap_conn *c;

        ev.type = 36;
        ev.a = sdap_conns[idx].fa0;
        ev.b = sdap_config;
        c = &sdap_conns[idx];
        obex_linkClose((struct obex_link *)c->pad4);
        bt_linkFree(c->pad4);
        sdapctrl_notify(&ev);
        sdap_connNotify(c);
        sdap_conns[idx].f98 = 0;
        if (sdap_conns[idx].info == 1) {
            for (i = 0; i < sdap_conns[idx].f4d8; i++)
                sdp_refFree(&sdap_conns[idx].f4dc[i]);
            for (i = 0; i < sdap_conns[idx].f518; i++)
                sdp_uuidFree(&sdap_conns[idx].f51c[i]);
        }
        break;
    }
    case 4:
        switch (sdap_conns[idx].f98) {
        case 1: {
            unsigned arg = m->u.arg;

            switch (arg) {
            case 2:
                if (sdp_parse2(sdap_conns[idx].padcc, sdap_conns[idx].f4cc, &sdap_conns[idx].f4d0) != 0) {
                    sdap_conns[idx].info = arg;
                    sdap_conns[idx].fc0 = sdap_conns[idx].fa0;
                    sdap_cancel(sdap_conns[idx].handle);
                } else {
                    if (sdap_conns[idx].f4d0->count != 0) {
                        sdap_conns[idx].f4cc = 0;
                        StarRec_PAL_memcpy(sdap_tmp, &sdap_conns[idx].f4d0->items[sdap_conns[idx].f4d4], 4);
                        if (sdap_search(sdap_conns[idx].handle, 4, sdap_tmp, 14) != 0) {
                            sdap_conns[idx].info = arg;
                            sdap_conns[idx].fc0 = sdap_conns[idx].fa0;
                            sdap_cancel(sdap_conns[idx].handle);
                        }
                    } else {
                        struct sdap_record *r = sdap_nextRecord();

                        if (sdap_search(sdap_conns[idx].handle, 6, r->rec, r->len) != 0) {
                            sdap_conns[idx].info = arg;
                            sdap_conns[idx].fc0 = sdap_conns[idx].fa0;
                            sdap_cancel(sdap_conns[idx].handle);
                        }
                    }
                }
                break;
            case 4:
                if (sdp_parse(sdap_conns[idx].padcc, sdap_conns[idx].f4cc, &list) == 0) {
                    for (i = 0; i < list->count; i++) {
                        switch (list->items[i]->type) {
                        case 1:
                            for (j = 0; j < sdap_conns[idx].f518; j++)
                                if (sdap_uuidCmp(list->items[i]->val->p.uuid, sdap_conns[idx].f51c[j]) == 0)
                                    break;
                            if (j == sdap_conns[idx].f518)
                                if (j <= 14)
                                    if (sdp_uuidCopy(list->items[i]->val->p.uuid, &sdap_conns[idx].f51c[j]) == 0)
                                        sdap_conns[idx].f518++;
                            break;
                        case 9:
                            for (j = 0; j < sdap_conns[idx].f4d8; j++)
                                if (sdap_uuidCmp(list->items[i]->val->p.ref->u, sdap_conns[idx].f4dc[j]->u) == 0)
                                    break;
                            if (j == sdap_conns[idx].f4d8)
                                if (j <= 14)
                                    if (sdp_refCopy(list->items[i]->val->p.ref, &sdap_conns[idx].f4dc[j]) == 0)
                                        sdap_conns[idx].f4d8++;
                            break;
                        }
                    }
                    sdp_listFree(&list);
                }
                sdap_conns[idx].f4cc = 0;
                sdap_conns[idx].f4d4++;
                if (sdap_conns[idx].f4d4 < sdap_conns[idx].f4d0->count) {
                    StarRec_PAL_memcpy(sdap_tmp, &sdap_conns[idx].f4d0->items[sdap_conns[idx].f4d4], 4);
                    if (sdap_search(sdap_conns[idx].handle, 4, sdap_tmp, 14) != 0) {
                        sdap_conns[idx].info = 2;
                        sdap_conns[idx].fc0 = sdap_conns[idx].fa0;
                        sdap_cancel(sdap_conns[idx].handle);
                    }
                } else {
                    struct sdap_record *r = sdap_nextRecord();

                    if (r != 0) {
                        if (sdap_search(sdap_conns[idx].handle, 6, r->rec, r->len) != 0) {
                            sdap_conns[idx].info = 2;
                            sdap_conns[idx].fc0 = sdap_conns[idx].fa0;
                            sdap_cancel(sdap_conns[idx].handle);
                        }
                    }
                    sdp_list2Free(&sdap_conns[idx].f4d0);
                }
                break;
            case 6:
                type = 0;
                if (*(unsigned char *)sdap_conns[idx].padcc & ~7) {
                    switch (*(unsigned char *)sdap_conns[idx].padcc & 7) {
                    case 0: case 1: case 2: case 3: case 4:
                        type = 1;
                        break;
                    case 5:
                        type = 2;
                        break;
                    case 6:
                        type = 3;
                        break;
                    case 7:
                        type = 5;
                        break;
                    }
                }
                if (sdp_parse(sdap_conns[idx].padcc + type, sdap_conns[idx].f4cc, &list) == 0) {
                    for (i = 0; i < list->count; i++) {
                        switch (list->items[i]->type) {
                        case 1:
                            for (j = 0; j < sdap_conns[idx].f518; j++)
                                if (sdap_uuidCmp(list->items[i]->val->p.uuid, sdap_conns[idx].f51c[j]) == 0)
                                    break;
                            if (j == sdap_conns[idx].f518)
                                if (j <= 14)
                                    if (sdp_uuidCopy(list->items[i]->val->p.uuid, &sdap_conns[idx].f51c[j]) == 0)
                                        sdap_conns[idx].f518++;
                            break;
                        case 9:
                            for (j = 0; j < sdap_conns[idx].f4d8; j++)
                                if (sdap_uuidCmp(list->items[i]->val->p.ref->u, sdap_conns[idx].f4dc[j]->u) == 0)
                                    break;
                            if (j == sdap_conns[idx].f4d8)
                                if (j <= 14)
                                    if (sdp_refCopy(list->items[i]->val->p.ref, &sdap_conns[idx].f4dc[j]) == 0)
                                        sdap_conns[idx].f4d8++;
                            break;
                        }
                    }
                    sdp_listFree(&list);
                }
                sdap_conns[idx].f4cc = 0;
                sdap_sendNext(idx);
                break;
            }
            break;
        }
        case 2:
            if (m->u.arg == 2) {
                if (sdp_parse2(sdap_conns[idx].padcc, sdap_conns[idx].f4cc, &sdap_conns[idx].f4d0) != 0) {
                    sdap_conns[idx].info = 4;
                    sdap_cancel(sdap_conns[idx].handle);
                } else {
                    sdap_conns[idx].list->items[sdap_conns[idx].idx].f20 = sdap_conns[idx].f4d0->count;
                    sdp_list2Free(&sdap_conns[idx].f4d0);
                    sdap_conns[idx].idx++;
                    if (sdap_conns[idx].idx < sdap_conns[idx].list->count)
                        sdap_sendRequest(&sdap_conns[idx]);
                    else {
                        sdap_conns[idx].info = 3;
                        sdap_conns[idx].fc0 = sdap_conns[idx].fa0;
                        sdap_conns[idx].fc4 = (char *)sdap_conns[idx].list;
                        sdap_cancel(sdap_conns[idx].handle);
                    }
                }
            }
            break;
        }
        break;
    case 5:
        switch (sdap_conns[idx].f98) {
        case 1:
            if (m->u.arg == 6) {
                sdap_sendNext(idx);
                break;
            }
            sdap_conns[idx].info = 2;
            sdap_conns[idx].fc0 = sdap_conns[idx].fa0;
            sdap_cancel(sdap_conns[idx].handle);
            break;
        case 2:
            sdap_conns[idx].info = 4;
            sdap_cancel(sdap_conns[idx].handle);
            break;
        default:
            sdap_cancel(sdap_conns[idx].handle);
            break;
        }
        break;
    case 6:
        if (sdap_conns[idx].f4cc + m->len <= 0x400) {
            StarRec_PAL_memcpy(sdap_conns[idx].padcc + sdap_conns[idx].f4cc, m->u.data, m->len);
            sdap_conns[idx].f4cc += m->len;
        }
        break;
    }
}
