/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad004[0x42c - 0x004];
    int pbPhone[13];
    char pad460[0x68c - 0x460];
    unsigned int maxRetries;
    unsigned int retryDelay;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int DeviceData_GetControlMode(struct DD *m) __asm__("FUN_0807ba30");
int DD_PhoneGetPhonebooks_Call(struct DD *m, void *phonebooks, int *pResult) __asm__("FUN_0808410c");
int DeviceData_FromPhoneResult(int r) __asm__("FUN_08089c34");

extern const char empty_str[] __asm__("d_08288af3+1");
extern const char msg_notOpen[] __asm__("s_08288ab0");
extern const char msg_retry[] __asm__("s_08288bf4");

int sDeviceData_PhoneGetPhonebooks(struct DD *m) __asm__("FUN_0807bcd0");

int sDeviceData_PhoneGetPhonebooks(struct DD *m)
{
    int ret = 5;
    register unsigned int state __asm__("r9") = 0;
    unsigned int retries = 0;
    int phoneResult = 5;
    unsigned int wait = 0;
    char buf[256];

    if (m != 0) {
        do {
            if (DeviceData_GetControlMode(m) != 2) {
                state = 3;
                ret = 6;
                CDispatcher_SendError2Router(m->owner, msg_notOpen);
                continue;
            }
            switch (state) {
            case 0:
                if (DD_PhoneGetPhonebooks_Call(m, m->pbPhone, &phoneResult) != 0)
                    state = 1;
                else {
                    ret = DeviceData_FromPhoneResult(phoneResult);
                    switch (ret) {
                    case 1:
                    case 2:
                    case 4:
                    case 6:
                        state = 3;
                        break;
                    case 0:
                    case 3:
                    case 5:
                        state = 1;
                        break;
                    }
                }
                break;
            case 1:
                state = 3;
                if (retries++ < m->maxRetries) {
                    buf[0] = empty_str[0];
                    memset(buf + 1, 0, sizeof(buf) - 1);
                    state = 2;
                    StarRec_PAL_sprintf(buf, msg_retry, m->retryDelay * 200);
                    wait = 0;
                    CDispatcher_SendInfo2Router(m->owner, buf);
                }
                break;
            case 2:
                if (wait++ < m->retryDelay)
                    StarRec_PAL_msleep(200);
                else
                    state = 0;
                break;
            default:
                state = 3;
                ret = 5;
                break;
            }
        } while (state != 3);
    }
    return ret;
}
