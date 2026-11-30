/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt {
    void *rx;
    int f4;
    void *tx;
    char pad12[28];
    unsigned char state;
    char pad41[3];
    void *pending;
    int f48;
    char obex[0x18c - 52];
    char link[0x33c - 0x18c];
    unsigned int connId;
};

int obex_putU32(void *o, unsigned char id, unsigned val) __asm__("FUN_081e3e84");
int obex_srvRequest(void *o, unsigned char op, int body, int more) __asm__("FUN_081e32a8");
void obex_resetF124(void *o) __asm__("FUN_081e3d90");
int oppsrv_obexDisconnect(char *l, char *o, int a) __asm__("FUN_081e5c78");
void smlt_Notify(int ev, struct smlt *t, int r) __asm__("FUN_080b3b80");

void smlt_Next(struct smlt *t) __asm__("FUN_080b402c");

void smlt_Next(struct smlt *t)
{
    int r;

    if (t->state == 3) {
        if (t->connId != 0xffffffff)
            obex_putU32(t->obex, 0xcb, t->connId);
        r = obex_srvRequest(t->obex, 1, 0, 0);
        if (r == 2)
            return;
        if (r == 11)
            obex_resetF124(t->obex);
    }
    if (oppsrv_obexDisconnect(t->link, t->obex, 0) == 2)
        return;
    t->state = 0;
    if (t->rx != 0)
        smlt_Notify(1, t, 3);
    else if (t->tx != 0)
        smlt_Notify(2, t, 3);
    else if (t->pending == 0)
        smlt_Notify(3, t, 3);
    if (t->pending != 0)
        smlt_Notify(3, t, 0);
    t->pending = 0;
}
