/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DialUpProcList;

int DialUp_ProcListRemove(struct DialUpProcList *l, const char *name, int *pid, int *fdIn, int *fdOut) __asm__("FUN_08161600");
int DialUp_Terminate(int pid, int fdIn, int fdOut, int wait) __asm__("FUN_08161ad0");
int DialUp_Stop(const char *device, struct DialUpProcList **pl) __asm__("FUN_08161edc");

int DialUp_Stop(const char *device, struct DialUpProcList **pl)
{
    int fdOut;
    int pid;
    int fdIn;

    if (DialUp_ProcListRemove(*pl, device, &pid, &fdIn, &fdOut) == 0)
        return 3;
    return DialUp_Terminate(pid, fdIn, fdOut, 1);
}
