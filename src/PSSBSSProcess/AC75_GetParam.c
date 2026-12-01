/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneParam {
    unsigned int type;
    int val;
    int val2;
    char data[48];
};

struct AC75 {
    char pad0[0x23c];
    char pad23c[0x18];
    int f254;
    int f258;
    int f25c;
    int f260;
    int pad264;
    int f268;
    int f26c;
    char pad270[0x1b80 - 0x270];
    char name[1];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_0804927c");
void AC75_GetParam(struct AC75 *d, unsigned int type, struct GPhoneParam *p) __asm__("FUN_0816813c");

void AC75_GetParam(struct AC75 *d, unsigned int type, struct GPhoneParam *p)
{
    StarRec_PAL_memset(p, 0, 60);
    p->type = type;
    switch (type) {
    case 4:
        {
            register char *(*f)(char *, const char *) __asm__("r3") = StarRec_PAL_strcpy;
            f((char *)&p->val, d->name);
        }
        __asm__ volatile ("");
        break;
    case 16:
        p->val = d->f254;
        break;
    case 19:
        p->val = d->f25c;
        break;
    case 20:
        p->val = d->f260;
        break;
    case 22:
        p->val = d->f258;
        break;
    case 26:
        *(long long *)&p->val = *(long long *)&d->f268;
        break;
    default:
        p->type = 33;
        break;
    }
}
