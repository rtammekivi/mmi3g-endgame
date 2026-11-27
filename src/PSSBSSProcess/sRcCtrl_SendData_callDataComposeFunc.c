/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SendData_req {
    int pad[2];
    void *featureValue;
};

int GCFStruct_AppendFV(void *gcf, void *fv) __asm__("FUN_080471ac");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int sRcCtrl_SendData_callDataComposeFunc(void *gcf, struct SendData_req *req) __asm__("FUN_0811d7c4");
int sRcCtrl_SendData_respDataDecompFunc(void *gcf, char **result) __asm__("FUN_0811d7f8");

extern const char id_error[] __asm__("s_0830a86c");

int sRcCtrl_SendData_callDataComposeFunc(void *gcf, struct SendData_req *req)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (req == 0)
        ret = 2;
    else if (GCFStruct_AppendFV(gcf, req->featureValue) != 0)
        ret = 1;
    return ret;
}

int sRcCtrl_SendData_respDataDecompFunc(void *gcf, char **result)
{
    int ret = 0;
    const char *error = 0;
    char *p;

    if (gcf == 0)
        ret = 2;
    else if (result == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_error, &error) != 0)
        ret = 1;
    else {
        p = internStarRec_PAL_malloc(StarRec_PAL_strlen(error) + 1);
        *result = p;
        if (p == 0)
            ret = 1;
        else
            StarRec_PAL_strcpy(p, error);
    }
    return ret;
}
