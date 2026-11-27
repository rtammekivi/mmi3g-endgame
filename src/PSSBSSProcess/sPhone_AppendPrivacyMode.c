/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhonePrivacyMode {
    char pad00[0x14];
    int on;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendPrivacyMode(void *gcf, struct sPhonePrivacyMode *pm) __asm__("FUN_0813c7a8");

extern const char id_state[] __asm__("s_0831cefc");
extern const char pm_off[] __asm__("s_08332754");
extern const char pm_on[] __asm__("s_0833276c");

int sPhone_AppendPrivacyMode(void *gcf, struct sPhonePrivacyMode *pm)
{
    int err = 0;

    if (gcf == 0)
        err = 2;
    else if (pm == 0)
        err = 2;
    else if (pm->on == 0) {
        if (GCFStruct_AppendIdentFV(gcf, id_state, pm_off) != 0)
            err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_state, pm_on) != 0)
        err = 1;
    return err;
}
