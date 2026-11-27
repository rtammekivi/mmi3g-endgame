/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvType {
    int f0;
    unsigned int sms;
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x5fc - 0x1c];
    char smsAt[0x620 - 0x5fc];
    char **smsCmd;
};

extern char s_08355780[] __asm__("s_08355780");
extern char s_0835578c[] __asm__("s_0835578c");
extern char s_083b2bd0[] __asm__("s_083b2bd0");
extern char s_083b2be0[] __asm__("s_083b2be0");
extern char s_083b2bf4[] __asm__("s_083b2bf4");

struct GPhoneSrvType *GPhoneSrv_GetType(struct GPhoneSrv *d) __asm__("FUN_0815b37a");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct AC75 *), struct AC75 *d) __asm__("FUN_081672e4");

void AC75_SmsSetupStep(struct AC75 *d) __asm__("FUN_081687f8");

void AC75_SmsSetupStep(struct AC75 *d)
{
    char *cmd;

    if (*d->smsCmd != 0) {
        cmd = *d->smsCmd;
        if (GPhoneSrv_GetType(d->srv)->sms != 1) {
            if (StarRec_PAL_strstr(cmd, s_08355780) != 0) {
                switch (GPhoneSrv_GetType(d->srv)->sms) {
                case 0:
                    cmd = s_083b2bd0;
                    break;
                case 2:
                    cmd = s_083b2be0;
                    break;
                case 3:
                    cmd = s_083b2bf4;
                    break;
                }
            }
        } else if (StarRec_PAL_strstr(cmd, s_0835578c) != 0)
            cmd = *++d->smsCmd;
        if (FUN_081672e4(d->smsAt, cmd, 1000, 0, 3000, AC75_SmsSetupStep, d) == 0)
            d->smsCmd++;
    }
}
