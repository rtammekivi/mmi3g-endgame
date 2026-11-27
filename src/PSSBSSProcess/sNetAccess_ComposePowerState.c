/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");

extern const char str_powerState[] __asm__("s_08348a10");

int sNetAccess_ComposePowerState(void *gcf, const char *state) __asm__("FUN_08151b34");

int sNetAccess_ComposePowerState(void *gcf, const char *state)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (state == 0)
        ret = 2;
    else if (GCFStruct_AppendIdentFV(gcf, str_powerState, state) != 0)
        ret = 1;
    return ret;
}
