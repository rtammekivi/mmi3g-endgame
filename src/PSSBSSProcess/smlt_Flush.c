/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt_cfg {
    int f0;
    unsigned char kind;
    unsigned char mode;
};

struct smlt_hdr {
    char pad0[8];
    unsigned short maxLen;
};

struct smlt_link {
    char *name;
    int known;
};

struct simap_addr {
    unsigned char b[6];
};

struct obsrv_conn {
    unsigned char op;
    char pad1[3];
    struct simap_addr addr;
    unsigned char type;
    unsigned char f1;
    unsigned short f2;
    int f10;
    const void *target;
    unsigned short tlen;
    unsigned char f1a;
};

struct smlt {
    struct smlt_hdr *hdr;
    struct smlt_link *link;
    char pad8[8];
    const char *addr;
    int more;
    char pad24[8];
    struct smlt_cfg *cfg;
    char pad36[4];
    unsigned char connected;
    char pad41[7];
    unsigned char f48;
    char pad49[3];
    char obex[0x18c - 52];
    char sreg[0x2e8 - 0x18c];
    struct obsrv_conn conn;
    int pending;
    char pad308[0x33c - 0x308];
    int connId;
    int final;
};

extern const char smlt_targetDm[] __asm__("d_082d2fbc");
extern const char smlt_targetSync[] __asm__("d_082d2f98");
extern const char s_SYNCML_SYNC[] __asm__("s_082d2fe0");
extern const char s_SYNCML_DM[] __asm__("s_082d2fec");

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
struct simap_addr simap_str2addr(const char *s) __asm__("FUN_081e981c");
int obex_srvBind(void *sreg, void *o, struct obsrv_conn *c) __asm__("FUN_081e62d8");
int obex_putStr(void *o, unsigned char id, const void *data, unsigned short len) __asm__("FUN_081e3f14");
int obex_srvRequest(void *o, unsigned char op, int body, int more) __asm__("FUN_081e32a8");
int obex_putU32(void *o, unsigned char id, unsigned val) __asm__("FUN_081e3e84");
void obex_srvSendDone(void *o) __asm__("FUN_081e35d4");
unsigned short bt_os_strlen(const char *s) __asm__("FUN_081d5cac");
int obex_srvSend(void *o, void *body, int final) __asm__("FUN_081e33e4");

int smlt_Flush(void *p) __asm__("FUN_080b3e04");

int smlt_Flush(void *p)
{
    struct smlt *t = p;
    int r;
    unsigned char op;
    const char *addr;

    if (t->connected == 0) {
        struct smlt *o = t;

        t->f48 = 0;
        addr = t->addr;
        op = t->conn.op;
        bt_memset(&t->conn, 0, sizeof(t->conn));
        t->conn.op = op;
        if (op == 4) {
            if (t->cfg->mode == 2)
                t->conn.target = smlt_targetDm;
            else
                t->conn.target = smlt_targetSync;
            o->conn.addr = simap_str2addr(addr);
            o->conn.tlen = 35;
            o->conn.f1a = 6;
        }
        o->connId = -1;
        r = obex_srvBind(o->sreg, o->obex, &o->conn);
        if (r == 0) {
            if ((o->cfg->mode & 3) != 0)
                obex_putStr(o->obex, 0x46, s_SYNCML_SYNC, 11);
            else
                obex_putStr(o->obex, 0x46, s_SYNCML_DM, 9);
            r = obex_srvRequest(o->obex, 0, 0, 0);
        } else if (r == 2)
            o->connected = 1;
    } else if (t->more != 0) {
        obex_putU32(t->obex, 0xcb, t->connId);
        obex_putStr(t->obex, 0x42, t->link->name, bt_os_strlen(t->link->name) + 1);
        if (t->link->known == 0)
            obex_putU32(t->obex, 0xc3, t->hdr->maxLen);
        r = obex_srvSend(t->obex, t, t->final);
    } else {
        if (t->pending == 1) {
            t->pending = 0;
            obex_srvSendDone(t->obex);
            return 2;
        }
        return 2;
    }
    return r;
}
