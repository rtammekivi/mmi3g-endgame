/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

struct WaveHeader {
    char riff[4];
    unsigned int size;
    char wave[4];
    char fmt[4];
    unsigned int fmtSize;
    u16 format;
    u16 channels;
    unsigned int rate;
    unsigned int byteRate;
    u16 align;
    u16 bits;
    char data[4];
    unsigned int dataSize;
};

union DsrState {
    int value;
    u16 state;
};

struct DsrFrameData {
    u16 type;
    int data;
    int f8[5];
};

int StarRec_PAL_fclose(void *file);
void *StarRec_PAL_fopen(const char *path, const char *mode);
int StarRec_PAL_remove(const char *name);
int StarRec_PAL_fseek(void *file, int off, int whence);
int StarRec_PAL_ftell(void *file);
int StarRec_PAL_fread(void *buf, unsigned int size, unsigned int n, void *file);
int StarRec_PAL_fwrite(const void *buf, unsigned int size, unsigned int n, void *file);
int StarRec_PAL_GetEndianess(void);
void StarRec_PAL_msleep(int ms);
const char *AudioMatrix_GetErrorText(unsigned int err) __asm__("FUN_080f78c0");
int DsrF_SetParam(int handle, int no, ...) __asm__("FUN_080aa180");
int DsrF_AbortRecog(int handle) __asm__("FUN_080ad894");
int DsrF_ProcessData(int handle) __asm__("FUN_080ae968");
int DsrF_ProcessDataEx(int handle, void *data, int size, void *reference, int referenceSize) __asm__("FUN_080aea40");
int DsrF_GetStarRecStatus(int handle, unsigned short *state) __asm__("FUN_080aee18");
int DsrF_PutData(int handle, unsigned int type, void *data) __asm__("FUN_080b03dc");
int DsrF_SetTrainingWord(int handle, void *word) __asm__("FUN_080b1824");
int StarRec_Pdb_Process(void *pdb, void *msg, int more) __asm__("FUN_080a4c74");
int RecogFile_Close(void **file) __asm__("FUN_080f2484");
int RecogFile_Read(void *file, int *type, void **data) __asm__("FUN_080f2790");
int SSDsr_DoRecognizeThread(struct SSDsr *dsr) __asm__("FUN_080f08f4");

extern char d_08166660[], s_08170f88[], s_08170fac[], s_08170ffc[], s_08171048[], s_08171088[], s_081710c4[];
extern char s_081710e4[], s_08171104[], s_08171124[], s_08171140[], s_0817116c[], s_081711a8[], s_08171204[];
extern char s_0817122c[], s_08171234[], s_08171254[], s_081712a4[], s_081712f4[], s_08171340[], s_08171398[];
extern char s_081713f0[], s_08171430[], s_0817146c[], s_081714ac[], s_081714f0[], s_0817153c[];

#define SWAP16(value) ((u16)((((value) & 0xff) << 8) | (((value) & 0xff00) >> 8)))
#define SWAP32(value) (((value) << 24) | (((value) & 0xff00) << 8) | (((value) & 0xff0000) >> 8) | ((value) >> 24))

static inline void swapSamples(u16 *samples, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        *samples = SWAP16(*samples);
        samples++;
    }
}

static inline void swapShort(u16 *value)
{
    *value = SWAP16(*value);
}

static inline void swapInt(unsigned int *value)
{
    *value = SWAP32(*value);
}

static inline int createWaveHeader(struct SSDsr *dsr)
{
    if (dsr->waveHeader != 0) {
        internStarRec_PAL_free(dsr->waveHeader);
        dsr->waveHeader = 0;
    }
    dsr->waveHeader = internStarRec_PAL_malloc(sizeof(struct WaveHeader));
    if (dsr->waveHeader == 0)
        return 0;
    dsr->waveHeader->riff[0] = 'R';
    dsr->waveHeader->riff[1] = 'I';
    dsr->waveHeader->riff[2] = 'F';
    dsr->waveHeader->riff[3] = 'F';
    dsr->waveHeader->size = 0;
    dsr->waveHeader->wave[0] = 'W';
    dsr->waveHeader->wave[1] = 'A';
    dsr->waveHeader->wave[2] = 'V';
    dsr->waveHeader->wave[3] = 'E';
    dsr->waveHeader->fmt[0] = 'f';
    dsr->waveHeader->fmt[1] = 'm';
    dsr->waveHeader->fmt[2] = 't';
    dsr->waveHeader->fmt[3] = ' ';
    dsr->waveHeader->fmtSize = 16;
    dsr->waveHeader->format = 1;
    dsr->waveHeader->channels = 1;
    dsr->waveHeader->rate = dsr->f8;
    dsr->waveHeader->byteRate = dsr->f8 * 2;
    dsr->waveHeader->bits = 16;
    dsr->waveHeader->align = 2;
    dsr->waveHeader->data[0] = 'd';
    dsr->waveHeader->data[1] = 'a';
    dsr->waveHeader->data[2] = 't';
    dsr->waveHeader->data[3] = 'a';
    dsr->waveHeader->dataSize = 0;
    return 1;
}

