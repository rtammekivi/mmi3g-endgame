/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct GPhoneJob {
    void *a;
    void *b;
    void *cb;
};

int GPhoneJob_GetCb(struct GPhoneJob *job, void **cb) __asm__("FUN_081a19a8");
int GPhoneVal_Get(void **p, void **out) __asm__("FUN_081a19c2");
int GPhoneVal_Set(void **p, void *v) __asm__("FUN_081a19dc");
char *GPhoneIndTab_ToLower(char *s) __asm__("FUN_081a19f4");

int GPhoneJob_GetCb(struct GPhoneJob *job, void **cb)
{
    if (job == 0)
        return 0;
    *cb = job->cb;
    return 1;
}

int GPhoneVal_Get(void **p, void **out)
{
    if (p == 0)
        return 0;
    *out = *p;
    return 1;
}

int GPhoneVal_Set(void **p, void *v)
{
    if (p == 0)
        return 0;
    *p = v;
    return 1;
}

char *GPhoneIndTab_ToLower(char *s)
{
    char *p = s;

    if (s != 0) {
        while (*p != 0) {
            if ((unsigned char)(*p - 'A') < 26)
                *p = *p + 32;
            p++;
        }
    }
    return p;
}
