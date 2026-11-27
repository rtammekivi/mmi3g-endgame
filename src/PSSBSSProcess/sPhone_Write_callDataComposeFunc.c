/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhoneWriteReq {
    int handle;
    const char *codec;
    const char *data;
};

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int sPhone_Write_callDataComposeFunc(void *gcf, void *data) __asm__("FUN_08131504");

extern const char id_handle[] __asm__("s_08318514");
extern const char id_codec[] __asm__("s_08318550");
extern const char id_data[] __asm__("s_08319654");

int sPhone_Write_callDataComposeFunc(void *gcf, void *data)
{
    struct sPhoneWriteReq *req = data;
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (req == 0)
        ret = 2;
    else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0)
        ret = 1;
    else if (GCFStruct_AppendIdentFV(gcf, id_codec, req->codec) != 0)
        ret = 1;
    else if (GCFStruct_AppendStringFV(gcf, id_data, req->data) != 0)
        ret = 1;
    return ret;
}
