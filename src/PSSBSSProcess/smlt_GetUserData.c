/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt {
    char pad[0x90];
    void *user;
};

void *smlt_GetUserData(struct smlt *t) __asm__("FUN_080b39ec");

void *smlt_GetUserData(struct smlt *t)
{
    if (t == 0)
        return 0;
    return t->user;
}
