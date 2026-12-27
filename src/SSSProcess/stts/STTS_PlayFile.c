/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

#define STTS_ERROR (-9999)

extern char s_0816532c[], s_08165330[], s_08165338[], s_0816533c[], s_08165344[], s_08165348[], s_08165350[];

unsigned int StarRec_PAL_SemaTryWait(void *sema);
int StarRec_PAL_SemaWait(void *sema);
int StarRec_PAL_strcmp(const char *a, const char *b);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n);
int SVOX_GetDecoderBytes(void *engine, void *channel, void *data, int *size);
int StarRec_DecoderMgr_Prepare(void *mgr, const char *name, void *io, void *cb, void *cbData) __asm__("FUN_0809e800");
int StarRec_DecoderMgr_Decode(void *mgr, const char *name, void *io) __asm__("FUN_0809e850");
int StarRec_DecoderMgr_ReadHeader(void *mgr, const char *name) __asm__("FUN_0809e898");
int StarRec_DecoderMgr_Finish(void *mgr, const char *name) __asm__("FUN_0809e960");
void Stts_DecoderCallback(struct Stts *handle, void *io, int event) __asm__("FUN_080e175c");
int STTS_PlayFile(void *engine, void *channel, const char *file, const char *ext, struct Stts *stts)
    __asm__("FUN_080e322c");

static inline int Svox_DrainSemas(struct Svox *svox)
{
    int err = 0;
    unsigned int status = 0;

    svox->playing = svox == 0;
    if (svox->f52[1] != 0) {
        while ((status != 1) & !err) {
            status = StarRec_PAL_SemaTryWait((void *)svox->f52[1]);
            if (status > 1)
                err = 1;
        }
    }
    if (svox->f52[0] != 0) {
        while ((status != 1) & !err) {
            status = StarRec_PAL_SemaTryWait((void *)svox->f52[0]);
            if (status > 1)
                err = 1;
        }
    }
    return err;
}

static inline int Stts_GetDecoderName(const char *ext, const char **name)
{
    int ret = 0;

    if (ext == 0)
        ret = 1;
    else if (StarRec_PAL_strcmp(ext, s_08165330) == 0)
        *name = s_0816532c;
    else if (StarRec_PAL_strcmp(ext, s_0816533c) == 0)
        *name = s_08165338;
    else if (StarRec_PAL_strcmp(ext, s_08165348) == 0)
        *name = s_08165344;
    else
        ret = 2;
    return ret;
}

int STTS_PlayFile(void *engine, void *channel, const char *file, const char *ext, struct Stts *handle)
{
    struct Stts *stts = handle;
    int ret = 0;
    const char *name = 0;
    void *io = 0;
    void *outIo = 0;
    void *data = 0;
    int size = 0;
    int done = 0;
    int sent = 0;
    int opened = 0;
    void *buf = 0;
    void *outBuf = 0;
    struct Svox *svox = 0;

    if (stts == 0 || (svox = stts->svox) == 0 || stts->f1112[1] == 0) {
        ret = STTS_ERROR;
    } else {
        int err;

        err = Svox_DrainSemas(svox);
        if (err != 0 || (err = Stts_GetDecoderName(ext, &name)) != 0
            || SttsIo_Create(&buf, &io, stts->f1112[3], stts->f1112[3], 1) != 0) {
            ret = STTS_ERROR;
        } else {
            data = internStarRec_PAL_calloc(stts->f1112[3], 1);
            if (data == 0) {
                ret = -109;
                SttsIo_Free(io);
            } else if (StarRec_DecoderMgr_Prepare((void *)stts->f1112[1], name, io, Stts_DecoderCallback, stts) != 0) {
                ret = STTS_ERROR;
            } else if (StarRec_DecoderMgr_ReadHeader((void *)stts->f1112[1], name) != 0) {
                ret = STTS_ERROR;
                STTS_StartOutput(stts);
                opened = 1;
            } else {
                if (stts->svox->sendInfo == 1) {
                    struct DynString *msg = 0;

                    if (dynstring_init(&msg) == 0 && dynstring_append(msg, s_08165350, file) == 0 && stts->buffer != 0
                        && stts->bufferSize != 0)
                        ((void (*)(char *, int))stts->buffer)(msg->text, stts->bufferSize);
                    if (msg != 0)
                        dynstring_deInit(&msg);
                }
                opened = 1;
                stts->f1112[2] = (int)name;
                while (((ret == 0) & (done != 1)) && svox->playing == 0 && stts->f28 == 0) {
                    size = stts->f1112[3];
                    if (SVOX_GetDecoderBytes(svox->engine, svox->channel, data, &size) != 0) {
                        ret = STTS_ERROR;
                        STTS_StartOutput(stts);
                    } else {
                        if (size != 0 && stts->f28 == 0) {
                            if (SttsIo_Create(&outBuf, &outIo, stts->f1112[3], size, 0) != 0
                                || StarRec_PAL_memcpy(outBuf, data, size) == 0
                                || StarRec_DecoderMgr_Decode((void *)stts->f1112[1], name, outIo) != 0) {
                                ret = STTS_ERROR;
                                STTS_StartOutput(stts);
                            } else {
                                sent = 1;
                                if (StarRec_PAL_SemaWait((void *)svox->f52[1]) != 0) {
                                    ret = STTS_ERROR;
                                    STTS_StartOutput(stts);
                                }
                                if (StarRec_IoMemClose(&outIo) != 0)
                                    ret = STTS_ERROR;
                            }
                        }
                        if (stts->f1112[3] != size) {
                            done = 1;
                            if (StarRec_DecoderMgr_Finish((void *)stts->f1112[1], name) != 0) {
                                ret = STTS_ERROR;
                                STTS_StartOutput(stts);
                            }
                            if (outBuf != 0) {
                                internStarRec_PAL_free(outBuf);
                                outBuf = 0;
                            }
                        }
                    }
                }
                if (stts->f28 == 1) {
                    if (STTS_StartOutput(stts) != 0)
                        ret = STTS_ERROR;
                }
            }
        }
    }
    if (stts != 0 && svox != 0) {
        if ((done != 0 || svox->playing == 1) && (sent != 0 || opened != 0)) {
            if (StarRec_PAL_SemaWait((void *)svox->f52[0]) != 0)
                ret = STTS_ERROR;
        }
        *(const char **)&stts->f1112[2] = 0;
        svox->playing = 0;
        stts->f28 = 0;
    }
    if (outIo != 0) {
        if (StarRec_IoMemClose(&outIo) != 0)
            ret = STTS_ERROR;
    }
    if (outBuf != 0) {
        internStarRec_PAL_free(outBuf);
        outBuf = 0;
    }
    if (data != 0)
        internStarRec_PAL_free(data);
    return ret;
}
