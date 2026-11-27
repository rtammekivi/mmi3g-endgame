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

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int DialUp_ProcListContains(struct DialUpProcList *l, const char *name) __asm__("FUN_0816169c");

int DialUp_ProcListContains(struct DialUpProcList *l, const char *name)
{
    unsigned int i;

    for (i = 0; i < l->count; i++) {
        if (StarRec_PAL_strcmp(l->proc[i].name, name) == 0)
            return 1;
    }
    return 0;
}
