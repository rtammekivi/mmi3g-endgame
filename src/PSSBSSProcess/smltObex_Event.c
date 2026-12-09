/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt_cfg {
    int f0;
    unsigned char kind;
    unsigned char mode;
};

struct smlt_hdr {
    char pad0[8];
    unsigned short maxLen;
    unsigned short len;
};

struct smlt_link {
    char *name;
    int known;
};

struct smlt {
    struct smlt_hdr *hdr;
    struct smlt_link *link;
    int more;
    char pad12[24 - 12];
    int body;
    char pad28[32 - 28];
    struct smlt_cfg *cfg;
    char pad36[4];
    unsigned char connected;
    char pad41[44 - 41];
    int busy;
    unsigned char retries;
    char pad49[3];
    char obex[0x304 - 52];
    int pending;
    char pad308[0x33c - 0x308];
    int connId;
    int final;
};

struct smlt_obexEv {
    unsigned char type;
    unsigned char sub;
    char pad2[2];
    char *obex;
    unsigned char rsp;
    char pad9[20 - 9];
    int connId;
};

struct smlt_timer {
    char pad0[8];
    struct smlt *t;
    void (*fn)(void *ev);
};

extern struct smlt_timer smlt_timer __asm__("d_083b7c18");
extern const char s_SYNCML_SYNC[] __asm__("s_082d2fe0");
extern const char s_SYNCML_DM[] __asm__("s_082d2fec");

int obex_putStr(void *o, unsigned char id, const void *data, unsigned short len) __asm__("FUN_081e3f14");
int obex_srvRequest(void *o, unsigned char op, int body, int more) __asm__("FUN_081e32a8");
void obex_srvSendDone(void *o) __asm__("FUN_081e35d4");
void bt_timerStart(void *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");
void smlt_Notify(int ev, struct smlt *t, int status) __asm__("FUN_080b3b80");
int smlt_Flush(struct smlt *t) __asm__("FUN_080b3e04");
int smlt_Put(struct smlt *t) __asm__("FUN_080b3f90");
void smlt_Next(struct smlt *t) __asm__("FUN_080b402c") __attribute__((nothrow));
void smlt_Continue(void *ev) __asm__("FUN_080b4120");

void smltObex_Event(struct smlt_obexEv *ev) __asm__("FUN_080b4154");

void smltObex_Event(struct smlt_obexEv *ev)
{
    struct smlt *t = (struct smlt *)(ev->obex - 52);
    int code;
    int r;

    switch (ev->type) {
    case 1:
        if (t->cfg->mode & 3)
            obex_putStr(t->obex, 70, s_SYNCML_SYNC, 11);
        else
            obex_putStr(t->obex, 70, s_SYNCML_DM, 9);
        r = obex_srvRequest(t->obex, 0, 0, 0);
        t->connected = 2;
        t->retries = 0;
        break;
    case 7:
        code = 33;
        goto down;
    case 6:
        code = 34;
        goto down;
    case 2:
        code = 3;
    down:
        t->connected = 0;
        if (t->hdr != 0)
            smlt_Notify(1, t, code);
        else if (t->more != 0)
            smlt_Notify(2, t, code);
        else if (t->busy == 0)
            smlt_Notify(3, t, code);
        if (t->busy != 0)
            smlt_Notify(3, t, 0);
        t->busy = 0;
        return;
    case 5:
        if (ev->rsp == 0xcb)
            t->connId = ev->connId;
        return;
    case 3:
        if (ev->sub == 1) {
            t->connected = 2;
            smlt_Next(t);
            return;
        }
        if (ev->sub == 0) {
            t->connected = 3;
            if (t->connId == -1) {
                r = 1;
                break;
            }
            if (t->hdr == 0)
                return;
            if (t->final == 0) {
                r = smlt_Flush(t);
                break;
            }
            smlt_timer.t = t;
            smlt_timer.fn = smlt_Continue;
            bt_timerStart(&smlt_timer, 2000, 1);
            r = 2;
            break;
        }
        if (t->more != 0)
            smlt_Notify(2, t, 0);
        else if (t->hdr != 0)
            smlt_Notify(1, t, 0);
        return;
    case 4:
        if (ev->sub == 3 && ev->rsp == 0x48 && t->body != 0 && t->busy == 0 && ++t->retries < 3) {
            r = smlt_Put(t);
        } else {
            if (ev->sub == 1)
                t->connected = 2;
            if (ev->rsp != 0x80)
                smlt_Next(t);
            return;
        }
        break;
    case 8:
        t->pending = 1;
        if (ev->sub == 2) {
            if ((t->hdr != 0 && t->hdr->len < t->hdr->maxLen) || (t->link != 0 && t->link->known == 0)) {
                t->pending = 0;
                obex_srvSendDone(t->obex);
            }
            if (t->hdr != 0 && t->link->known != 0 && t->hdr->len == t->hdr->maxLen)
                smlt_Notify(1, t, 0);
        } else if (ev->sub == 3) {
            t->pending = 0;
            obex_srvSendDone(t->obex);
        }
        return;
    default:
        return;
    }
    if (r != 2)
        smlt_Next(t);
}
