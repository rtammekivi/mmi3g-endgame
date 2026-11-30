/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct obsrv_tag {
    unsigned char *data;
    unsigned char len;
};

struct obsrv_ev {
    int code;
    void *a;
    unsigned int b;
};

struct obsrv_req {
    char pad0[0x0c];
    void *hdrs;
    void *tags;
    int busy;
    int fc8;
    struct obsrv_tag name;
    struct obsrv_tag fd4;
    struct obsrv_tag type;
    struct obsrv_tag info;
};

struct obsrv_p {
    char pad0[0x68];
    int state;
    char pad6c[0x7c - 0x6c];
    struct obsrv_ev ev;
    char pad88[0xb0 - 0x88];
    struct obsrv_req req;
    char padEc[0xec - 0xec];
    unsigned char type[0x11];
    unsigned char info[0x15];
    unsigned char name[0x116 - 0x112];
    unsigned char colon;
    unsigned char text[0x228 - 0x117];
    char timer[0x14];
};

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
unsigned int StarRec_PAL_GetTickCount(void) __asm__("FUN_080490bc");
void *obsrv_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");
void bt_timerStop(void *t, int f) __asm__("FUN_081e9984");
int obex_srvConnectReq(struct obsrv_p *p, struct obsrv_req *r) __asm__("FUN_082250d8");
void obsrv_close(struct obsrv_p *p) __asm__("FUN_0820ea38");

int obsrv_pullEntry(struct obsrv_p *p, const char *type, const char *info) __asm__("FUN_0820f7c0");

int obsrv_pullEntry(struct obsrv_p *p, const char *type, const char *info)
{
    int ret = 0;
    unsigned int ilen = 0;
    unsigned int tlen;
    unsigned int t;

    if (p == 0)
        return 3;
    if (type == 0)
        return 3;
    tlen = StarRec_PAL_strlen(type);
    if (tlen > 17)
        return 3;
    if (info != 0) {
        ilen = StarRec_PAL_strlen(info);
        if (ilen > 21)
            return 3;
    }
    if (p->req.busy == 1)
        ret = 5;
    else {
        t = StarRec_PAL_GetTickCount();
        p->name[0] = t;
        p->name[1] = t >> 8;
        p->name[2] = t >> 16;
        p->name[3] = t >> 24;
        p->colon = ':';
        obsrv_memcpy(p->text, type, tlen);
        p->req.name.data = p->name;
        p->req.name.len = tlen + 5;
        obsrv_memcpy(p->type, type, tlen);
        p->req.type.data = p->type;
        p->req.type.len = tlen;
        if (info != 0) {
            obsrv_memcpy(p->info, info, ilen);
            p->req.info.data = p->info;
            p->req.info.len = ilen;
        } else {
            p->req.info.data = 0;
            p->req.info.len = 0;
        }
        bt_timerStop(p->timer, 1);
        p->req.busy = 1;
        if (p->state == 7) {
            p->req.hdrs = &p->req.fc8;
            p->req.tags = &p->req.type;
            if (obex_srvConnectReq(p, &p->req) != 2) {
                p->ev.code = 2;
                p->ev.a = 0;
                p->state = 3;
                obsrv_close(p);
            }
        }
    }
    return ret;
}
