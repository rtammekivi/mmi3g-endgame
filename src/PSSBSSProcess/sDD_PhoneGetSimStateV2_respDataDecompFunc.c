/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_08089b8c");
int PhoneSimstate_fromStr(const char *s, int *out) __asm__("FUN_08089bfc");

extern const char key_result[] __asm__("s_08291108");
extern const char key_simState[] __asm__("s_08291e5c");

struct DD_simStateResp {
    int result;
    int state;
};

int sDD_PhoneGetSimStateV2_respDataDecompFunc(void *gcf, void *pData) __asm__("FUN_0808490c");

int sDD_PhoneGetSimStateV2_respDataDecompFunc(void *gcf, void *pData)
{
    struct DD_simStateResp *resp = pData;
    int ret = 0;
    int busy;

    asm ("" : "=r" (busy));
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
        if (({ int r_ = GCFStruct_GetIdentifier(gcf, key_simState, &state); __asm__ ("" : : "r" (resp)); r_; }) != 0)
            ret = 1;
        else if (PhoneSimstate_fromStr(state, &resp->state) != 0)
            ret = 1;
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
