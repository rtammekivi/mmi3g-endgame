/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    void *ctx;
};

int GcfGdm_GetParser(void *ctx, void **parser) __asm__("FUN_0804e94c");
int GcfGdm_ApplyConfig(void *ctx, void *gcf) __asm__("FUN_0804eca0");
int GcfGdm_Error(struct GdmChan *c, const char *msg) __asm__("FUN_0804e50c");
int GcfGdm_SendError(struct GdmChan *c, int src, int code, int arg) __asm__("FUN_0804e3a0");
int GCFParse_Parse(void *parser, const char *msg, void **gcf);
int GCFParse_FreeGCFStruct(void *parser, void *gcf);

extern const char msg_invalidHandle[] __asm__("s_0811bd24");
extern const char msg_parseFailed[] __asm__("s_0811bd34");

void GcfGdm_ChanConfig(struct GdmChan *c, const char *msg) __asm__("FUN_0804bcb0");

void GcfGdm_ChanConfig(struct GdmChan *c, const char *msg)
{
    void *gcf = 0;
    void *parser = 0;
    void *ctx;

    if (c == 0 || msg == 0) {
        GcfGdm_Error(c, msg_invalidHandle);
    } else {
        ctx = c->ctx;
        GcfGdm_GetParser(ctx, &parser);
        if (GCFParse_Parse(parser, msg, &gcf) != 0) {
            GcfGdm_Error(c, msg_parseFailed);
        } else {
            GcfGdm_ApplyConfig(ctx, gcf);
            if (GCFParse_FreeGCFStruct(parser, gcf) != 0)
                GcfGdm_SendError(c, 4, 20, 0);
        }
    }
}
