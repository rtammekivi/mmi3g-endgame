/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "uar.h"

#define UAR_FILE "sss/SW/uniaudioreader/uar_local.c"

struct uarSampleBlock {
    char *data;
    unsigned short bytes;
    unsigned int samples;
    unsigned int result;
};

struct uarLocalData {
    void *decoder;
    unsigned short blockSize;
    unsigned short count;
    char **files;
};

int uarLocalGetFilenamePath(struct uar *uar, const char *file, char **filename) __asm__("FUN_080f9a2c");
int uarLocal(struct uar *uar, struct uarPlay *const play) __asm__("FUN_080f9b18");
int fileDecoderInit(void **decoder, void *params) __asm__("FUN_080fb0d8");
int fileDecoderStop(void *decoder) __asm__("FUN_080fb1a4");
int fileDecoderDeInit(void **decoder) __asm__("FUN_080fb2b0");
int fileDecoderSetFiles(void *decoder, void *files) __asm__("FUN_080fb480");
int fileDecoderReleaseSampleBlock(void *decoder) __asm__("FUN_080fbad0");
int fileDecoderGetSampleBlock(void *decoder, struct uarSampleBlock *block) __asm__("FUN_080fbc5c");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);
void *StarRec_PAL_fopen(const char *name, const char *mode);
int StarRec_PAL_fclose(void *file);
unsigned int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *d, const char *s);
char *StarRec_PAL_strcat(char *d, const char *s);

int uarLocalGetFilenamePath(struct uar *uar, const char *file, char **filename)
{
    int ret = 0;
    unsigned int size;

    if (uar == 0)
        uarError(0, 1, "uarLocalGetFilenamePath(), invalid parameter \"uar\"", UAR_FILE, 945);
    else if (file == 0)
        uarError(uar->cdispatcher, 1, "uarLocalGetFilenamePath(), invalid parameter \"file\"", UAR_FILE, 950);
    else if (filename == 0)
        uarError(uar->cdispatcher, 1, "uarLocalGetFilenamePath(), invalid parameter \"filename\"", UAR_FILE, 955);
    else {
        size = StarRec_PAL_strlen(uar->path) + StarRec_PAL_strlen(file) + 2;
        *filename = uarMalloc(uar, size);
        if (*filename == 0)
            uarError(uar->cdispatcher, 1, "uarLocalGetFilenamePath(), function call uarMalloc() failed", UAR_FILE, 971);
        else {
            **filename = 0;
            StarRec_PAL_strcpy(*filename, uar->path);
            StarRec_PAL_strcat(*filename, "\\");
            StarRec_PAL_strcat(*filename, file);
            ret = 1;
        }
    }
    return ret;
}

static inline int uarLocalExistFiles(struct uar *uar, struct uarPlay *const play)
{
    int ret;
    char *filename = 0;
    char *text;
    void *file;
    unsigned int i;

    if (uar != 0)
        ret = 0;
    else
        ret = 0;
    for (i = 0; i < play->count; i++) {
        if (uarLocalGetFilenamePath(uar, play->files[i], &filename) == 0) {
            ret = 1;
            uarError(uar->cdispatcher, 1, "uarLocalExistFiles(), function call uarLocalGetFilenamePath() failed", UAR_FILE, 842);
        } else {
            file = StarRec_PAL_fopen(filename, "rb");
            if (file != 0)
                StarRec_PAL_fclose(file);
            else {
                ret = 2;
                text = uarMalloc(uar, StarRec_PAL_strlen("uarLocalExistFiles(), file does not exist: ")
                                          + StarRec_PAL_strlen(play->files[i]) + 1);
                if (text == 0) {
                    ret = 1;
                    uarError(uar->cdispatcher, 1, "uarLocalExistFiles(), function call uarMalloc() failed", UAR_FILE, 873);
                } else {
                    StarRec_PAL_strcpy(text, "uarLocalExistFiles(), file does not exist: ");
                    StarRec_PAL_strcat(text, play->files[i]);
                    uarError(uar->cdispatcher, 0, text, UAR_FILE, 884);
                    uarFree(uar, text);
                }
            }
            uarFree(uar, filename);
            filename = 0;
        }
    }
    return ret;
}

