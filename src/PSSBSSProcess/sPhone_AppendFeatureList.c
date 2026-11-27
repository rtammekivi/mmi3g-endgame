/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhoneFeatures {
    char pad00[0x14];
    unsigned int mask;
};

int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int sPhone_AppendFeatureList(void *gcf, struct sPhoneFeatures *f) __asm__("FUN_0813be1c");

extern const char id_featureList[] __asm__("s_08324cfc");
extern const char feat_reject[] __asm__("s_083268a8");
extern const char feat_replace[] __asm__("s_083268c0");
extern const char feat_swap[] __asm__("s_083268d8");
extern const char feat_hangupEnh[] __asm__("s_083268ec");
extern const char feat_select[] __asm__("s_08326908");
extern const char feat_conference[] __asm__("s_08326920");
extern const char feat_callTransfer[] __asm__("s_0832693c");
extern const char feat_callStatusEnh[] __asm__("s_08326958");
extern const char feat_respAndHold[] __asm__("s_08326978");

int sPhone_AppendFeatureList(void *gcf, struct sPhoneFeatures *f)
{
    int err = 0;
    void *list = 0;
    unsigned int mask;
    unsigned int i;
    const char *s;

    if (gcf == 0)
        err = 2;
    else if (f == 0)
        err = 2;
    else {
        mask = f->mask;
        if (GCFStruct_InitListFV(&list, id_featureList) != 0 || GCFStruct_AppendFV(gcf, list) != 0)
            err = 1;
        else
            for (i = 0; i <= 8; i++) {
                s = 0;
                if (mask & (1 << i)) {
                    switch (i) {
                    case 0: s = feat_reject; break;
                    case 1: s = feat_replace; break;
                    case 2: s = feat_swap; break;
                    case 3: s = feat_hangupEnh; break;
                    case 4: s = feat_select; break;
                    case 5: s = feat_conference; break;
                    case 6: s = feat_callTransfer; break;
                    case 7: s = feat_callStatusEnh; break;
                    case 8: s = feat_respAndHold; break;
                    }
                }
                if (s != 0 && GCFStruct_AppendIdentListFV(list, s) != 0)
                    err = 1;
            }
    }
    return err;
}
