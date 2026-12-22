/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "filedecoder.h"

#define FD_FILE "sss/SW/uniaudioreader/filedecoder/filedecoder.c"

int fileDecoderInit(struct fileDecoder **handle, const struct fdDecoder *decoderList)
{
    struct fileDecoder *fd;
    int ret = 1;

    if (handle == 0) {
        ret = 0;
        uarError(0, 1, "fileDecoderInit(), invalid parameter \"handle\"", FD_FILE, 185);
    } else if (*handle != 0) {
        ret = 0;
        uarError(0, 1, "fileDecoderInit(), invalid parameter \"*handle\"", FD_FILE, 191);
    } else if (decoderList == 0) {
        ret = 0;
        uarError(0, 1, "fileDecoderInit(), invalid parameter \"decoderList\"", FD_FILE, 197);
    } else {
        fd = internStarRec_PAL_malloc(sizeof(*fd));
        if (fd == 0) {
            ret = 0;
            uarError(0, 1, "fileDecoderInit(), function call StarRec_PAL_malloc() failed", FD_FILE, 210);
        } else {
            fd->decoderList = decoderList;
            fd->files = 0;
            fd->sampleBuffer = 0;
            fd->decoderDataAry = 0;
            fd->start = 1;
            fd->status = FD_ERROR;
            fd->channels = 0;
        }
        *handle = fd;
    }
    return ret;
}

int fileDecoderStop(void *handle)
{
    struct fileDecoder *fd = 0;
    unsigned int i = 0;
    int ret = 1;

    fd = handle;
    if (fd == 0) {
        ret = 0;
        uarError(0, 1, "fileDecoderStop(), invalid parameter \"handle\"", FD_FILE, 842);
    } else if (fd->start != 1) {
        for (i = 0; i < fd->files->numOfFiles; i++) {
            if (fd->decoderDataAry[i].finished == 0) {
                if (StarRec_PAL_SemaWait(fd->decoderDataAry[i].sema) != 0) {
                    ret = 0;
                    fd->status = FD_ERROR;
                    uarError(0, 1, "fileDecoderStop(), function cal StarRec_PAL_SemaWait() failed", FD_FILE, 865);
                }
            }
        }
        for (i = 0; i < fd->files->numOfFiles; i++) {
            if (fd->decoderDataAry[i].finished == 0) {
                if (StarRec_DecoderMgr_Abort(fd->decoderDataAry[i].mgr, fd->decoderDataAry[i].decoder) != 0) {
                    ret = 0;
                    fd->status = FD_ERROR;
                    uarError(0, 1, "fileDecoderStop(), function cal StarRec_DecoderMgr_Abort() failed", FD_FILE, 888);
                }
                fd->decoderDataAry[i].finished = 1;
            }
        }
    }
    return ret;
}

static inline int fdSingleDecoderDeInit(struct fdDecoderData *dd)
{
    int ret = 1;

    if (dd == 0) {
        ret = 0;
        uarError(0, 1, "fdSingleDecoderDeInit(), invalid parameter \"dd\"", FD_FILE, 1171);
    } else {
        if (dd->finished == 0) {
            if (StarRec_DecoderMgr_Abort(dd->mgr, dd->decoder) != 0) {
                ret = 0;
                uarError(0, 1, "fdSingleDecoderDeInit(), function call StarRec_DecoderMgr_Abort() failed", FD_FILE,
                         1186);
            }
        }
        if (dd->srcIOHandle != 0) {
            if (StarRec_IoFileClose(&dd->srcIOHandle) != 0) {
                ret = 0;
                uarError(0, 1, "fdSingleDecoderDeInit(), function call StarRec_IoFileClose() failed", FD_FILE, 1200);
            }
        }
        if (dd->destIOHandle != 0) {
            if (StarRec_IoMemClose(&dd->destIOHandle) != 0) {
                ret = 0;
                uarError(0, 1, "fdSingleDecoderDeInit(), function call StarRec_IoMemClose() failed", FD_FILE, 1214);
            }
        }
        if (dd->sema != 0) {
            if (StarRec_PAL_SemaDeInit(&dd->sema) != 0) {
                ret = 0;
                uarError(0, 1, "fdSingleDecoderDeInit(), function call StarRec_PAL_SemaDeInit() failed", FD_FILE,
                         1228);
            }
        }
        if (dd->mgr != 0) {
            if (StarRec_DecoderMgr_DeInit(&dd->mgr) != 0) {
                ret = 0;
                uarError(0, 1, "fdSingleDecoderDeInit(), function call StarRec_DecoderMgr_DeInit() failed", FD_FILE,
                         1242);
            }
        }
    }
    return ret;
}

