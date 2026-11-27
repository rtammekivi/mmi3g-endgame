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

void *internStarRec_PAL_calloc(int n, int size) __asm__("FUN_08046d14");
int DialUp_ProcListCreate(struct DialUpProcList **pl) __asm__("FUN_08161c7c");

int DialUp_ProcListCreate(struct DialUpProcList **pl)
{
    *pl = internStarRec_PAL_calloc(1, sizeof(struct DialUpProcList));
    return *pl != 0;
}
