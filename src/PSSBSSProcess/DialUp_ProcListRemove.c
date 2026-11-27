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
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
int DialUp_ProcListRemove(struct DialUpProcList *l, const char *name, int *pid, int *fdIn, int *fdOut) __asm__("FUN_08161600");

int DialUp_ProcListRemove(struct DialUpProcList *l, const char *name, int *pid, int *fdIn, int *fdOut)
{
    unsigned int i;

    for (i = 0; i < l->count; i++) {
        if (StarRec_PAL_strcmp(l->proc[i].name, name) == 0) {
            *pid = l->proc[i].pid;
            *fdIn = l->proc[i].fdIn;
            *fdOut = l->proc[i].fdOut;
            internStarRec_PAL_free(l->proc[i].name);
            l->count--;
            if (i < l->count)
                StarRec_PAL_memcpy(&l->proc[i], &l->proc[l->count], sizeof(struct DialUpProc));
            return 1;
        }
    }
    return 0;
}