int fileDecoderDeInit(struct fileDecoder **handle)
{
    struct fileDecoder *fd;
    unsigned int i = 0;
    int ret = 1;

    if (handle == 0) {
        ret = 0;
        uarError(0, 1, "fileDecoderDeInit(), invalid parameter \"handle\"", FD_FILE, 270);
    } else if ((fd = *handle) == 0) {
        ret = 0;
        uarError(0, 1, "fileDecoderDeInit(), invalid parameter \"*handle\"", FD_FILE, 276);
    } else {
        if (fd->files != 0) {
            for (i = 0; i < fd->files->numOfFiles; i++)
                fdSingleDecoderDeInit(&fd->decoderDataAry[i]);
            internStarRec_PAL_free(fd->decoderDataAry);
            fd->decoderDataAry = 0;
        }
        if (fd->sampleBuffer != 0) {
            internStarRec_PAL_free(fd->sampleBuffer);
            fd->sampleBuffer = 0;
        }
        internStarRec_PAL_free(fd);
        fd = 0;
        *handle = fd;
    }
    return ret;
}

static inline int fdSetDecoderName(struct fileDecoder *const fd, struct fdDecoderData *const dd)
{
    int ret = 0;
    int n;
    int run = 1;
    int len;
    int i = 0;

    if (fd == 0)
        uarError(0, 1, "fdSetDecoderName(), invalid parameter \"fd\"", FD_FILE, 1290);
    else {
        len = StarRec_PAL_strlen(dd->file);
        while (run == 1 && fd->decoderList[i].name != 0) {
            n = StarRec_PAL_strlen(fd->decoderList[i].name);
            if (StarRec_PAL_strncmp(dd->file + (len - n), fd->decoderList[i].name, n) == 0) {
                dd->decoder = fd->decoderList[i].name;
                ret = 1;
                run = 0;
            } else {
                i++;
            }
        }
    }
    return ret;
}

static inline int fdSingleDecoderInit(struct fileDecoder *const fd, struct fdDecoderData *const dd, const char *file)
{
    int ret = 1;

    if (dd == 0) {
        ret = 0;
        uarError(0, 1, "fdSingleDecoderInit(), invalid parameter \"dd\"", FD_FILE, 1081);
    } else {
        dd->bufferSize = 0;
        dd->decoder = 0;
        dd->srcIOHandle = 0;
        dd->destIOHandle = 0;
        dd->sema = 0;
        dd->f36 = 0;
        dd->finished = 0;
        dd->file = file;
        dd->channels = 1;
        if (fdSetDecoderName(fd, dd) == 0) {
            ret = 0;
            uarError(0, 1, "fdSingleDecoderInit(), invalid audio data type", FD_FILE, 1103);
        } else if (StarRec_IoFileCRCInit(&dd->srcIOHandle, dd->file, 0, 2) != 0) {
            ret = 0;
            uarError(0, 1, "fdSingleDecoderInit(), function call StarRec_IoFileCRCInit() failed", FD_FILE, 1116);
        } else if (StarRec_PAL_SemaInit(&dd->sema, 0) != 0) {
            ret = 0;
            uarError(0, 1, "fdSingleDecoderInit(), function call StarRec_PAL_SemaInit() failed", FD_FILE, 1125);
        }
    }
    return ret;
}

