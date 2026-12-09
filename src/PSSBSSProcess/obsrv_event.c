/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct obsrv_hdrA {
    unsigned char f0;
    char pad1[0xb];
    unsigned char *data;
    unsigned char len;
    char pad11[3];
};

struct obsrv_hdrB {
    void *data;
    unsigned char len;
    char pad5[3];
};

struct obsrv_req {
    const void *target;
    int f4;
    unsigned char tlen;
    unsigned short fa;
    struct obsrv_hdrA *a;
    struct obsrv_hdrB *b;
};

struct obsrv_tmr {
    int f0;
    int f4;
    void *ctx;
    void (*cb)(void *ctx);
    int f10;
};

struct obsrv_e {
    char pad0[0x68];
    unsigned int state;
    int f6c;
    int busy;
    void *cb;
    void *ctx;
    int code;
    union {
        int a;
        struct {
            unsigned short v;
            unsigned char b;
        } s;
    } a;
    void *b;
    int f88;
    char pad8c[0xa8 - 0x8c];
    unsigned int st;
    unsigned int kind;
    struct obsrv_req req;
    int fc4;
    struct obsrv_hdrA ha;
    struct obsrv_hdrB hb;
    char pade4[0x124 - 0xe4];
    unsigned char f124[4];
    unsigned char f128[0x223 - 0x128];
    unsigned char f223;
    unsigned char f224;
    char pad225[3];
    struct obsrv_tmr tmr;
    int get0;
    int get4;
    int get8;
    int more;
};

struct obsrv_res {
    int code;
    int a;
    void *b;
    int f88;
};

struct obsrv_evt {
    unsigned char type;
    unsigned char sub;
    struct obsrv_e *p;
    unsigned char c;
    char pad9[7];
    unsigned char hid;
    char pad11[7];
    unsigned char *data;
    unsigned short len;
    unsigned short len2;
    unsigned short f20;
    char pad22[0x124 - 0x22];
    unsigned char f124[0x223 - 0x124];
    unsigned char f223;
    unsigned char f224;
};

extern const char obsrv_irmcSync[] __asm__("s_08390380");
extern const unsigned char obsrv_uuid1[] __asm__("d_0839039c");
extern const unsigned char obsrv_uuid2[] __asm__("d_0839038c");

void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");
unsigned short be16_get(const unsigned char *p) __asm__("FUN_081ea024");
void bt_tmrStart(struct obsrv_tmr *t, unsigned int ms, int f) __asm__("FUN_081e99e8");
int obsrv_notify(struct obsrv_e *p) __asm__("FUN_0820e9f2");
void obsrv_close(struct obsrv_e *p) __asm__("FUN_0820ea38");
void obsrv_tmrCb(void *ctx) __asm__("FUN_0820ea50");
int obsrv_disconnect(struct obsrv_e *p) __asm__("FUN_0820ee6c");
int obsrv_destroy(struct obsrv_e **pp) __asm__("FUN_0820ef10");
int obex_srvSend(struct obsrv_e *p, void *data, unsigned char len) __asm__("FUN_082239f0");
int obex_srvResume(struct obsrv_e *p) __asm__("FUN_0822477c");
int obex_srvAccept(struct obsrv_e *p) __asm__("FUN_08224fc0");
int obex_srvRespond(struct obsrv_e *p, struct obsrv_req *r) __asm__("FUN_082250d8");
void obsrv_event(struct obsrv_evt *ev) __asm__("FUN_0820f0f4");

struct obsrv_app {
    char pad[22];
    unsigned short v;
    unsigned char b;
};

static inline void obsrv_appParams(unsigned char *d, unsigned int len, struct obsrv_app *s)
{
    unsigned int i = 0;

    s->v = 0;
    s->b = 0;
    while (i < len) {
        unsigned int n = i + 1;
        unsigned int v = i + 2;

        switch (d[i]) {
        case 8:
            s->v = be16_get(&d[v]);
            break;
        case 9:
            s->b = d[v];
            break;
        }
        i += d[n] + 2;
    }
}

