/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DialUpProc {
    char *name;
    int pid;
    int fdIn;
    int fdOut;
};

struct DialUpProcList {
    unsigned int count;
    struct DialUpProc proc[10];
};

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int DialUp_ProcListAdd(struct DialUpProcList *l, const char *name, int pid, int fdIn, int fdOut) __asm__("FUN_08161580");

int DialUp_ProcListAdd(struct DialUpProcList *l, const char *name, int pid, int fdIn, int fdOut)
{
    int ret = 0;
    struct DialUpProc *p;

    if (l->count != 10) {
        p = &l->proc[l->count];
        p->name = internStarRec_PAL_malloc(StarRec_PAL_strlen(name) + 1);
        if (p->name == 0)
            ret = 1;
        else {
            StarRec_PAL_strcpy(p->name, name);
            p->pid = pid;
            p->fdIn = fdIn;
            p->fdOut = fdOut;
            l->count++;
            ret = 1;
        }
    }
    return ret;
}