static inline int fdMgrInitalize(struct fileDecoder *const fd, struct fdDecoderData *const dd)
{
    int ret = 1;
    int i = 0;
    int run = 1;

    if (fd == 0) {
        ret = 0;
        uarError(0, 1, "fdMgrInitalize(), invalid parameter \"fd\"", FD_FILE, 940);
    } else if (dd == 0) {
        ret = 0;
        uarError(0, 1, "fdMgrInitalize(), invalid parameter \"dd\"", FD_FILE, 946);
    } else if (StarRec_DecoderMgr_Init(&dd->mgr) != 0) {
        ret = 0;
        uarError(0, 1, "fdMgrInitalize(), function call StarRec_DecoderMgr_Init() failed", FD_FILE, 954);
    } else {
        while (run == 1 && fd->decoderList[i].name != 0) {
            if (dd->decoder == fd->decoderList[i].name) {
                switch (StarRec_DecoderMgr_Register(dd->mgr, dd->decoder, fd->decoderList[i].ops,
                                                    fd->decoderList[i].param)) {
                case 0:
 break;
 case 3: ret = 0; break;
 case 4: ret = 0; break;
 default: ret = 0; break;
 }
 run = 0;
            }
            i++;
        }
    }
    return ret;
}

static inline int fdSampleBufferInit(struct fileDecoder *const fd)
{
    int ret = 1;
    int size;
    unsigned int i = 0;
    char *buffer;

    if (fd == 0) {
        ret = 0;
        uarError(0, 1, "fdSampleBufferInit(), invalid paramter \"fd\"", FD_FILE, 1515);
    } else {
        fd->channels = 0;
        for (i = 0; i < fd->files->numOfFiles; i++)
            fd->channels += fd->decoderDataAry[i].channels;
        if (fd->channels == 0) {
            ret = 0;
            uarError(0, 1, "fdSampleBufferInit(), invalid channel count", FD_FILE, 1532);
        } else {
            size = fd->files->blockSize / (fd->channels * sizeof(short)) * sizeof(short);
            if (size == 0) {
                ret = 0;
                uarError(0, 1, "fdSampleBufferInit(), invalid blocksize per channel", FD_FILE, 1548);
            } else {
                fd->sampleBuffer = internStarRec_PAL_calloc(size * fd->channels, 1);
                if (fd->sampleBuffer == 0) {
                    ret = 0;
                    uarError(0, 1, "fdSampleBufferInit(), function StarRec_PAL_calloc() failed", FD_FILE, 1569);
                } else {
                    buffer = fd->sampleBuffer;
                    for (i = 0; i < fd->files->numOfFiles; i++) {
                        fd->decoderDataAry[i].buffer = buffer;
                        fd->decoderDataAry[i].bufferSize = size * fd->decoderDataAry[i].channels;
                        buffer += fd->decoderDataAry[i].bufferSize;
                    }
                }
            }
        }
    }
    return ret;
}

int fileDecoderSetFiles(void *handle, struct fdFiles *filesInitData)
{
    struct fileDecoder *fd = 0;
    unsigned int i = 0;
    int ret = 1;

    fd = handle;
    if (fd == 0) {
        ret = 0;
        uarError(0, 1, "fileDecoderSetFiles(), invalid parameter \"handle\"", FD_FILE, 350);
    } else if (filesInitData == 0) {
        ret = 0;
        uarError(0, 1, "fileDecoderSetFiles(), invalid parameter \"filesInitData\"", FD_FILE, 356);
    } else if (filesInitData->fileList == 0) {
        ret = 0;
        uarError(0, 1, "fileDecoderSetFiles(), invalid parameter \"filesInitData->fileList\"", FD_FILE, 362);
    } else if (filesInitData->numOfFiles == 0) {
        ret = 0;
        uarError(0, 1, "fileDecoderSetFiles(), invalid parameter \"filesInitData->numOfFiles\"", FD_FILE, 368);
    } else if (filesInitData->blockSize == 0) {
        ret = 0;
        uarError(0, 1, "fileDecoderSetFiles(), invalid parameter \"filesInitData->blockSize\"", FD_FILE, 374);
    } else if (fd->decoderDataAry != 0) {
        ret = 0;
        uarError(0, 1, "fileDecoderSetFiles(), invalid parameter \"fd->decoderDataAry\"", FD_FILE, 384);
    } else {
        fd->files = filesInitData;
        fd->decoderDataAry = internStarRec_PAL_calloc(filesInitData->numOfFiles, sizeof(*fd->decoderDataAry));
        if (fd->decoderDataAry == 0) {
            ret = 0;
            uarError(0, 1, "fileDecoderSetFiles(), function call StarRec_PAL_calloc() failed", FD_FILE, 400);
        } else {
            for (i = 0; i < fd->files->numOfFiles; i++) {
                fd->decoderDataAry[i].mgr = 0;
                fd->decoderDataAry[i].decoder = 0;
                fd->decoderDataAry[i].bufferSize = 0;
                fd->decoderDataAry[i].srcIOHandle = 0;
                fd->decoderDataAry[i].destIOHandle = 0;
                fd->decoderDataAry[i].file = 0;
                fd->decoderDataAry[i].buffer = 0;
                fd->decoderDataAry[i].channels = 0;
                fd->decoderDataAry[i].sema = 0;
                fd->decoderDataAry[i].f36 = 0;
                fd->decoderDataAry[i].finished = 0;
                fd->decoderDataAry[i].error = 0;
            }
            for (i = 0; i < fd->files->numOfFiles; i++) {
                if (fdSingleDecoderInit(fd, &fd->decoderDataAry[i], fd->files->fileList[i]) == 0) {
                    ret = 0;
                    i = fd->files->numOfFiles;
                    uarError(0, 1, "fileDecoderSetFiles(), function call fdSingleDecoderInit() failed", FD_FILE, 438);
                } else if (fdMgrInitalize(fd, &fd->decoderDataAry[i]) == 0) {
                    ret = 0;
                    i = fd->files->numOfFiles;
                    uarError(0, 1, "fileDecoderSetFiles(), function call fdMgrInitalize() failed", FD_FILE, 451);
                }
            }
        }
    }
    if (ret == 1)
        ret = fdSampleBufferInit(fd);
    return ret;
}

