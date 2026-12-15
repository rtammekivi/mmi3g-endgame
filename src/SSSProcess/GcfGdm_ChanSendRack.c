/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    void *ctx;
};

int GcfGdm_GetQueue(void *ctx, void **queue) __asm__("FUN_0804e610");
unsigned int StarRec_PAL_strlen(const char *s);
void *internStarRec_PAL_malloc(unsigned int n);
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n);
int MsgQueue_SendMsg(void *queue, void *msg, int prio);

extern const char str_sendRack[] __asm__("s_0811bcdc");

int GcfGdm_ChanSendRack(struct GdmChan *c) __asm__("FUN_0804bb14");

int GcfGdm_ChanSendRack(struct GdmChan *c)
{
    int ret = 0;
    void *queue = 0;
    unsigned int n;
    char *msg;

    if (c == 0) {
        ret = 1;
    } else if (GcfGdm_GetQueue(c->ctx, &queue) != 0) {
        ret = 4;
    } else {
        n = StarRec_PAL_strlen(str_sendRack) + 1;
        msg = internStarRec_PAL_malloc(n);
        if (msg == 0 || StarRec_PAL_strncpy(msg, str_sendRack, n) == 0 || MsgQueue_SendMsg(queue, msg, 0x100) != 0)
            ret = 4;
    }
    return ret;
}
