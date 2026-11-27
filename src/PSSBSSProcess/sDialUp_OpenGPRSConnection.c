/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DialUp {
    void *owner;
    void *msgMgr;
    void *procList;
};

struct DialUpCallCtx {
    struct DialUp *d;
    void *resp;
    void *args;
};

struct DialUpGPRSArgs {
    char *device;
    char *apn;
    char *username;
    char *password;
};

int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
struct DialUpGPRSArgs *sDialUp_AllocGPRSArgs(int deviceLen, int apnLen, int usernameLen, int passwordLen) __asm__("FUN_08160cd4");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int sDialUp_InsertSysCall(struct DialUpCallCtx *ctx, void *req, void (*cb)(void)) __asm__("FUN_08160d90");
void sDialUp_OpenGPRSConnectionCallback(void) __asm__("FUN_08160f4c");
int sDialUp_OpenGPRSConnection(struct DialUp *d, void *req) __asm__("FUN_08160f8c");

extern const char str_device[] __asm__("s_08351b04");
extern const char str_apn[] __asm__("d_08351b29+3");
extern const char str_username[] __asm__("s_08351b14");
extern const char str_password[] __asm__("s_08351b20");

int sDialUp_OpenGPRSConnection(struct DialUp *d, void *req)
{
    const char *device = 0;
    const char *apn = 0;
    const char *username = 0;
    const char *password = 0;
    struct DialUpCallCtx *ctx;
    struct DialUpGPRSArgs *args;

    if (GCFStruct_GetString(req, str_device, &device) != 0)
        return 1;
    if (GCFStruct_GetString(req, str_apn, &apn) != 0)
        return 1;
    if (GCFStruct_GetString(req, str_username, &username) != 0)
        return 1;
    if (GCFStruct_GetString(req, str_password, &password) != 0)
        return 1;
    ctx = internStarRec_PAL_calloc(1, 12);
    if (ctx == 0)
        return 1;
    args = sDialUp_AllocGPRSArgs(StarRec_PAL_strlen(device), StarRec_PAL_strlen(apn), StarRec_PAL_strlen(username),
                                StarRec_PAL_strlen(password));
    if (args == 0) {
        internStarRec_PAL_free(ctx);
        return 1;
    }
    StarRec_PAL_strcpy(args->device, device);
    StarRec_PAL_strcpy(args->apn, apn);
    StarRec_PAL_strcpy(args->username, username);
    StarRec_PAL_strcpy(args->password, password);
    ctx->args = args;
    ctx->d = d;
    return sDialUp_InsertSysCall(ctx, req, sDialUp_OpenGPRSConnectionCallback);
}
