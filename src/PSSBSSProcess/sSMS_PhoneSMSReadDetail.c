/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad004[0x164 - 0x004];
    unsigned int retries;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int SMS_GetControlMode(struct SMS *m) __asm__("FUN_080918e8");
int sSMS_StorageFromPhone(unsigned int storage) __asm__("FUN_08090f46");
int SMS_FromPhoneResult(int r) __asm__("FUN_08097b60");
int SMS_PhoneSMSPeekDetail_Call(struct SMS *m, int index, int storage, char *buf, int *result)
    __asm__("FUN_080956cc");
int SMS_PhoneSMSReadDetail_Call(struct SMS *m, int index, int storage, char *buf, int *result)
    __asm__("FUN_08095990");

extern const char empty_str[] __asm__("d_082a6560");
extern const char msg_notOpened[] __asm__("s_082a7594");
extern const char fmt_retry[] __asm__("s_082a75c4");

int sSMS_PhoneSMSReadDetail(struct SMS *m, unsigned int storage, const int index, char *buf, const unsigned int tries,
                            int mark, int *status) __asm__("FUN_08091d68");

int sSMS_PhoneSMSReadDetail(struct SMS *m, unsigned int storage, const int index, char *buf, const unsigned int tries,
                            int mark, int *status)
{
    int ret = 1;
    int result = 5;
    unsigned int n = 0;
    unsigned int k = 0;
    int state = 0;
    char msg[256];

    if (m == 0) {
        ret = 5;
        goto out;
    }
    if (buf == 0) {
        ret = 5;
        goto out;
    }
    if (status == 0) {
        ret = 5;
        goto out;
    }
    *status = mark;
    if (mark == 1)
        state = 1;
    while (state != 4) {
        if (SMS_GetControlMode(m) != 2) {
            state = 4;
            ret = 6;
            CDispatcher_SendError2Router(m->owner, msg_notOpened);
        } else
            switch (state) {
            case 0:
                state = 2;
                if (SMS_PhoneSMSPeekDetail_Call(m, index, sSMS_StorageFromPhone(storage), buf, &result) == 0) {
                    ret = SMS_FromPhoneResult(result);
                    switch (ret) {
                    case 0:
                    case 3:
                    case 5:
                        state = 2;
                        break;
                    case 2:
                        state = 1;
                        *status = state;
                        break;
                    default:
                        state = 4;
                        break;
                    }
                }
                break;
            case 1:
                state = 2;
                if (SMS_PhoneSMSReadDetail_Call(m, index, sSMS_StorageFromPhone(storage), buf, &result) == 0) {
                    ret = SMS_FromPhoneResult(result);
                    switch (ret) {
                    case 0:
                    case 3:
                    case 5:
                        break;
                    default:
                        state = 4;
                        break;
                    }
                }
                break;
            case 2:
                state = 4;
                if (n++ < tries) {
                    msg[0] = empty_str[0];
                    memset(msg + 1, 0, 255);
                    state = 3;
                    StarRec_PAL_sprintf(msg, fmt_retry, m->retries * 200);
                    k = 0;
                    CDispatcher_SendInfo2Router(m->owner, msg);
                }
                break;
            case 3:
                if (k++ < m->retries) {
                    StarRec_PAL_msleep(200);
                    state = 3;
                } else
                    state = *status == 1;
                break;
            default:
                state = 4;
                ret = 5;
                break;
            }
    }
out:
    return ret;
}