void fdGetCtrlMsgCallback(void *pUdCtrlCb, void *iOHandle, unsigned int msg)
{
    struct fdDecoderData *dd;

    if (pUdCtrlCb == 0)
        uarError(0, 1, "fdGetCtrlMsgCallback(), invalid parameter \"pUdCtrlCb\"", FD_FILE, 1632);
    else {
        dd = pUdCtrlCb;
        switch (msg) {
        case 0:
            break;
        case 1:
            if (iOHandle == 0) {
                dd->error = 1;
                uarError(0, 1, "fdGetCtrlMsgCallback(), invalid parameter \"iOHandle\"", FD_FILE, 1674);
            }
            if (StarRec_PAL_SemaSignal(dd->sema) != 0)
                uarError(0, 1, "fdGetCtrlMsgCallback(), function call StarRec_PAL_SemaSignal() failed", FD_FILE, 1680);
            break;
        case 2:
            dd->finished = 1;
            if (iOHandle == 0) {
                dd->error = 1;
                uarError(0, 1, "fdGetCtrlMsgCallback(), invalid parameter \"iOHandle\"", FD_FILE, 1699);
            }
            if (StarRec_PAL_SemaSignal(dd->sema) != 0)
                uarError(0, 1, "fdGetCtrlMsgCallback(), StarRec_PAL_SemaSignal() failed", FD_FILE, 1705);
            break;
        case 3:
            break;
        case 4:
            break;
        case 5:
            dd->error = 1;
            if (StarRec_PAL_SemaSignal(dd->sema) != 0)
                uarError(0, 1, "fdGetCtrlMsgCallback(), StarRec_PAL_SemaSignal() failed\n", FD_FILE, 1735);
            break;
        default:
            dd->error = 1;
            if (StarRec_PAL_SemaSignal(dd->sema) != 0)
                uarError(0, 1, "fdGetCtrlMsgCallback(), StarRec_PAL_SemaSignal() failed\n", FD_FILE, 1753);
            uarError(0, 1, "fdGetCtrlMsgCallback(), invalid decoder control message.\n", FD_FILE, 1761);
            break;
        }
    }
}

int fdMemBufferInit(struct fdDecoderData *dd)
{
    int ret = 0;

    if (dd == 0)
        uarError(0, 1, "fdMemBufferInit(), invalid parameter \"dd\"", FD_FILE, 1804);
    else if (StarRec_IoMemInit(&dd->destIOHandle, dd->buffer, dd->bufferSize, 0, 3, 2) != 0)
        uarError(0, 1, "fdMemBufferInit(), function call StarRec_IoMemInit() failed", FD_FILE, 1815);
    else
        ret = 1;
    return ret;
}

