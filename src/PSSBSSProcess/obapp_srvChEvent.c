/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sv_sec {
    unsigned char f0[0x2c];
    unsigned char req[8];
    void (*cb)(void *ev);
    int f38;
    struct sv_sec *self;
    int f40;
};

struct sv_ctl {
    int f0;
    int f4;
    int f8;
    int fc;
};

struct sv_sub {
    unsigned char f0[0x20];
    unsigned char state;
    unsigned char mode;
    unsigned char f22[2];
    struct sv_sec *sec;
    int f28;
};

struct sv_ent {
    unsigned char f0[0x27c];
    struct sv_sub sub;
    unsigned char a[0x3a8 - 0x2a8];
    unsigned short apos;
    unsigned char b[0x3b8 - 0x3aa];
    unsigned short bpos;
    unsigned char f3ba[2];
    int f3bc;
    unsigned char hid;
    unsigned char f3c1[3];
    int val;
    void *data;
    unsigned short len;
    unsigned short f3ce;
    unsigned short f3d0;
    unsigned char hbuf[0x4d4 - 0x3d2];
    unsigned char chal[0x5e5 - 0x4d4];
    unsigned char resp[0x61c - 0x5e5];
    int f61c;
    unsigned char flags;
    unsigned char f621[7];
    unsigned char f628;
};

struct sv_ev {
    unsigned char code;
    unsigned char f1[3];
    struct sv_ent *e;
    unsigned char hid;
    unsigned char f9;
    unsigned short f10;
    unsigned short f12;
    unsigned short f14;
    void *data;
    int val;
};

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void obapp_append(unsigned char *buf, unsigned short *pos, unsigned short max, const void *src, unsigned short n) __asm__("FUN_08223fa0");
void obapp_appendU(unsigned char *buf, unsigned short *pos, unsigned short max, const void *src, unsigned short n) __asm__("FUN_08223fe0");
void obapp_srvEvent(struct sv_ent *e, unsigned char ev) __asm__("FUN_08223efc");
void obapp_srvReset(struct sv_ent *e, unsigned char mode) __asm__("FUN_08223f4c");
void obapp_findOwner(struct sv_ent *e) __asm__("FUN_08224000");
void obapp_setState(struct sv_ent *e, unsigned char st) __asm__("FUN_082240b0");
void obsrv_secEvent(void *ev) __asm__("FUN_0822563c");
int obex_lowerCtl(struct sv_ent *o, void *arg) __asm__("FUN_081e5d4c");
int obex_serverRespond(struct sv_ent *o, unsigned char op) __asm__("FUN_081e4d70");
int bt_secAdd(void *s) __asm__("FUN_081f0ae8");
int obex_parseAuthChallenge(struct sv_ent *e, void *out) __asm__("FUN_082314a0");
int obex_parseAuthResponse(struct sv_ent *e, void *out) __asm__("FUN_0823158c");

void obapp_srvChEvent(struct sv_ev *ev) __asm__("FUN_0822523c");

static inline void obapp_srvHeader(struct sv_ev *const ev)
{
    struct sv_ent *s = ev->e;
    unsigned char hid;

    switch (s->sub.mode) {
    case 3:
    case 5:
        switch (ev->hid) {
        case 1:
            obapp_appendU(s->a, &s->apos, 0x80, ev->data, ev->f14);
            return;
        case 0x42:
            obapp_append(s->b, &s->bpos, 13, ev->data, ev->f14);
            return;
        case 0xc3:
            s->f3bc = ev->val;
            break;
        }
        break;
    case 6:
        if (ev->hid == 1) {
            if (ev->f10 == 0)
                s->sub.f28 = 1;
            else
                s->sub.f28 = 0;
            obapp_appendU(s->a + 2, (unsigned short *)s->b, 0x80, ev->data, ev->f14);
            return;
        }
        break;
    }
    switch (ev->hid) {
    case 0x4d:
        if (obex_parseAuthChallenge(ev->e, s->chal) == 0)
            return;
        s->flags |= 2;
        obapp_setState(ev->e, 3);
        return;
    case 0x4e:
        if (obex_parseAuthResponse(ev->e, s->resp) == 0)
            return;
        s->flags |= 4;
        obapp_setState(ev->e, 4);
        return;
    }
    hid = ev->hid;
    if (hid == 0x46 || hid == 0xcb)
        return;
    s->hid = ev->hid;
    if ((hid & 0xc0) == 0x80 || (hid & 0xc0) == 0xc0)
        s->val = ev->val;
    else if ((hid & 0xc0) == 0) {
        obapp_appendU(s->hbuf, &s->len, 0x80, ev->data, ev->f14);
        if (ev->f12 != 0)
            return;
        s->data = s->hbuf;
    } else {
        s->f3ce = ev->f10;
        s->f3d0 = ev->f12;
        s->len = ev->f14;
        s->data = ev->data;
    }
    obapp_setState(ev->e, 5);
    bt_memset(&s->hid, 0, 0x114);
}

void obapp_srvChEvent(struct sv_ev *ev)
{
    struct sv_ent *e = ev->e;
    struct sv_ctl ctl;
    struct sv_sub *g;
    struct sv_sec *c;
    int ret;

    switch (ev->code) {
    case 15:
        e->f61c = 1;
        if (e->sub.state == 0 && e->sub.sec == 0)
            obapp_setState(ev->e, 1);
        g = &e->sub;
        if (g->sec != 0) {
            if ((e->flags & 16) == 0) {
                obex_lowerCtl(e, &ctl);
                g->sec->f38 = ctl.fc;
            }
            c = g->sec;
            c->cb = obsrv_secEvent;
            c->self = c;
            c->f40 = 1;
            ret = bt_secAdd(c->req);
            if (ret != 0 && ret != 2)
                ret = 20;
            if (ret != 0) {
                if (ret == 2)
                    return;
                obex_serverRespond(e, 0x41);
            }
        }
        __asm__ volatile ("" : : "r" (ev));
        obapp_setState(ev->e, 2);
        break;
    case 14:
        obapp_setState(ev->e, 6);
        break;
    case 1:
        e->flags |= 1;
        e->sub.mode = 0;
        obapp_srvEvent(ev->e, 11);
        break;
    case 2:
        if ((e->flags & 1) != 0 || (e->flags & 16) != 0) {
            e->flags &= 0xee;
            e->sub.mode = 0;
            obapp_srvEvent(ev->e, 12);
        }
        break;
    case 5:
        obapp_srvHeader(ev);
        break;
    case 13:
        e->sub.mode = 4;
        obapp_setState(ev->e, 8);
        break;
    case 12:
        obapp_setState(ev->e, 7);
        break;
    case 4:
        if (e->sub.state != 0) {
            if (e->f628 != 0) {
                e->sub.mode = e->f628;
                e->f628 = 0;
            }
            obapp_setState(ev->e, 10);
        }
        e->sub.mode = 0;
        break;
    case 3:
        obapp_setState(ev->e, 9);
        e->sub.mode = 0;
        break;
    case 6:
        obapp_srvReset(ev->e, 3);
        break;
    case 7:
        obapp_srvReset(ev->e, 5);
        break;
    case 8:
        obapp_srvReset(ev->e, 6);
        e->a[0] = ev->hid;
        break;
    case 9:
        obapp_srvReset(ev->e, 1);
        break;
    case 10:
        obapp_srvReset(ev->e, 2);
        break;
    case 11:
        e->f628 = e->sub.mode;
        obapp_srvReset(ev->e, 7);
        obapp_findOwner(ev->e);
        obapp_setState(ev->e, 1);
        break;
    }
}
