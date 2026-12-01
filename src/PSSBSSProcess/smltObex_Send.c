/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smltObex_req {
    const char *type;
};

struct smltObex_conn {
    int f0;
    unsigned char state;
    unsigned char flags;
};

struct smltObex_srv {
    int f0;
    int f4;
    int f8;
    struct smltObex_req *req;
    int f16;
    int f20;
    int active;
    int f28;
    struct smltObex_conn *conn;
    int f36[4];
    char obex[776];
    unsigned int connId;
};

int obex_putU32(void *o, unsigned char id, unsigned val) __asm__("FUN_081e3e84");
unsigned short bt_os_strlen(const char *s) __asm__("FUN_081d5cac");
int obex_putRaw(void *o, unsigned char id, const void *data, unsigned short len) __asm__("FUN_081e3f14");
int obex_srvRequest(void *o, unsigned char op, void *arg, int final) __asm__("FUN_081e32a8");

extern const char s_wbxml[] __asm__("s_082d2ff8");
extern const char s_dmWbxml[] __asm__("s_082d3018");

int smltObex_Send(struct smltObex_srv *t) __asm__("FUN_080b3f90");

int smltObex_Send(struct smltObex_srv *t)
{
    int ret = 1;
    struct smltObex_req *r;

    if (t->active != 0 && t->conn->state == 1) {
        register struct smltObex_srv *s __asm__("r10") = t;
        register char *ob __asm__("r8");
        if (t->conn->flags & 3)
            t->req->type = s_wbxml;
        else
            t->req->type = s_dmWbxml;
        ob = s->obex;
        obex_putU32(ob, 0xcb, s->connId);
        r = s->req;
        obex_putRaw(ob, 0x42, r->type, bt_os_strlen(r->type) + 1);
        ret = obex_srvRequest(ob, 3, s, 0);
    }
    return ret;
}