static inline int fdMemBufferClose(struct fdDecoderData *dd)
{
    int ret = 0;

    if (dd == 0)
        uarError(0, 1, "fdMemBufferClose(), invalid parameter \"dd\"", FD_FILE, 1858);
    else if (dd->destIOHandle == 0)
        uarError(0, 1, "fdMemBufferClose(), invalid parameter \"dd->destIOHandle\"", FD_FILE, 1863);
    else if (StarRec_IoMemClose(&dd->destIOHandle) != 0)
        uarError(0, 1, "fdMemBufferClose(), function call StarRec_IoMemClose() failed", FD_FILE, 1868);
    else
        ret = 1;
    return ret;
}

int fileDecoderReleaseSampleBlock(struct fileDecoder *fd)
{
    int ret = 1;
    unsigned int i = 0;

    if (fd == 0) {
        ret = 0;
        uarError(0, 1, "fileDecoderReleaseSampleBlock(), invalid parameter \"handle\"", FD_FILE, 732);
    } else {
        for (i = 0; i < fd->files->numOfFiles; i++) {
            ret = fdMemBufferClose(&fd->decoderDataAry[i]);
            if (ret == 1) {
                if (fd->status == FD_LAST_BLOCK || fd->status == FD_ERROR) {
                    if (fd->decoderDataAry[i].finished == 0) {
                        if (StarRec_DecoderMgr_Abort(fd->decoderDataAry[i].mgr, fd->decoderDataAry[i].decoder) != 0) {
                            ret = 0;
                            i = fd->files->numOfFiles;
                            uarError(0, 1,
                                     "fileDecoderReleaseSampleBlock(), function call StarRec_DecoderMgr_Abort() failed",
                                     FD_FILE, 765);
                        }
                        fd->decoderDataAry[i].finished = 1;
                    }
                } else {
                    ret = fdMemBufferInit(&fd->decoderDataAry[i]);
                    if (ret == 1) {
                        if (StarRec_DecoderMgr_SetDest(fd->decoderDataAry[i].mgr, fd->decoderDataAry[i].decoder,
                                                       fd->decoderDataAry[i].destIOHandle) != 0) {
                            ret = 0;
                            i = fd->files->numOfFiles;
                            uarError(0, 1,
                                     "fileDecoderReleaseSampleBlock(), function call StarRec_DecoderMgr_SetDest() failed",
                                     FD_FILE, 793);
                        }
                    }
                }
            }
        }
    }
    return ret;
}

static inline int fdStartDecode(struct fdDecoderData *dd)
{
    int ret = 1;

    if (dd == 0) {
        ret = 0;
        uarError(0, 1, "fdStartDecode(), invalid parameter \"dd\"", FD_FILE, 1371);
    } else {
        ret = fdMemBufferInit(dd);
        if (ret == 1) {
            if (StarRec_DecoderMgr_Prepare(dd->mgr, dd->decoder, dd->destIOHandle, fdGetCtrlMsgCallback, dd) != 0) {
                ret = 0;
                uarError(0, 1, "fdStartDecode(), function call StarRec_DecoderMgr_Prepare() failed", FD_FILE, 1393);
            }
        }
        if (ret == 1) {
            if (StarRec_PAL_strcmp(dd->decoder, "wav") == 0) {
                if (StarRec_DecoderMgr_ReadHeader(dd->mgr, dd->decoder) != 0) {
                    ret = 0;
                    uarError(0, 1, "fdStartDecode(), function call StarRec_DecoderMgr_ReadHeader() failed", FD_FILE,
                             1412);
                }
            }
        }
        if (ret == 1) {
            if (StarRec_DecoderMgr_Decode(dd->mgr, dd->decoder, dd->srcIOHandle) != 0) {
                ret = 0;
                uarError(0, 1, "fdStartDecode(), function call StarRec_DecoderMgr_Decode() failed", FD_FILE, 1434);
            } else if (StarRec_DecoderMgr_Finish(dd->mgr, dd->decoder) != 0) {
                ret = 0;
                uarError(0, 1, "fdStartDecode(), function call StarRec_DecoderMgr_Finish() failed", FD_FILE, 1444);
            }
        }
        if (ret == 0) {
            if (StarRec_DecoderMgr_Abort(dd->mgr, dd->decoder) != 0)
                uarError(0, 0, "fdStartDecode(), function call StarRec_DecoderMgr_Abort() failed", FD_FILE, 1465);
            dd->finished = 1;
        }
    }
    return ret;
}