static inline int writeWaveFile(struct SSDsr *dsr, const char *name)
{
    void *file;
    int size;
    u16 *data = 0;

    if (dsr == 0)
        return 0;
    if (createWaveHeader(dsr) != 1)
        return 0;
    file = StarRec_PAL_fopen(name, s_0817122c);
    if (file == 0) {
        StarRec_PAL_remove(name);
        return 0;
    }
    if (StarRec_PAL_fseek(file, 0, 2) != 0) {
        StarRec_PAL_fclose(file);
        return 0;
    }
    size = StarRec_PAL_ftell(file);
    if (size <= 0) {
        StarRec_PAL_fclose(file);
        return 0;
    }
    if (StarRec_PAL_fseek(file, 0, 0) != 0) {
        StarRec_PAL_fclose(file);
        return 0;
    }
    dsr->waveHeader->size = size + 36;
    if (StarRec_PAL_GetEndianess() == 1)
        swapInt(&dsr->waveHeader->size);
    dsr->waveHeader->dataSize = size;
    if (StarRec_PAL_GetEndianess() == 1)
        swapInt(&dsr->waveHeader->dataSize);
    data = internStarRec_PAL_malloc(size);
    if (data == 0) {
        StarRec_PAL_fclose(file);
        return 0;
    }
    if (StarRec_PAL_fread(data, 1, size, file) < size || StarRec_PAL_fseek(file, 0, 0) != 0) {
        StarRec_PAL_fclose(file);
        internStarRec_PAL_free(data);
        return 0;
    }
    if (StarRec_PAL_GetEndianess() == 1) {
        struct WaveHeader *header;

        swapSamples(data, (unsigned int)size >> 1);
        header = dsr->waveHeader;
        swapInt(&header->fmtSize);
        swapShort(&header->format);
        swapShort(&header->channels);
        swapInt(&header->rate);
        swapInt(&header->byteRate);
        swapShort(&header->align);
        swapShort(&header->bits);
    }
    if (StarRec_PAL_fwrite(dsr->waveHeader, sizeof(struct WaveHeader), 1, file) != 1
        || StarRec_PAL_fwrite(data, 1, size, file) != size) {
        StarRec_PAL_fclose(file);
        internStarRec_PAL_free(data);
        return 0;
    }
    if (StarRec_PAL_fclose(file) != 0) {
        internStarRec_PAL_free(data);
        return 0;
    }
    internStarRec_PAL_free(data);
    return 1;
}

static inline int sendDebugInfo(struct SSDsr *dsr)
{
    int ret = 0;
    int i;

    if (dsr == 0 || dsr->router == 0) {
        ret = 3;
    } else if (dsr->handle < 0) {
        ret = 3;
    } else {
        for (i = 0; dsr->grammars[i].name != 0 && ret == 0; i++) {
            if (dsr->grammars[i].id >= 0) {
                if (((int (*)(struct SSDsr *, int))dsr->grammars[i].f12)(dsr, dsr->grammars[i].loaded) != 0)
                    ret = 3;
            }
        }
    }
    return ret;
}

