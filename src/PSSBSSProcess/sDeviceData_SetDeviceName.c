/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad04[52 - 0x04];
    char manufacturer[0xc4 - 52];
    char model[1];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
char *StarRec_PAL_strncat(char *dst, const char *src, unsigned int n) __asm__("FUN_0804840c");

extern const char msg_badName[] __asm__("s_0828b590");
extern const char d_0828b5ce[] __asm__("d_0828b5ce");
extern const char str_unknown[] __asm__("s_0828b5d4");

int sDeviceData_SetDeviceName(struct DD *m, unsigned int len, char *name) __asm__("FUN_0807e0d0");

int sDeviceData_SetDeviceName(struct DD *m, unsigned int len0, char *name)
{
    register unsigned int len __asm__("r11") = len0;
    int ret = 1;

    if (m == 0)
        ret = 5;
    else if (name == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badName);
    } else {
        StarRec_PAL_memset(name, 0, len);
        StarRec_PAL_strncpy(name, m->manufacturer, len - 1);
        StarRec_PAL_strncat(name, d_0828b5ce + 2, len - StarRec_PAL_strlen(name) - 1);
        if (StarRec_PAL_strlen(m->model) == 0)
            StarRec_PAL_strncat(name, str_unknown, len - StarRec_PAL_strlen(name) - 1);
        else
            StarRec_PAL_strncat(name, m->model, len - StarRec_PAL_strlen(name) - 1);
    }
    return ret;
}
