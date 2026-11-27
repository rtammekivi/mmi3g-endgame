/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhoneDebugEER {
    char pad00[0x14];
    int locationId;
    int reason;
    int ssRelease;
};

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int sPhone_AppendDebugEER(void *gcf, struct sPhoneDebugEER *eer) __asm__("FUN_0813c0a8");

extern const char id_locationId[] __asm__("s_08323a1c");
extern const char id_reason[] __asm__("s_08318ea0");
extern const char id_ssRelease[] __asm__("s_08323a28");

int sPhone_AppendDebugEER(void *gcf, struct sPhoneDebugEER *eer)
{
    int err = 0;

    if (gcf == 0)
        err = 2;
    else if (eer == 0)
        err = 2;
    else if (GCFStruct_AppendIntFV(gcf, id_locationId, eer->locationId) != 0
             || GCFStruct_AppendIntFV(gcf, id_reason, eer->reason) != 0
             || GCFStruct_AppendIntFV(gcf, id_ssRelease, eer->ssRelease) != 0)
        err = 1;
    return err;
}