static inline int uarLocalInit(struct uar *uar, struct uarPlay *const play, struct uarLocalData **ldHandle)
{
    int ret = 0;
    struct uarLocalData *ld;
    unsigned int i;

    if (uar == 0) {
        ret = 1;
        uarError(0, 1, "uarLocalInit(), invalid parameter \"uar\"", UAR_FILE, 240);
    } else if (play == 0) {
        ret = 1;
        uarError(uar->cdispatcher, 1, "uarLocalInit(), invalid parameter \"play\"", UAR_FILE, 246);
    } else if (*ldHandle != 0) {
        ret = 1;
        uarError(uar->cdispatcher, 1, "uarLocalInit(), invalid parameter \"*ld\"", UAR_FILE, 258);
    } else {
        ld = uarMalloc(uar, sizeof(struct uarLocalData));
        if (ld == 0) {
            ret = 1;
            uarError(uar->cdispatcher, 1, "uarLocalInit(), function call uarMalloc(1) failed ", UAR_FILE, 272);
        } else {
            ld->decoder = 0;
            ld->blockSize = uar->blockSize;
            ld->count = play->count;
            ld->files = 0;
            ld->files = uarMalloc(uar, play->count * sizeof(char *));
            if (ld->files == 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, "uarLocalInit(), function call uarMalloc(2) failed ", UAR_FILE, 298);
            } else {
                for (i = 0; i < play->count; i++)
                    ld->files[i] = 0;
                for (i = 0; i < play->count; i++) {
                    if (uarLocalGetFilenamePath(uar, play->files[i], &ld->files[i]) == 0) {
                        ret = 1;
                        uarError(uar->cdispatcher, 1, "uarLocalInit(), function call uarLocalGetFilenamePath() failed ", UAR_FILE, 324);
                    }
                }
                if (ret == 0) {
                    if (fileDecoderInit(&ld->decoder, uar->compParams->decoderParams) == 0) {
                        ret = 1;
                        uarError(uar->cdispatcher, 1, "uarLocalInit(), function call fileDecoderInit() failed", UAR_FILE, 338);
                    } else if (fileDecoderSetFiles(ld->decoder, &ld->blockSize) == 0) {
                        ret = 3;
                        uarError(uar->cdispatcher, 1, "uarLocalInit(), function call fileDecoderSetFiles() failed ", UAR_FILE, 349);
                    }
                }
            }
        }
        *ldHandle = ld;
    }
    return ret;
}

static inline int uarLocalDeInit(struct uar *uar, struct uarLocalData **ldHandle)
{
    int ret = 1;
    unsigned int i = 0;

    if (uar == 0) {
        ret = 0;
        uarError(0, 1, "uarLocalDeInit(), invalid parameter \"uar\"", UAR_FILE, 406);
    } else if (*ldHandle != 0) {
        ret = fileDecoderDeInit(&(*ldHandle)->decoder);
        if (ret == 0)
            uarError(uar->cdispatcher, 1, "uarLocalDeInit(), function call fileDecoderDeInit() failed", UAR_FILE, 422);
        for (; i < (*ldHandle)->count; i++) {
            if ((*ldHandle)->files[i] != 0) {
                uarFree(uar, (*ldHandle)->files[i]);
                (*ldHandle)->files[i] = 0;
            }
        }
        uarFree(uar, (*ldHandle)->files);
        (*ldHandle)->files = 0;
        uarFree(uar, *ldHandle);
        *ldHandle = 0;
    }
    return ret;
}

