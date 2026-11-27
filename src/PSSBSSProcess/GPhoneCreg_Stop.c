/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCreg {
    unsigned int open : 1;
    unsigned int armed : 1;
    unsigned int done : 1;
    unsigned int : 29;
    char pad04[0x0c - 0x04];
    char job[0x2c - 0x0c];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(void *j, int result, unsigned int delay) __asm__("FUN_08167340");

int GPhoneCreg_Stop(struct GPhoneCreg *c) __asm__("FUN_081a3568");

int GPhoneCreg_Stop(struct GPhoneCreg *c)
{
    int s;

    c->done = 1;
    s = GPhoneJob_GetState(c->job);
    if (s == 1 || s == 2)
        GPhoneJob_Finish(c->job, 0, 0);
    return 0;
}
