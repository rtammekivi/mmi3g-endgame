/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssHfp {
    void *owner;
};

extern const char msg_badParam[] __asm__("s_0836c77c");
extern const char s_version[] __asm__("s_0836c7ac");
extern const char s_data[] __asm__("s_0836c7b4");
extern const char msg_append[] __asm__("s_0836c7bc");
extern const char s_error[] __asm__("s_0836c7f8");
extern const char msg_send[] __asm__("s_0836c800");

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int BssHfp_SendGCFResp(struct BssHfp *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081b51b8");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

int BssHfp_SendFeaturesResp(struct BssHfp *self, void *gcf, int version, int data, const char *value) __asm__("FUN_081b523c");

int BssHfp_SendFeaturesResp(struct BssHfp *self, void *gcf, int version, int data, const char *value)
{
    int ret = 0;

    if (self == 0)
        ret = 1;
    else if (gcf == 0 || value == 0) {
        CDispatcher_SendError2Router(self->owner, msg_badParam);
        ret = 1;
    } else if (GCFStruct_AppendIntFV(gcf, s_version, version) != 0 || GCFStruct_AppendIntFV(gcf, s_data, data) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_append);
        ret = 1;
    } else if (BssHfp_SendGCFResp(self, gcf, s_error, value) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_send);
        ret = 1;
    }
    return ret;
}
