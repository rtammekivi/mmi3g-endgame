/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad4[0x48 - 4];
    void *codecMgr;
    char pad4c[0x54 - 0x4c];
    int codec;
    char pad58[0xd8 - 0x58];
    int handle;
};

struct OppWrite_parser {
    int f0;
    char data[0x801];
    char coded[1];
};

struct OppWrite_req {
    struct DataAccess *da;
    void *opp;
    struct OppWrite_parser *parser;
    int more;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n) __asm__("FUN_08048c40");
int Codec_toStr(int v, const char **out) __asm__("FUN_08062670");
int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out,
                              unsigned int *outLen) __asm__("FUN_08049244");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int sDA_BssOppWrite_callDataComposeFunc(void *pCallGCFStruct, struct OppWrite_req *req) __asm__("FUN_080bbde8");

extern const char msg_badOppObject[] __asm__("s_082dc11c");
extern const char msg_badParserObject[] __asm__("s_082dc160");
extern const char msg_badGcf[] __asm__("s_082dc1a4");
extern const char str_false[] __asm__("s_082dc1ec");
extern const char str_true[] __asm__("s_082dc1f4");
extern const char id_handle[] __asm__("s_082d9f10");
extern const char msg_handleFailed[] __asm__("s_082dc1fc");
extern const char msg_codecFailed[] __asm__("s_082dc24c");
extern const char id_codec[] __asm__("s_082d9f64");
extern const char msg_codecIdentFailed[] __asm__("s_082dc2a8");
extern const char id_more[] __asm__("s_082dc2f8");
extern const char msg_moreFailed[] __asm__("s_082dc300");
extern const char msg_sizeEncodeFailed[] __asm__("s_082db140");
extern const char msg_tooLong[] __asm__("s_082dc350");
extern const char msg_encodeFailed[] __asm__("s_082dc39c");
extern const char msg_strncpyFailed[] __asm__("s_082dc3f8");
extern const char id_data[] __asm__("s_082da62c");
extern const char msg_dataFailed[] __asm__("s_082dc448");

int sDA_BssOppWrite_callDataComposeFunc(void *pCallGCFStruct, struct OppWrite_req *req)
{
    int ret = 0;
    void *opp = 0;
    struct DataAccess *da = 0;
    struct OppWrite_parser *parser = 0;
    const char *codecStr = 0;
    unsigned int len = 0;
    int handle;
    int codec;
    char *coded;
    unsigned int srcLen;
    const char *more;
    unsigned int max = 0x1001;

    if (req == 0 || req->da == 0)
        ret = 2;
    else {
        opp = req->opp;
        da = req->da;
        parser = req->parser;
    }
    if (da->owner == 0)
        ret = 2;
    else if (opp == 0) {
        ret = 2;
        CDispatcher_SendError2Router(da->owner, msg_badOppObject);
    } else if (parser == 0) {
        ret = 2;
        CDispatcher_SendError2Router(da->owner, msg_badParserObject);
    } else if (pCallGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(da->owner, msg_badGcf);
    } else {
        {
            register struct DataAccess *dr __asm__("r1") = da;

            codec = dr->codec;
        }
        handle = da->handle;
        srcLen = StarRec_PAL_strlen(parser->data);
        coded = parser->coded;
        len = 0;
        more = str_false;
        if (req->more != 0)
            more = str_true;
        if (GCFStruct_AppendIntFV(pCallGCFStruct, id_handle, handle) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_handleFailed);
        } else if (Codec_toStr(codec, &codecStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_codecFailed);
        } else if (GCFStruct_AppendIdentFV(pCallGCFStruct, id_codec, codecStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_codecIdentFailed);
        } else if (GCFStruct_AppendIdentFV(pCallGCFStruct, id_more, more) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_moreFailed);
        } else if (StarRec_StrCodecMgrEncode(da->codecMgr, codecStr, parser->data, srcLen, 0, &len) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_sizeEncodeFailed);
        } else if (max < len) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_tooLong);
        } else {
            if (codec == 0) {
                if (StarRec_StrCodecMgrEncode(da->codecMgr, codecStr, parser->data, srcLen, coded, &len) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(da->owner, msg_encodeFailed);
                }
            } else if (StarRec_PAL_strncpy(coded, parser->data, srcLen) == 0) {
                ret = 1;
                CDispatcher_SendError2Router(da->owner, msg_strncpyFailed);
            }
            if (GCFStruct_AppendStringFV(pCallGCFStruct, id_data, coded) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(da->owner, msg_dataFailed);
            }
        }
    }
    return ret;
}
