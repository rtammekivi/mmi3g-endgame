/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct obapp_sh {
    unsigned char f0[0x60];
    int f60;
};

struct obapp_sent {
    unsigned char f0[0x2b4];
    unsigned char state;
    unsigned char mode;
    unsigned char f2b6[2];
    struct obapp_sh *owner;
    unsigned char f2bc;
    unsigned char f2bd[3];
    int f2c0;
    unsigned char hid;
    unsigned char f2c5[3];
    int val;
    void *data;
    unsigned short len;
    unsigned short f2d2;
    unsigned short f2d4;
    unsigned char buf[0x3d8 - 0x2d6];
    unsigned char chal[0x4e9 - 0x3d8];
    unsigned char resp[0x520 - 0x4e9];
    unsigned char flags;
};

struct obex_sev {
    unsigned char code;
    unsigned char f1[3];
    struct obapp_sent *e;
    unsigned char hid;
    unsigned char f9;
    unsigned short f10;
    unsigned short f12;
    unsigned short f14;
    void *data;
    int val;
};

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void obapp_appendU(unsigned char *buf, unsigned short *pos, unsigned short max, const void *src, unsigned short n) __asm__("FUN_08223fe0");
void obapp_notify(struct obapp_sent *e, unsigned char st) __asm__("FUN_08224208");
void obapp_notifyAll(struct obapp_sent *e, unsigned char st) __asm__("FUN_08224270");
int obex_parseAuthChallenge(struct obapp_sent *e, void *out) __asm__("FUN_082314a0");
int obex_parseAuthResponse(struct obapp_sent *e, void *out) __asm__("FUN_0823158c");

void obex_srvChEvent(struct obex_sev *ev) __asm__("FUN_0822432c");

void obex_srvChEvent(struct obex_sev *ev)
{
    struct obapp_sent *e = ev->e;
    struct obapp_sent *s;
    unsigned char hid;

    switch (ev->code) {
    case 8:
        obapp_notify(ev->e, 2);
        break;
    case 1:
        e->flags |= 1;
        obapp_notifyAll(ev->e, 11);
        break;
    case 2:
        e->flags &= 0xf6;
        obapp_notifyAll(ev->e, 12);
        break;
    case 3:
        e->f2bc = 32;
        obapp_notify(ev->e, 9);
        break;
    case 4:
        e->f2bc = ev->hid;
        if (e->f2bc == 0x80) {
            e->flags &= 0xf6;
            obapp_notify(ev->e, 10);
            obapp_notifyAll(ev->e, 12);
        } else
            obapp_notify(ev->e, 10);
        break;
    case 7:
        e->flags &= 0xf7;
        obapp_notify(ev->e, 14);
        break;
    case 6:
        e->flags &= 0xf7;
        obapp_notify(ev->e, 13);
        break;
    case 5:
        s = ev->e;
        switch (s->mode) {
        case 1:
            if (ev->hid == 0xcb) {
                s->owner->f60 = ev->val;
                return;
            }
            break;
        case 5:
            if (ev->hid == 0xc3)
                s->f2c0 = ev->val;
            break;
        }
        switch (ev->hid) {
        case 0x4d:
            if (obex_parseAuthChallenge(ev->e, s->chal) == 0)
                break;
            s->flags |= 2;
            obapp_notify(ev->e, 3);
            break;
        case 0x4e:
            if (obex_parseAuthResponse(ev->e, s->resp) == 0)
                break;
            s->flags |= 4;
            obapp_notify(ev->e, 4);
            break;
        default:
            hid = ev->hid;
            if (hid == 0x46 || hid == 0xcb)
                break;
            s->hid = ev->hid;
            if ((hid & 0xc0) == 0x80 || (hid & 0xc0) == 0xc0)
                s->val = ev->val;
            else if ((hid & 0xc0) == 0) {
                obapp_appendU(s->buf, &s->len, 0x80, ev->data, ev->f14);
                if (ev->f12 != 0)
                    break;
                s->data = s->buf;
            } else {
                s->f2d2 = ev->f10;
                s->f2d4 = ev->f12;
                s->len = ev->f14;
                s->data = ev->data;
            }
            obapp_notify(ev->e, 5);
            bt_memset(&s->hid, 0, 0x114);
        }
        break;
    }
}
