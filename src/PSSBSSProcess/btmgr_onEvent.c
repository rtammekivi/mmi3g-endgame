/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

struct bt_cod {
    unsigned char major;
    unsigned char minor;
    unsigned short service;
};

struct btmgr_ln {
    char pad00[0x20];
    unsigned char addr20[6];
    char pad26[6];
    char *name;
    char pad30[0x0c];
    unsigned char addr[6];
    char pad42[2];
    void *info;
    int f48;
    char pad4c[0x79 - 0x4c];
    unsigned char type;
};

struct bt_cod2 {
    unsigned short a;
    unsigned short b;
};

struct btmgr_ev {
    unsigned char type;
    unsigned char status;
    char pad2[6];
    unsigned char addr[6];
    struct bt_cod2 cod;
    void *f14;
};

#define LN(e) (*(struct btmgr_ln **)((char *)(e) + 8))
#define B8(e) (*((unsigned char *)(e) + 8))
#define B0C(e) (*((unsigned char *)(e) + 0xc))
#define F0C(e) (*(int *)((char *)(e) + 0xc))

extern const unsigned char btmgr_zeroAddr[6] __asm__("s_08386dec");

char *bt_addrToStr(const unsigned char *a, char *buf) __asm__("FUN_081e98cc");
int bt_devAddUnknown(const char *addr) __asm__("FUN_081e1bc8");
int bt_devSetInfo(const char *addr, void *info, struct bt_cod2 cod) __asm__("FUN_081e1c40");
int bt_devSetName(const char *addr, const char *name, int flag) __asm__("FUN_081e09b8");
int bt_devSetState(const char *addr, void *info, unsigned state) __asm__("FUN_081e0a78");
int bt_evToState(unsigned char ev) __asm__("FUN_08201044");
int bt_isValidUtf8(const char *s) __asm__("FUN_08200f48");
int bt_lnkAcceptRole(void *l, unsigned char role) __asm__("FUN_081f0840");
int bt_lnkRelease(void *r, void *l, unsigned char op, int x) __asm__("FUN_081f0674");
int bt_lnkSetAuth(void *l, int a, int b, int c) __asm__("FUN_081f0e10");
void bt_addrClear(unsigned char *addr) __asm__("FUN_08200f2c");
void bt_devNotifyAll(void) __asm__("FUN_081e07d4");
void btmgr_writeSupervisionTimeout(struct btmgr_ev *e) __asm__("FUN_08200fc4");
void btmgr_scoDefaultPktType(struct btmgr_ev *e) __asm__("FUN_082012ac");
int btmgr_evToState(unsigned char ev, const unsigned char *addr) __asm__("FUN_08201170");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");

void btmgr_onEvent(struct btmgr_ev *e) __asm__("FUN_082012dc");

#define btmgr_notify(evp) for (i = 0; i < btmgr.nlisteners; i++) btmgr.listener[i](evp, btmgr.listenerCtx[i])

