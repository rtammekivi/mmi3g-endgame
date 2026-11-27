/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneBlob {
    int type;
    void *data;
    int len;
};

struct GPhoneSrvNumber {
    char number[24];
    int a;
    int b;
    int c;
};

struct GPhoneSrv {
    void *phone;
    char pad4[0x1bec - 0x4];
    struct GPhoneSrvNumber number;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GPhone_SendBlob(void *g, struct GPhoneBlob *b) __asm__("FUN_08158db0");

int GPhoneSrv_SetNumber(struct GPhoneSrv *d, const char *number, int a, int b, int c) __asm__("FUN_0815bb38");

int GPhoneSrv_SetNumber(struct GPhoneSrv *d, const char *number, int a, int b, int c)
{
    int ret = 0;
    struct GPhoneBlob blob;

    if (d == 0)
        return -9999;
    if (number == 0) {
        StarRec_PAL_memset(d->number.number, 0, 21);
    } else if (StarRec_PAL_strcmp(d->number.number, number) != 0) {
        StarRec_PAL_strncpy(d->number.number, number, 21);
        d->number.a = a;
        d->number.b = b;
        d->number.c = c;
        blob.type = 13;
        blob.data = &d->number;
        blob.len = sizeof(d->number);
        ret = GPhone_SendBlob(d->phone, &blob);
    }
    return ret;
}
