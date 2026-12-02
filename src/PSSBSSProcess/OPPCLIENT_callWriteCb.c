/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppclient.h"

extern struct oppclient_codec oppclient_codecs[] __asm__("d_083b60bc");
extern const char key_codec[] __asm__("s_0837a494");
extern const char key_data[] __asm__("s_0837a49c");
extern const char key_more[] __asm__("s_0837a4a4");
extern const char str_TRUE[] __asm__("s_0837a4ac");
extern const char str_FALSE[] __asm__("s_0837a4b4");
extern const char key_error[] __asm__("s_0837a428");
extern const char WRITE_ERROR_DEFAULT[] __asm__("s_0837a444");

struct oppclient_wmsg {
    int type;
    char *data;
    int len;
    int more;
    int pad[5];
};

int OPPCLIENT_callWriteCb(void *mv, struct gcf_header *req) __asm__("FUN_081c6d80");

static inline int oppclient_codecIndex(const char *codec)
{
    int idx = -1;
    int i;
    const char *name;

    for (i = 0; codec != 0; i++) {
        name = oppclient_codecs[i].codec;
        if (name == 0)
            break;
        if (StarRec_PAL_strncmp(codec, name, StarRec_PAL_strlen(name)) == 0) {
            idx = i;
            break;
        }
    }
    return idx;
}

static inline const char *oppclient_codecName(const char *codec)
{
    const char *ret = 0;
    int i;
    const char *name;

    for (i = 0; codec != 0; i++) {
        name = oppclient_codecs[i].codec;
        if (name == 0)
            break;
        if (StarRec_PAL_strncmp(codec, name, StarRec_PAL_strlen(name)) == 0) {
            ret = name;
            break;
        }
    }
    return ret;
}

static inline int oppclient_getGcfParamCodec(struct gcf_header *req, const char **out)
{
    const char *codec = 0;

    if (GCFStruct_GetIdentifier(req, key_codec, (void **)&codec) != 0)
        return 1;
    if (oppclient_codecIndex(codec) < 0)
        return 1;
    *out = oppclient_codecName(codec);
    return 0;
}

static inline int oppclient_getGcfParamMore(struct gcf_header *req, int *more)
{
    int ret = 0;
    const char *value = 0;

    if (GCFStruct_GetIdentifier(req, key_more, (void **)&value) != 0)
        ret = 1;
    else if (StarRec_PAL_strncmp(str_TRUE, value, StarRec_PAL_strlen(str_TRUE)) == 0)
        *more = 1;
    else if (StarRec_PAL_strncmp(str_FALSE, value, StarRec_PAL_strlen(str_FALSE)) == 0)
        *more = 0;
    else
        ret = 1;
    return ret;
}

int OPPCLIENT_callWriteCb(void *mv, struct gcf_header *req)
{
    int ret = 0;
    struct oppclient_module *m = mv;
    void *resp = 0;
    int handle = 0;
    const char *codec = 0;
    const char *data = 0;
    int more = 0;
    int sent = 0;
    int len;
    char *buf;
    struct oppclient *inst;
    union {
        struct oppclient_wmsg w;
    } msg;

    bss_lock();
    if (oppclient_CheckInstance(m, req) != 0) {
        ret = 1;
    } else if (oppclient_checkGcfHeaderContent(m, req, 1) != 0) {
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        ret = 1;
    } else if (oppclient_getGcfParamHandle(m, (int *)req, &handle) != 0) {
    } else if (oppclient_getGcfParamCodec(req, &codec) != 0) {
    } else if (GCFStruct_GetString(req, key_data, &data) != 0) {
    } else if (oppclient_getGcfParamMore(req, &more) != 0) {
    } else {
        inst = &m->instances[handle - 1];
        if (inst->state != 0 && inst->io != 0 && inst->f12 != 0 && inst->data == 0 && inst->pending[3] == 0
            && inst->pending[2] != 0 && inst->pending[1] == 0) {
            len = 0;
            buf = 0;
            inst->wcodec = codec;
            if (StarRec_StrCodecMgrDecode(m->codec, codec, data, StarRec_PAL_strlen(data), buf, &len) != 0) {
            } else if ((buf = internStarRec_PAL_calloc(len, 1)) == 0) {
            } else if (StarRec_StrCodecMgrDecode(m->codec, codec, data, StarRec_PAL_strlen(data), buf, &len) != 0) {
                internStarRec_PAL_free(buf);
            } else {
                inst->pending[3] = resp;
                msg.w.type = 2;
                msg.w.data = buf;
                msg.w.len = len;
                msg.w.more = more;
                if (_io_write(inst->io, &msg, 0) < 0) {
                    internStarRec_PAL_free(buf);
                    buf = 0;
                    inst->pending[3] = 0;
                } else {
                    inst->data = buf;
                    sent = 1;
                }
            }
        }
    }
    if (resp != 0 && !sent) {
        ret = oppclient_sendGCFResp(m, resp, key_error, WRITE_ERROR_DEFAULT);
        resp = 0;
    }
    bss_unlock();
    return ret;
}
