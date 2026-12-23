/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

struct SttsFormat {
    int f0[4];
    unsigned int blockSize;
};

struct SttsStream {
    void *stts;
    int f4;
    void *io;
    int f12[4];
    int direct;
    int f32[8];
    void *sema;
    int f68;
    unsigned int state;
    int f76[3];
    void *converter;
    struct SttsFormat *format;
    short *buffer;
    int f100[2];
    unsigned int available;
    unsigned int latency;
};

#define IS_STOPPED(stream) ((stream)->state == 4 || (stream)->state == 5)

extern void *stts_handle __asm__("d_0817f9f0");

int StarRec_SRC_Write_process(void *converter, const short *samples, unsigned int count, unsigned int *produced);
int StarRec_SRC_Write_getData(void *converter, short *samples, unsigned int count, int *frames);
int StarRec_IoWrite(void *io, const void *data, int size, int *written);
int StarRec_PAL_SemaWait(void *sema);
void SttsOutput_Write(short *data, unsigned int size, void *output) __asm__("FUN_080db4f8");

void SttsOutput_Write(short *data, unsigned int size, void *output)
{
    struct SttsStream *stream = 0;
    int written = 0;
    unsigned int offset = 0;
    unsigned int done = 0;
    int frames = 0;
    int ret = 0;
    int pos = 0;
    unsigned int produced;
    unsigned int count;
    int err;

    stream = output;
    if (stream == 0)
        return;
    if (size != 0 && data != 0) {
        short *out = 0;
        short *samples = data;

        while (!IS_STOPPED(stream) && ret == 0 && size != done) {
            if (stream->direct != 1) {
                produced = 0;
                count = 0;
                written = 0;
                if (frames == 0 && data != 0) {
                    count = (int)size / 2 - pos < stream->format->blockSize ? size / 2 - pos : stream->format->blockSize;
                    if (StarRec_SRC_Write_process(stream->converter, samples + pos, count, &produced) != 0) {
                        ret = 10;
                    } else {
                        pos += count;
                        stream->available += produced;
                        if (stream->available > stream->latency) {
                            produced = stream->available - stream->latency;
                            if (produced > 1536)
                                produced = 1536;
                            if (StarRec_SRC_Write_getData(stream->converter, stream->buffer, produced, &frames) != 0) {
                                ret = 10;
                            } else if (frames == 0) {
                                out = 0;
                                pos = 0;
                                done = size;
                                offset = 0;
                            } else {
                                stream->available -= frames;
                                out = stream->buffer;
                            }
                        } else {
                            done = pos * 2;
                            if (produced == 0) {
                                out = 0;
                                pos = 0;
                                done = size;
                                offset = 0;
                            }
                        }
                    }
                }
            } else {
                out = data;
                frames = (int)size / 2;
                pos = frames;
            }
            if (ret == 0 && out != 0) {
                err = StarRec_IoWrite(stream->io, out + offset / 2, frames * 2 - offset, &written);
                switch (err) {
                default:
                    ret = 10;
                    break;
                case 0:
                    offset += written;
                    if (frames * 2 == offset) {
                        if (pos * 2 == size) {
                            done = size;
                            pos = 0;
                        }
                        frames = 0;
                        offset = 0;
                    }
                    break;
                case 5:
                    if (STTS_FireCallback(stream, (struct SttsEvent *)&stream->io, 1) != 0 || StarRec_PAL_SemaWait(stream->sema) != 0)
                        ret = 10;
                    break;
                }
            }
        }
    }
    if (ret == 0)
        SttsOutput_Close((struct SttsOutput *)stream);
    if (IS_STOPPED(stream) || ret != 0)
        STTS_Abort(stts_handle, stream->stts);
    if (ret != 0)
        STTS_FireCallback(stream, 0, 5);
}