void btmgr_onEvent(struct btmgr_ev *e)
{
    struct btmgr_event ev;
    char str[20];
    int owner;
    int *state;
    int owner2;
    int *state2;
    int i;
    int status;
    int j;
    void *r;
    struct btmgr_module *m;
    unsigned char b;

    StarRec_PAL_memset(&ev, 0, sizeof(ev));
    switch (e->type) {
    case 1:
        bt_addrToStr(e->addr, str);
        bt_devSetInfo(str, e->f14, e->cod);
        if (btmgr.inquiryCb != 0) {
            bt_addrToStr(e->addr, (char *)btmgr.inquiryCb + btmgr.inquiryCount * 0x114);
            *(void **)((char *)btmgr.inquiryCb + btmgr.inquiryCount * 0x114 + 0x14) = e->f14;
        }
        btmgr.inquiryCount++;
        ev.type = 1;
        btmgr_notify(&ev);
        break;
    case 2:
        ev.type = 2;
        ev.f4 = btmgr.inquiryCount;
        btmgr_notify(&ev);
        bt_devNotifyAll();
        break;
    case 3:
        ev.type = 4;
        btmgr_notify(&ev);
        break;
    case 4:
        if (e->status == 0) {
            bt_addrToStr(LN(e)->addr, str);
            btmgr_devAdd((struct btmgr_dev *)LN(e), 1);
            ev.type = 0x10;
            ev.f4 = (int)str;
            bt_devAddUnknown(str);
            bt_devSetState(str, LN(e)->info, 2);
        } else {
            ev.type = 0x11;
            ev.f4 = 0;
            ev.fc = (int)bt_addrToStr(LN(e)->addr, str);
            ev.f8 = bt_evToState(e->status);
        }
        btmgr_notify(&ev);
        break;
    case 6:
        if (B0C(e) == 0) {
            status = e->status;
            bt_addrToStr(LN(e)->addr, str);
            ev.f8 = btmgr_evToState(status, LN(e)->addr);
            {
                unsigned char *addr = LN(e)->addr;
                for (j = 0; j < 7; j++) {
                    if (btlink_addrcmp(addr, 6, btmgr.dev[j].addr, 6) != 0) {
                        btmgr.dev[j].owner = 0;
                        StarRec_PAL_memset(&btmgr.dev[j], 0, 0xf0);
                        btmgr.ndevs--;
                        break;
                    }
                }
            }
            bt_devSetState(str, LN(e)->info, 1);
            ev.type = 0x11;
            if (btlink_addrcmp(btmgr.localAddr, 6, btmgr_zeroAddr, 6) == 0 &&
                btlink_addrcmp(btmgr.localAddr, 6, LN(e)->addr, 6) == 1) {
                status = btmgr.localF;
                bt_addrClear(btmgr.localAddr);
            }
            if (status == 0x13)
                goto st_same;
            if (status <= 0x13) {
                if (status == 5)
                    goto st_same;
                if (status <= 5) {
                    register int z __asm__("r1") = 0;
                    if (status == 0)
                        goto st_13;
                    ev.f4 = z;
                    goto st_done;
                }
                if (status == 8)
                    goto st_same;
                goto st_zero;
            }
            if (status == 0x16)
                goto st_same;
            if (status <= 0x16) {
                if (status == 0x14)
                    goto st_same;
                if (status == 0x15)
                    goto st_same;
                goto st_zero;
            }
            if (status == 0x21)
                goto st_same;
            if (status <= 0x21) {
                if (status == 0x1a)
                    goto st_same;
                goto st_zero;
            }
            if (status == 0x29)
                goto st_same;
        st_zero:
            ev.f4 = 0;
            goto st_done;
        st_13:
            ev.f4 = 0x13;
            goto st_done;
        st_same:
            ev.f4 = status;
        st_done:;
            ev.fc = (int)str;
            btmgr_notify(&ev);
        }
        break;
    case 7:
        bt_addrToStr(LN(e)->addr, str);
        if (__builtin_expect(e->status == 0, 0)) {
            if (LN(e)->type == 8)
                btmgr_writeSupervisionTimeout(e);
            btmgr_devAdd((struct btmgr_dev *)LN(e), 2);
            bt_devAddUnknown(str);
            bt_devSetState(str, LN(e)->info, 2);
            ev.type = 0x10;
            ev.f4 = (int)str;
        } else {
            ev.type = 0x11;
            ev.fc = (int)str;
            ev.f8 = bt_evToState(e->status);
        }
        btmgr_notify(&ev);
        break;
    case 10:
        if (e->status != 0)
            ev.type = 0xc;
        else {
            ev.type = 0xb;
            switch (B8(e)) {
            case 0: ev.f4 = B8(e); break;
            case 2: ev.f4 = B8(e); break;
            case 3: ev.f4 = B8(e); break;
            case 0x13: ev.f4 = B8(e); break;
            }
        }
        btmgr_notify(&ev);
        break;
    case 0xc:
        bt_addrToStr(LN(e)->addr, str);
        break;
    case 0xe:
        if (btmgr_devFind(LN(e)->addr, &owner, &state) != 0 && B0C(e) != btmgr.scanMode && btmgr.scanMode == 0) {
            int flag = 1;
            switch (owner) {
            case 1:
                flag &= btmgr.connectable;
                break;
            case 2:
                flag &= btmgr.discoverable;
                break;
            }
            if (flag == 0 && bt_lnkRelease(0, LN(e), 0x13, 1) == 0) {
                StarRec_PAL_memcpy(btmgr.localAddr, LN(e)->addr, 6);
                btmgr.localF = 0x21;
            }
        }
        break;
    case 5:
    case 0x10:
        btmgr_scoDefaultPktType(e);
        break;
    case 0x65:
        btmgr.state = 1;
        btmgr.busy = 0;
        ev.type = 0x12;
        btmgr_notify(&ev);
        break;
    case 0x66:
        btmgr.busy = 1;
        ev.type = 0x14;
        btmgr_notify(&ev);
        break;
    case 0x67:
        btmgr.state = 0;
        break;
    case 0x68:
        ev.type = 0x13;
        btmgr_notify(&ev);
        break;
    case 0x11:
        if (e->status != 0)
            ev.type = 6;
        else {
            if (bt_isValidUtf8(LN(e)->name) == 0)
                *LN(e)->name = 0;
            if (btmgr.nameCb != 0) {
                StarRec_PAL_strncpy(btmgr.nameCb, LN(e)->name, btmgr.nameFlag);
                ((char *)btmgr.nameCb)[btmgr.nameFlag] = 0;
            }
            bt_addrToStr(LN(e)->addr20, str);
            bt_devSetName(str, LN(e)->name, 0);
            ev.type = 5;
            ev.f4 = (int)LN(e)->name;
        }
        btmgr_notify(&ev);
        break;
    case 0x14:
        ev.type = 0xf;
        ev.f4 = (int)bt_addrToStr(LN(e)->addr, str);
        btmgr_notify(&ev);
        bt_lnkAcceptRole(LN(e), btmgr.scanMode);
        break;
    case 0xb:
    case 0x15:
        btmgr_writeSupervisionTimeout(e);
        break;
    case 0x2a:
        if (e->status == 0)
            bt_lnkSetAuth(LN(e), 1, 0, 0);
        break;
    case 0x2b:
        b = e->status;
        r = btmgr_devFind(LN(e)->addr, &owner2, &state2);
        if (b == 0 && r != 0)
            *state2 = 0;
        if (b == 0xf2 && r != 0)
            *state2 = 1;
        if (e->status == 0) {
            bt_addrToStr(LN(e)->addr, str);
            bt_devAddUnknown(str);
            ev.type = 7;
            ev.f4 = (int)str;
            ev.fc = (int)LN(e);
            ev.f8 = 0;
            m = btmgr.modules;
            goto mod_test;
        mod_body:
            if (LN(e)->f48 != 0 && LN(e)->f48 == m->f18)
                ev.f8 = (int)m->name;
            m++;
        mod_test:
            if (m->start != 0)
                goto mod_body;
            btmgr_notify(&ev);
        }
        break;
    case 0x2c:
        ev.type = 8;
        ev.f4 = (int)bt_addrToStr(LN(e)->addr, str);
        btmgr_notify(&ev);
        break;
    case 0x2f:
        ev.type = 0xd;
        switch (B8(e)) {
        case 1:
        case 2:
        case 3:
            ev.f8 = 0;
            break;
        case 4:
        case 5:
            ev.f8 = 1;
        }
        if (F0C(e) == 1)
            ev.f4 = 1;
        else
            ev.f4 = 0;
        btmgr_notify(&ev);
        break;
    }
}
