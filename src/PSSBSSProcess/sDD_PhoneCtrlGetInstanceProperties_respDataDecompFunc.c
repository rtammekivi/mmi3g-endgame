/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
};

struct DD_instPropsResp {
    struct DD *m;
    char *address;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int PhoneCtrl_fromStr(const char *s, int *out) __asm__("FUN_0808a194");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");

extern const char msg_badGcf[] __asm__("s_08297118");
extern const char key_result[] __asm__("s_08291108");
extern const char msg_result[] __asm__("s_08297178");
extern const char msg_resultId[] __asm__("s_082971dc");
extern const char key_address[] __asm__("s_08292570");
extern const char msg_address[] __asm__("s_08297230");

int sDD_PhoneCtrlGetInstanceProperties_respDataDecompFunc(void *gcf, struct DD_instPropsResp *resp) __asm__("FUN_08088ba0");

int sDD_PhoneCtrlGetInstanceProperties_respDataDecompFunc(void *gcf, struct DD_instPropsResp *resp)
{
    int ret = 0;
    int busy;
    const char *address = 0;
    const char *ident = 0;

    asm ("" : "=r" (busy));
    if (resp == 0 || resp->m == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->m->owner, msg_badGcf);
    } else if (GCFStruct_GetIdentifier(gcf, key_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->m->owner, msg_result);
    } else if (PhoneCtrl_fromStr(ident, &resp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->m->owner, msg_resultId);
    } else if (GCFStruct_GetString(gcf, key_address, &address) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->m->owner, msg_address);
    } else {
        StarRec_PAL_strncpy(resp->address, address, 17);
        asm volatile ("" : : "r" (busy));
    }
    return ret;
}
