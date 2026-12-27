/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneCtrl {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int ConfigMgr_GetNumValueElems(void *cfg, const char *svc, const char *key, unsigned long *num) __asm__("FUN_080468ec");
int ConfigMgr_GetValueStringElem(void *cfg, const char *svc, const char *key, unsigned int idx, const char **val, unsigned long *len) __asm__("FUN_08048070");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int GCFStrArray_Add(void *list, const char *str) __asm__("FUN_08047c10");

extern const char s_err_cfg[] __asm__("s_08334828");
extern const char s_err_svc[] __asm__("s_08334864");
extern const char s_err_ident[] __asm__("s_083348a4");
extern const char s_err_key[] __asm__("s_083348e4");
extern const char s_err_list[] __asm__("s_08334920");
extern const char s_not_found[] __asm__("s_08334960");
extern const char s_getnum_fail[] __asm__("s_083349a0");
extern const char s_getstr_fail[] __asm__("s_083349f4");
extern const char s_too_long[] __asm__("s_08334a4c");
extern const char s_add_fail[] __asm__("s_08334aa4");

static __inline__ int sPCtrl_IsNumber(const char *p, unsigned int len)
{
    int ok = 1;
    unsigned int i = 0;

    if (p == 0)
        ok = 0;
    else if (len == 0)
        ok = 0;
    else
        while ((i < len) & (ok == 1)) {
            ok = p[i] >= '0' && p[i] <= '9';
            i++;
        }
    return ok;
}

int sPCtrl_GetInstanceNames(struct PhoneCtrl *const pPhoneCtrl,
                            void *const pConfigMgr,
                            const char *const pServiceName,
                            const char *const pInstIdentName,
                            const char *const pKeyName,
                            void *const pInstNameList) __asm__("FUN_0813f394");

int sPCtrl_GetInstanceNames(struct PhoneCtrl *const pPhoneCtrl,
                            void *const pConfigMgr,
                            const char *const pServiceName,
                            const char *const pInstIdentName,
                            const char *const pKeyName,
                            void *const pInstNameList)
{
    int ret = 0;
    const char *val = 0;
    unsigned long count = 0;
    unsigned long valLen = 0;
    unsigned int i;
    unsigned int identLen;
    char msg[128] = "";
    char name[64] = "";

    if (pPhoneCtrl == 0) {
        ret = 1;
    } else if (pConfigMgr == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pPhoneCtrl->owner, s_err_cfg);
    } else if (pServiceName == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pPhoneCtrl->owner, s_err_svc);
    } else if (pInstIdentName == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pPhoneCtrl->owner, s_err_ident);
    } else if (pKeyName == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pPhoneCtrl->owner, s_err_key);
    } else if (pInstNameList == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pPhoneCtrl->owner, s_err_list);
    } else {
        switch (ConfigMgr_GetNumValueElems(pConfigMgr, pServiceName, pKeyName, &count)) {
        case 0:
            break;
        case 9:
            StarRec_PAL_sprintf(msg, s_not_found, pServiceName, pKeyName);
            CDispatcher_SendInfo2Router(pPhoneCtrl->owner, msg);
            break;
        default:
            ret = 1;
            StarRec_PAL_sprintf(msg, s_getnum_fail, pServiceName, pKeyName);
            CDispatcher_SendInfo2Router(pPhoneCtrl->owner, msg);
        }
        if (ret == 0) {
            for (i = 0; (i < count) & (ret == 0); i++) {
                if (ConfigMgr_GetValueStringElem(pConfigMgr, pServiceName, pKeyName, i, &val, &valLen) != 0) {
                    ret = 1;
                    StarRec_PAL_sprintf(msg, s_getstr_fail, pServiceName, pKeyName);
                    CDispatcher_SendError2Router(pPhoneCtrl->owner, msg);
                } else if (valLen > 63) {
                    StarRec_PAL_sprintf(msg, s_too_long, pServiceName, pKeyName);
                    CDispatcher_SendError2Router(pPhoneCtrl->owner, msg);
                } else {
                    identLen = StarRec_PAL_strlen(pInstIdentName);
                    StarRec_PAL_memset(name, 0, sizeof(name));
                    StarRec_PAL_strncpy(name, val, valLen);
                    if (StarRec_PAL_strncmp(name, pInstIdentName, identLen) == 0
                        && sPCtrl_IsNumber(name + identLen, valLen - identLen) == 1
                        && GCFStrArray_Add(pInstNameList, name) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(pPhoneCtrl->owner, s_add_fail);
                    }
                }
            }
        }
    }
    return ret;
}