int SSDsr_DoRecognizeThread(struct SSDsr *dsr)
{
    u16 buffer[512];
    struct DsrFrameData frame;
    int type;
    void *msg;
    int more;
    int dataType;
    void *data;
    union DsrState state;
    int ret;
    int aborted;

    msg = 0;
    type = 0;
    more = 0;
    ret = 0;
    data = 0;
    dataType = 0;
    if (dsr == 0)
        return 0;
    while (dsr->started != 3) {
        aborted = 0;
        if (StarRec_PAL_MutexWait(dsr->fileLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_08170fac);
        if (dsr->file == 0 && dsr->recording == 0) {
            StarRec_PAL_MutexSignal(dsr->fileLock);
            if (dsr->audio->poll(dsr->audio, &type, &msg, &more) != 0)
                CDispatcher_SendError2Router(dsr->router, AudioMatrix_GetErrorText(ret));
        } else {
            StarRec_PAL_MutexSignal(dsr->fileLock);
            do {
                if (msg != 0) {
                    if (dsr->audio->release(dsr->audio, msg) != 0)
                        CDispatcher_SendError2Router(dsr->router, AudioMatrix_GetErrorText(ret));
                    msg = 0;
                }
                if (dsr->audio->wait(dsr->audio, &type, &msg, &more) != 0)
                    CDispatcher_SendError2Router(dsr->router, AudioMatrix_GetErrorText(ret));
            } while (msg != 0);
        }
        if (StarRec_PAL_MutexWait(dsr->audioLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_08170ffc);
        if (dsr->busy == 0)
            dsr->busy = 1;
        if (StarRec_PAL_MutexWait(dsr->fileLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_08170fac);
        if (dsr->f36 != 0 && dsr->file == 0 && dsr->recording == 0) {
            if (dsr->f200[1] == 1) {
                if (DsrF_ProcessDataEx(dsr->handle, 0, 0, 0, 0) != 0) {
                    if (DsrF_AbortRecog(dsr->handle) != 0)
                        CDispatcher_SendError2Router(dsr->router, s_08171048);
                    CDispatcher_SendError2Router(dsr->router, s_08171088);
                }
                if (dsr->event != 2 && dsr->event != 7 && dsr->event != 8 && dsr->event != 9) {
                    aborted = 1;
                    dsr->f192 = 1;
                }
            } else if (more != 0 && dsr->pdb != 0) {
                if (StarRec_Pdb_Process(dsr->pdb, msg, more) == 0) {
                    if (DsrF_ProcessData(dsr->handle) != 0)
                        CDispatcher_SendError2Router(dsr->router, s_081710c4);
                }
            }
        } else if (dsr->file != 0) {
            int n = StarRec_PAL_fread(buffer, 2, 512, dsr->file);
            int i;

            if (n > 0) {
                if (StarRec_PAL_GetEndianess() == 1)
                    for (i = 0; i < n; i++)
                        buffer[i] = SWAP16(buffer[i]);
                StarRec_PAL_msleep(1);
                ret = DsrF_ProcessDataEx(dsr->handle, buffer, n, 0, 0);
                if (ret != 0)
                    CDispatcher_SendError2Router(dsr->router, s_081710e4);
            } else if (dsr->event != 2 && dsr->event != 7 && dsr->event != 8 && dsr->event != 9) {
                if (dsr->event == 1 || dsr->event == 11) {
                    ret = DsrF_ProcessDataEx(dsr->handle, 0, 0, 0, 0);
                    if (ret != 0)
                        CDispatcher_SendError2Router(dsr->router, s_081710e4);
                } else {
                    ret = DsrF_AbortRecog(dsr->handle);
                    if (ret != 0)
                        CDispatcher_SendError2Router(dsr->router, s_08171104);
                }
                aborted = 1;
                dsr->f192 = 1;
            }
        } else if (dsr->recording != 0) {
            if (RecogFile_Read(dsr->recording, &dataType, &data) != 1) {
                if (dsr->event != 2 && dsr->event != 7 && dsr->event != 8 && dsr->event != 9) {
                    ret = DsrF_AbortRecog(dsr->handle);
                    if (ret != 0)
                        CDispatcher_SendError2Router(dsr->router, s_08171104);
                    aborted = 1;
                    dsr->f192 = 1;
                }
            } else {
                frame.type = dataType;
                frame.data = (int)data;
                if (DsrF_PutData(dsr->handle, 7, &frame) != 0)
                    CDispatcher_SendError2Router(dsr->router, s_08171124);
            }
        }
        StarRec_PAL_MutexSignal(dsr->fileLock);
        if (type == 7) {
            StarRec_PAL_MutexWait(dsr->lock);
            dsr->started = 3;
            dsr->resultState = 4;
            if (StarRec_PAL_SemaSignal(dsr->sema) != 0)
                CDispatcher_SendError2Router(dsr->router, s_08171140);
            StarRec_PAL_MutexSignal(dsr->lock);
        }
        if (msg != 0) {
            if (dsr->audio->release(dsr->audio, msg) != 0)
                CDispatcher_SendError2Router(dsr->router, AudioMatrix_GetErrorText(ret));
            msg = 0;
        }
        StarRec_PAL_MutexWait(dsr->lock);
        if (dsr->f192 == 1) {
            if (dsr->started == 1) {
                if (dsr->event == 7 || dsr->event == 2 || dsr->event == 8 || (dsr->event == 9 || aborted)) {
                    ret = DsrF_GetStarRecStatus(dsr->handle, &state.state);
                    if (ret != 0) {
                        CDispatcher_SendError2Router(dsr->router, s_0817116c);
                    } else if (state.state == 3 || state.state == 4 || state.state == 14 || state.state == 11 || state.state == 13) {
                        ret = DsrF_SetParam(dsr->handle, 275, d_08166660);
                        if (ret != 0)
                            CDispatcher_SendError2Router(dsr->router, s_081711a8);
                        StarRec_PAL_MutexWait(dsr->sdtLock);
                        if (state.state == 4 && dsr->event == 2 && dsr->training == 1) {
                            ret = DsrF_SetTrainingWord(dsr->handle, 0);
                            if (ret != 0)
                                CDispatcher_SendError2Router(dsr->router, s_08171204);
                        }
                        StarRec_PAL_MutexSignal(dsr->sdtLock);
                    }
                    if (dsr->f128[0] != 0) {
                        if (writeWaveFile(dsr, (char *)dsr->f128[0]) != 1) {
                            if (dsr->f128[0] != 0) {
                                internStarRec_PAL_free((void *)dsr->f128[0]);
                                dsr->f128[0] = 0;
                            }
                            CDispatcher_SendError2Router(dsr->router, s_08171234);
                        }
                        if (dsr->f128[0] != 0) {
                            internStarRec_PAL_free((void *)dsr->f128[0]);
                            dsr->f128[0] = 0;
                        }
                    }
                    StarRec_PAL_MutexWait(dsr->fileLock);
                    if (dsr->file != 0) {
                        StarRec_PAL_fclose(dsr->file);
                        dsr->file = 0;
                    }
                    StarRec_PAL_MutexSignal(dsr->fileLock);
                    if (dsr->event != 8 && !aborted) {
                        if (SSDsr_SendDetected(dsr) != 1)
                            CDispatcher_SendError2Router(dsr->router, s_08171254);
                    }
                    if (SSDsr_SendClosed(dsr) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_081712a4);
                    aborted = 0;
                    if (dsr->event == 8)
                        dsr->eventValue = 0;
                    if (dsr->f16[3] != 0 && (unsigned int)dsr->f16[3] < (unsigned int)dsr->eventValue)
                        dsr->eventValue = dsr->f16[3];
                    if (dsr->started != 3) {
                        if (dsr->started == 1)
                            dsr->started = 2;
                    }
                    if (DsrF_RegisterCallbackEx(dsr->handle, 7, 0, 0) != 0)
                        CDispatcher_SendError2Router(dsr->router, s_081712f4);
                    if (dsr->vqv != 0)
                        RecogFile_Close(&dsr->vqv);
                    if (dsr->recording != 0)
                        RecogFile_Close(&dsr->recording);
                    if (dsr->f200[0] == 1) {
                        if (DsrF_SetParam(dsr->handle, 30000, 0) != 0)
                            CDispatcher_SendError2Router(dsr->router, s_08171340);
                        else
                            dsr->f200[0] = 0;
                    }
                    if (dsr->f200[1] == 1) {
                        if (DsrF_SetParam(dsr->handle, 30001, 0) != 0)
                            CDispatcher_SendError2Router(dsr->router, s_08171398);
                        else
                            dsr->f200[1] = 0;
                    }
                }
            } else {
                if (DsrF_GetStarRecStatus(dsr->handle, &state.state) != 0) {
                    CDispatcher_SendError2Router(dsr->router, s_081713f0);
                } else if (state.state == 10 || state.state == 12) {
                    if (DsrF_AbortRecog(dsr->handle) != 0)
                        CDispatcher_SendError2Router(dsr->router, s_08171430);
                }
            }
            if (dsr->audioState == 1) {
                StarRec_PAL_MutexWait(dsr->fileLock);
                if (dsr->file == 0) {
                    if (dsr->audio->control(dsr->audio, 2, 0) != 0)
                        CDispatcher_SendError2Router(dsr->router, s_0817146c);
                    else
                        dsr->audioState = 0;
                }
                StarRec_PAL_MutexSignal(dsr->fileLock);
            }
            if (DsrF_RegisterCallbackEx(dsr->handle, 0, 0, 0) != 0)
                CDispatcher_SendError2Router(dsr->router, s_081714ac);
            if (dsr->event == 8 || dsr->event == 2 || dsr->event == 7 || dsr->event == 9) {
                StarRec_PAL_MutexWait((void *)dsr->f96);
                if (dsr->event != 7 && dsr->event != 8)
                    dsr->f16[2] = 1;
                if (dsr->grammars != 0) {
                    if (sendDebugInfo(dsr) != 0)
                        CDispatcher_SendError2Router(dsr->router, s_081714f0);
                }
                dsr->f16[2] = 0;
                StarRec_PAL_MutexSignal((void *)dsr->f96);
            }
            if (FrameBuffer_SetParams((struct FrameBuffer *)dsr, 0, 0) != 0)
                CDispatcher_SendError2Router(dsr->router, s_0817153c);
            dsr->f40 = dsr->event;
            dsr->event = 0;
        }
        if (dsr->started == 2 && dsr->resultState == 1) {
            if (StarRec_PAL_SemaSignal(dsr->sema) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_08170f88);
                StarRec_PAL_MutexSignal(dsr->audioLock);
                StarRec_PAL_MutexSignal(dsr->lock);
                return 0;
            }
            if (dsr->started != 3)
                dsr->started = 0;
        }
        StarRec_PAL_MutexSignal(dsr->lock);
        StarRec_PAL_MutexSignal(dsr->audioLock);
    }
    return 0;
}
