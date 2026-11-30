/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_0805c538");
int PB_PhoneSimStateID(const char *ident, int *state) __asm__("FUN_0805c5a8");

extern const char key_result[] __asm__("s_082526d4");
extern const char key_simState[] __asm__("s_082532c8");

struct PB_simStateResp {
    int result;
    int state;
};

int sPB_PhoneGetSimStateV2_respDataDecompFunc(void *gcf, void *pData) __asm__("FUN_08059458");

int sPB_PhoneGetSimStateV2_respDataDecompFunc(void *gcf, void *pData)
{
    struct PB_simStateResp *resp = pData;
    int ret = 0;
    const char *result = 0;
    const char *state = 0;

    if (gcf == 0)
        ret = 2;
    else if (pData == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, key_result, &result) != 0)
        ret = 1;
    else if (PhoneResult_fromStr(result, &resp->result) != 0)
        ret = 1;
    else if (resp->result == 1) {
        if (GCFStruct_GetIdentifier(gcf, key_simState, &state) != 0)
            ret = 1;
        else if (PB_PhoneSimStateID(state, &resp->state) != 0)
            ret = 1;
    }
    return ret;
}