int fileDecoderGetSampleBlock(void *handle, struct fdSampleBlock *sbd)
{
    struct fileDecoder *fd = 0;
    unsigned int i = 0;
    int size = 0;
    int ret = 1;

    fd = handle;
    if (fd == 0) {
        ret = 0;
        uarError(0, 1, "fileDecoderGetSampleBlock(), invalid parameter \"handle\"", FD_FILE, 512);
    } else if (sbd == 0) {
        ret = 0;
        uarError(0, 1, "fileDecoderGetSampleBlock(), invalid parameter \"sbd\"", FD_FILE, 518);
    } else {
        fd->status = FD_ERROR;
        sbd->status = FD_ERROR;
        sbd->blockSize = fd->files->blockSize;
        sbd->channels = 0;
        sbd->samples = 0;
        if (fd->start == 1) {
            fd->start = 0;
            fd->status = FD_FIRST_BLOCK;
            for (i = 0; i < fd->files->numOfFiles; i++) {
                if (fdStartDecode(&fd->decoderDataAry[i]) == 0) {
                    i = fd->files->numOfFiles;
                    ret = 0;
                    uarError(0, 1, "fileDecoderGetSampleBlock(), function call fdStartDecode() failed", FD_FILE, 551);
                }
            }
        } else {
            fd->status = FD_BLOCK;
        }
        if (ret == 1) {
            for (i = 0; i < fd->files->numOfFiles; i++) {
                if (StarRec_PAL_SemaWait(fd->decoderDataAry[i].sema) != 0) {
                    ret = 0;
                    fd->status = FD_ERROR;
                    i = fd->files->numOfFiles;
                    uarError(0, 1, "fileDecoderGetSampleBlock(), StarRec_PAL_SemaWait() failed\n", FD_FILE, 583);
                }
            }
            for (i = 0; i < fd->files->numOfFiles; i++) {
                if (fd->decoderDataAry[i].error == 1) {
                    fd->status = FD_ERROR;
                    i = fd->files->numOfFiles;
                    uarError(0, 0, "fileDecoderGetSampleBlock(), an error is indicated by the decoder callback",
                             FD_FILE, 602);
                }
            }
        }
        if (fd->status == FD_ERROR) {
            sbd->blockSize = 0;
        } else if (ret == 1) {
            sbd->samples = fd->sampleBuffer;
            i = 0;
            sbd->channels = fd->channels;
            while (i < fd->files->numOfFiles) {
                if (StarRec_IoTell(fd->decoderDataAry[i].destIOHandle, &size) != 0) {
                    ret = 0;
                    i = fd->files->numOfFiles;
                    fd->status = FD_ERROR;
                    uarError(0, 1, "fileDecoderGetSampleBlock(), function call StarRec_IoTell() failed", FD_FILE, 631);
                } else {
                    if (size < sbd->blockSize)
                        sbd->blockSize = size;
                    if (fd->decoderDataAry[i].finished == 1)
                        fd->status = FD_LAST_BLOCK;
                    i++;
                }
            }
            if (ret == 1) {
                if (fd->status == FD_LAST_BLOCK) {
                    for (i = 0; i < fd->files->numOfFiles; i++) {
                        if (fd->decoderDataAry[i].finished == 0) {
                            if (StarRec_DecoderMgr_Abort(fd->decoderDataAry[i].mgr,
                                                         fd->decoderDataAry[i].decoder) != 0) {
                                fd->status = FD_ERROR;
                                uarError(0, 1,
                                         "fileDecoderGetSampleBlock(), function call StarRec_DecoderMgr_Abort() failed",
                                         FD_FILE, 675);
                            }
                            fd->decoderDataAry[i].finished = 1;
                        }
                    }
                }
            }
        }
        sbd->status = fd->status;
    }
    return ret;
}