static inline int uarLocalPlay(struct uar *uar, struct uarLocalData *ld)
{
    unsigned int type = 3;
    struct uarSampleBlock block = { 0 };
    struct uarAmxMsg *msg = 0;
    int requested;
    int end = 0;
    unsigned int size = 0;
    int ret = 0;
    unsigned int blocks = 0;
    unsigned int i, ch, k;
    if (uar == 0) {
        ret = 1;
        uarError(0, 1, "uarLocalPlay(), invalid parameter \"uar\"", UAR_FILE, 501);
    } else if (ld == 0) {
        ret = 1;
        uarError(uar->cdispatcher, 1, "uarLocalPlay(), invalid parameter \"ld\"", UAR_FILE, 507);
    } else if (uar->sampleAlignment > 1) {
        ret = 1;
        uarError(uar->cdispatcher, 1, "uarLocalPlay(), invalid sample alignment", UAR_FILE, 514);
    } else {
        do {
            if (uarGetIndicator(uar, &uar->stopRequest) == 1) {
                if (fileDecoderStop(ld->decoder) == 0) {
                    ret = 1;
                    uarError(uar->cdispatcher, 1, "uarLocalPlay(), function call fileDecoderStop() failed", UAR_FILE, 530);
                }
                if (uarGetIndicator(uar, &uar->firstBlockSent) == 0) {
                    if (uarAmxStartPlaying(uar) == 0) {
                        ret = 1;
                        uarError(uar->cdispatcher, 1, "uarLocalPlay(), function call uarAmxStartPlaying() failed", UAR_FILE, 543);
                    } else if (uarAmxWaitForLastBlock(uar) == 0)
                        ret = 1;
                } else
                    ret = 0;
                end = 1;
            } else {
                if (fileDecoderGetSampleBlock(ld->decoder, &block) == 0) {
                    ret = 1;
                    end = 1;
                    uarError(uar->cdispatcher, 1, "uarLocalPlay(), function call fileDecoderGetSampleBlock() failed", UAR_FILE, 571);
                } else {
                    size = block.samples * block.bytes;
                    switch (block.result) {
                    case 0:
                        type = 4;
                        end = 1;
                        ret = 3;
                        if (blocks < uar->preBufferSize)
                            blocks = uar->preBufferSize - 1;
                        uarInfo(uar->cdispatcher, "uarLocalPlay(), receiving sample blocks aborted");
                        break;
                    case 1:
                        type = 3;
                        ret = 0;
                        break;
                    case 2:
                        type = 0;
                        ret = 0;
                        break;
                    case 3:
                        type = 5;
                        ret = 0;
                        if (blocks < uar->preBufferSize)
                            blocks = uar->preBufferSize - 1;
                        break;
                    default:
                        type = 4;
                        end = 1;
                        ret = 1;
                        if (blocks < uar->preBufferSize)
                            blocks = uar->preBufferSize - 1;
                        uarError(uar->cdispatcher, 1, "uarLocalPlay(), undefined sample block response result", UAR_FILE, 641);
                        break;
                    }
                }
                requested = uarAmxRequestMsgBuffer(uar, type, size, &msg);
                if (requested == 0) {
                    ret = 1;
                    end = 1;
                    uarError(uar->cdispatcher, 1, "uarLocalPlay(), function call uarAmxRequestMsgBuffer() failed", UAR_FILE, 657);
                } else if (size != 0) {
                    if (uar->sampleAlignment == 0) {
                        for (i = 0; i < block.samples; i++)
                            StarRec_PAL_memcpy((char *)msg->buffer + block.bytes * i, block.data + block.bytes * i, block.bytes);
                    } else if (uar->sampleAlignment == 1) {
                        for (ch = 0; ch < block.bytes; ch += 2)
                            for (i = 0; i < block.samples; i++)
                                for (k = 0; k < 2; k++)
                                    ((char *)msg->buffer)[block.samples * ch + i * 2 + k] = block.data[block.bytes * i + ch + k];
                    } else {
                        ret = 1;
                        end = 1;
                        uarError(uar->cdispatcher, 1, "uarLocalPlay(), invalid sample alignment", UAR_FILE, 699);
                    }
                }
                if (fileDecoderReleaseSampleBlock(ld->decoder) == 0) {
                    ret = 1;
                    end = 1;
                    uarError(uar->cdispatcher, 1, "uarLocalPlay(), function call fileDecoderReleaseSampleBlock() failed", UAR_FILE, 711);
                }
                if (requested == 1) {
                    if (uarAmxSendBlock(uar, msg) == 0) {
                        ret = 1;
                        end = 1;
                        uarError(uar->cdispatcher, 1, "uarLocalPlay(), function call uarAmxSendBlock() failed", UAR_FILE, 724);
                    } else {
                        blocks++;
                        if (blocks == uar->preBufferSize) {
                            if (uarAmxStartPlaying(uar) == 0) {
                                ret = 1;
                                end = 1;
                                uarError(uar->cdispatcher, 1, "uarLocalPlay(), function call uarAmxStartPlaying() failed", UAR_FILE, 743);
                            }
                        }
                        if (end == 0 && (type == 4 || type == 5)) {
                            end = 1;
                            if (uarAmxWaitForLastBlock(uar) == 0)
                                ret = 1;
                        }
                    }
                }
            }
        } while (end == 0);
    }
    return ret;
}

int uarLocal(struct uar *uar, struct uarPlay *const play)
{
    int ret = 0;
    struct uarLocalData *ld = 0;

    if (uar == 0) {
        ret = 1;
        uarError(0, 1, "uarLocal(), invalid parameter \"uar\"", UAR_FILE, 141);
    } else if (play == 0) {
        ret = 1;
        uarError(uar->cdispatcher, 1, "uarLocal(), invalid parameter \"play\"", UAR_FILE, 147);
    } else {
        ret = uarLocalExistFiles(uar, play);
        if (ret != 0)
            uarError(uar->cdispatcher, 0, "uarLocal(), function call uarLocalExistFiles() failed", UAR_FILE, 154);
        else {
            ret = uarLocalInit(uar, play, &ld);
            if (ret != 0)
                uarError(uar->cdispatcher, 1, "uarLocal(), function call uarLocalInit() failed", UAR_FILE, 163);
            else {
                ret = uarLocalPlay(uar, ld);
                if (ret != 0)
                    uarError(uar->cdispatcher, 0, "uarLocal(), function call uarLocalPlay() failed", UAR_FILE, 171);
            }
            if (uarLocalDeInit(uar, &ld) == 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, "uarLocal(), function call uarLocalDeInit() failed", UAR_FILE, 184);
            }
        }
    }
    return ret;
}
