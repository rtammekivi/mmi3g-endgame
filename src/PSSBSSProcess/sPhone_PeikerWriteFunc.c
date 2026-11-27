/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhoneMsg {
    char *data;
    int len;
};

struct sPhone {
    void *owner;
    char pad04[0xc74 - 0x04];
    void *queue;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
int MsgQueue_SendMsg(void *queue, void *msg, int flags) __asm__("FUN_08048c94");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sPhone_PeikerWriteFunc(void *handle, const void *buf, int size) __asm__("FUN_081334e4");

extern const char msg_pwInvalid[] __asm__("s_0832a340");
extern const char msg_wrCalloc[] __asm__("s_08328254");
extern const char msg_pwMemcpy[] __asm__("s_0832a370");
extern const char msg_pwSend[] __asm__("s_0832a3a4");

int sPhone_PeikerWriteFunc(void *handle, const void *buf, int size)
{
    struct sPhone *p = 0;
    struct sPhoneMsg *m = 0;
    int ret = 0;

    if (handle == 0)
        ret = -1;
    else {
        p = handle;
        if (buf == 0) {
            CDispatcher_SendError2Router(p->owner, msg_pwInvalid);
            ret = -1;
        } else {
            m = internStarRec_PAL_calloc(1, sizeof(*m));
            if (m == 0 || (m->data = internStarRec_PAL_calloc(size, 1)) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_wrCalloc);
                ret = -1;
            } else if (StarRec_PAL_memcpy(m->data, buf, size) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_pwMemcpy);
                ret = -1;
            } else {
                ret = size;
                m->len = size;
                if (MsgQueue_SendMsg(p->queue, m, 0x100) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_pwSend);
                    ret = -1;
                }
            }
            if (ret < 0) {
                if (m != 0) {
                    if (m->data != 0) {
                        internStarRec_PAL_free(m->data);
                        m->data = 0;
                    }
                    internStarRec_PAL_free(m);
                }
            }
        }
    }
    return ret;
}
