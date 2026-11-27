/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SapDrv {
    int open;
    char pad4[0x30 - 4];
    int state;
    char pad34[0x3c - 0x34];
    int role;
    int connected;
};

int sSapDrv_SendDisconnect(struct SapDrv *d, int type) __asm__("FUN_081648c4");
void SapDrv_SetState(struct SapDrv *d, int state) __asm__("FUN_081642b4");

int SapDrv_Disconnect(struct SapDrv *d, int immediate) __asm__("FUN_08164e84");

int SapDrv_Disconnect(struct SapDrv *d, int immediate)
{
    int ret = 0;
    int r;
    struct SapDrv *p;

    if (d == 0)
        ret = 2;
    else if (p = d, p->open != 1)
        ret = 1;
    else {
        if (p->state != 2 && p->state != 3) {
            if (p->state != 5 && p->state != 6)
                ret = 1;
        } else {
            if (immediate == 1 && p->role == 2 && p->connected == 1)
                r = sSapDrv_SendDisconnect(p, 0);
            else
                r = sSapDrv_SendDisconnect(p, 1);
            if (r != 0)
                ret = 1;
            else
                SapDrv_SetState(p, 4);
        }
    }
    return ret;
}