void obsrv_event(struct obsrv_evt *ev)
{
    struct obsrv_e *p = ev->p;
    char name[20];
    struct obsrv_app s;
    unsigned int len;
    register unsigned int alen __asm__("r1");
    unsigned int alen2;

    switch (ev->type) {
    case 2:
        switch (p->st) {
        case 1:
            p->st = 0;
            if (p->kind != 3) {
                p->code = 8;
                obsrv_notify(p);
            } else {
                if (p->more == 0) {
                    obex_srvResume(p);
                    return;
                }
                if (p->get8 == 0)
                    return;
                p->code = 4;
                p->get8 = 0;
                obsrv_notify(p);
            }
            break;
        case 2:
            obex_srvResume(p);
            break;
        }
        break;
    case 5:
        switch (ev->sub) {
        case 1:
            if (ev->hid == 0x4a && ev->f20 == 0) {
                len = ev->len;
                if (len < 20) {
                    StarRec_PAL_memcpy(name, ev->data, len);
                    name[len] = 0;
                } else {
                    StarRec_PAL_memcpy(name, ev->data, 20);
                    name[19] = 0;
                }
            }
            break;
        case 5:
            if (ev->hid == 0x4c && ev->f20 == 0 && (alen2 = ev->len2, alen = ev->len, alen == alen2)) {
                obsrv_appParams(ev->data, alen, &s);
                p->code = 7;
                p->a.s.v = s.v;
                p->a.s.b = s.b;
                obsrv_notify(p);
            }
            break;
        }
        break;
    case 9:
        switch (ev->sub) {
        case 1:
            if (p->f6c != 0) {
                if (obex_srvAccept(p) == 2)
                    p->state = 5;
            } else {
                p->state = 6;
                if (p->kind == 3)
                    p->get4 = 0;
                p->code = 1;
                obsrv_notify(p);
            }
            break;
        case 2:
            p->code = 3;
            p->a.a = 2;
            p->state = 3;
            obsrv_close(p);
            break;
        case 3:
            p->get8 = 0;
            p->code = 4;
            obsrv_notify(p);
            p->get4 = 0;
            p->code = 9;
            obsrv_notify(p);
            break;
        case 4:
            break;
        case 5:
            p->code = 11;
            obsrv_notify(p);
            break;
        case 6:
            p->code = 13;
            obsrv_notify(p);
            break;
        case 7:
            p->code = 18;
            obsrv_notify(p);
            break;
        }
        break;
    case 10:
        switch (ev->sub) {
        case 1:
            p->code = 2;
            switch (ev->c) {
            case 0x43:
                p->a.a = 0x43;
                p->state = 3;
                obsrv_close(p);
                break;
            case 0x41:
                if (p->fc4 != 0) {
                    p->req.a = &p->ha;
                    p->req.b = &p->hb;
                    if (obex_srvRespond(p, &p->req) == 2)
                        return;
                    p->a.a = 0;
                    p->state = 3;
                    obsrv_close(p);
                } else if (p->state == 7) {
                    p->a.a = 0x41;
                    p->state = 3;
                    obsrv_close(p);
                } else {
                    p->state = 7;
                    return;
                }
                break;
            default:
                p->a.a = 0;
                p->state = 3;
                obsrv_close(p);
                break;
            }
            break;
        case 2:
            p->code = 3;
            p->a.a = 2;
            p->state = 3;
            obsrv_close(p);
            break;
        case 3:
            p->get4 = 0;
            if (p->get8 != 0) {
                p->get8 = 0;
                p->code = 5;
                obsrv_notify(p);
            }
            p->code = 10;
            obsrv_notify(p);
            if (p->f6c != 0)
                obsrv_disconnect(p);
            break;
        case 4:
            break;
        case 5:
            p->code = 12;
            switch (ev->c) {
            case 0x40:
                p->a.a = 0x40;
                break;
            case 0x43:
                p->a.a = 0x43;
                break;
            case 0x53:
                p->a.a = 0x53;
                break;
            case 0x51:
                p->a.a = 0x51;
                break;
            case 0x41:
                p->a.a = 0x41;
                break;
            case 0x4c:
                p->a.a = 0x4c;
                break;
            case 0x44:
                p->a.a = 0x44;
                break;
            case 0x46:
                p->a.a = 0x46;
                break;
            case 0x61:
                p->a.a = 0x61;
                break;
            case 0x80:
                p->a.a = 0x80;
                break;
            case 0x82:
                p->code = 18;
                break;
            default:
                p->a.a = 0;
                break;
            }
            obsrv_notify(p);
            break;
        case 6:
            p->code = 14;
            switch (ev->c) {
            case 0x40:
                p->a.a = 0x40;
                break;
            case 0x43:
                p->a.a = 0x43;
                break;
            case 0x53:
                p->a.a = 0x53;
                break;
            case 0x51:
                p->a.a = 0x51;
                break;
            case 0x41:
                p->a.a = 0x41;
                break;
            case 0x4c:
                p->a.a = 0x4c;
                break;
            case 0x44:
                p->a.a = 0x44;
                break;
            case 0x46:
                p->a.a = 0x46;
                break;
            default:
                p->a.a = 0;
                break;
            }
            obsrv_notify(p);
            break;
        }
        break;
    case 11:
        if (p->f6c != 0) {
            p->state = 3;
            obsrv_close(p);
        } else {
            switch (p->kind) {
            case 0:
                p->req.target = obsrv_irmcSync;
                p->req.tlen = 9;
                break;
            case 1:
                p->req.target = obsrv_uuid1;
                p->req.tlen = 16;
                break;
            case 2:
                p->req.target = obsrv_uuid2;
                p->req.tlen = 16;
                break;
            case 3:
                p->req.target = 0;
                p->req.tlen = 0;
                break;
            }
            p->req.f4 = 0;
            p->req.fa = 0;
            p->req.a = 0;
            p->req.b = 0;
            p->fc4 = 0;
            if (obex_srvRespond(p, &p->req) != 2) {
                p->code = 2;
                p->a.a = 0;
                p->state = 3;
                obsrv_close(p);
            } else
                p->state = 4;
        }
        break;
    case 12:
        if (p->busy != 0) {
            p->state = 1;
            obsrv_destroy(&p);
            return;
        }
        if (p->f6c != 0 && p->state != 7) {
            p->code = 3;
            p->a.a = 2;
        } else {
            switch (p->state) {
            case 2:
                p->code = 2;
                p->a.a = 0;
                break;
            case 6:
                p->code = 3;
                p->a.a = 1;
                break;
            case 7:
                p->code = 2;
                p->a.a = 0x41;
                break;
            }
        }
        p->state = 1;
        p->f6c = 0;
        obsrv_notify(p);
        break;
    case 14:
        p->state = 1;
        p->code = 2;
        p->a.a = 1;
        obsrv_notify(p);
        break;
    case 3:
        if (p->fc4 == 1) {
            p->code = 17;
            p->fc4 = 0;
        } else {
            p->ha.f0 = ev->f224;
            StarRec_PAL_memcpy(p->f128, ev->f124, ev->f223);
            p->ha.data = p->f128;
            p->ha.len = ev->f223;
            p->tmr.cb = obsrv_tmrCb;
            p->tmr.ctx = p;
            bt_tmrStart(&p->tmr, 60000, 1);
            {
                struct obsrv_res *r;
                p->code = 15;
                r = (struct obsrv_res *)&p->code;
                r->code = 15;
                r->a = ev->f224 & 1;
                if (ev->f124 != 0 && ev->f124[0] == 0) {
                    r->b = ev->f124 + 1;
                    r->f88 = ev->f223;
                } else {
                    r->b = 0;
                    r->f88 = 0;
                }
            }
        }
        obsrv_notify(p);
        break;
    case 4:
        if (obex_srvSend(p, p->hb.data, p->hb.len) != 0)
            p->code = 16;
        else {
            p->code = 17;
            p->f6c = 1;
        }
        p->fc4 = 0;
        obsrv_notify(p);
        break;
    }
}
