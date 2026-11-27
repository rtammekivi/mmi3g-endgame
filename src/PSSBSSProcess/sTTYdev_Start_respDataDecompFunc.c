/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct TTYdev_StartResp {
    char *writeCallName;
    char *readCallName;
    int handle;
    int maxRead;
    int maxWrite;
    int result;
};

int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int TTYdev_ModemResultToValue(const char *s) __asm__("FUN_0815fdec");
int sTTYdev_Start_respDataDecompFunc(void *gcf, void *data) __asm__("FUN_0815f74c");

extern const char str_result[] __asm__("s_08351470");
extern const char str_writeCallName[] __asm__("s_08351504");
extern const char str_readCallName[] __asm__("s_08351514");
extern const char str_handle[] __asm__("s_08351524");
extern const char str_maxRead[] __asm__("s_0835152c");
extern const char str_maxWrite[] __asm__("s_08351538");

int sTTYdev_Start_respDataDecompFunc(void *gcf, void *data)
{
    struct TTYdev_StartResp *resp = data;
    const char *result = 0;
    const char *writeName = 0;
    const char *readName = 0;
    int *handle = 0;
    int *maxRead = 0;
    int *maxWrite = 0;

    if (GCFStruct_GetIdentifier(gcf, str_result, &result) != 0)
        return 1;
    if (GCFStruct_GetString(gcf, str_writeCallName, &writeName) != 0)
        return 1;
    if (GCFStruct_GetString(gcf, str_readCallName, &readName) != 0)
        return 1;
    if (GCFStruct_GetInteger(gcf, str_handle, &handle) != 0)
        return 1;
    if (GCFStruct_GetInteger(gcf, str_maxRead, &maxRead) != 0)
        return 1;
    if (GCFStruct_GetInteger(gcf, str_maxWrite, &maxWrite) != 0)
        return 1;
    resp->writeCallName = internStarRec_PAL_malloc(StarRec_PAL_strlen(writeName) + 1);
    if (resp->writeCallName == 0)
        return 1;
    resp->readCallName = internStarRec_PAL_malloc(StarRec_PAL_strlen(readName) + 1);
    if (resp->readCallName == 0) {
        internStarRec_PAL_free(resp->writeCallName);
        return 1;
    }
    StarRec_PAL_strcpy(resp->writeCallName, writeName);
    StarRec_PAL_strcpy(resp->readCallName, readName);
    resp->result = TTYdev_ModemResultToValue(result);
    resp->handle = *handle;
    resp->maxRead = *maxRead;
    resp->maxRead = *maxWrite;
    return 0;
}
