/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void *internStarRec_PAL_realloc(void *data, unsigned int size);
void *StarRec_PAL_memcpy(void *to, const void *from, unsigned int size);
int sseSetParam(void *sse, int id, int value) __asm__("FUN_0804a8c8");
int sseProcess(void *sse, struct SrecSignal *signal, const short **input, int f12,
               const short **input2) __asm__("FUN_080486e0");
void Srec_013(int profile, int id, int count) __asm__("FUN_080b5230");
int DsrPhase_2549(struct SrecPcm *pcm) __asm__("FUN_0810cf84");
int DataBuf_Skip(struct SrecPcm *pcm, int count) __asm__("FUN_0810cf58");
int DataBuf_Write(struct SrecPcm *pcm, const short *samples, int count) __asm__("FUN_0810ce2e");
void Srec_004(int f716, const short *samples, int count) __asm__("FUN_080b3560");
void Srec_ComputeFeatures(int f196, const short *samples, struct SrecFeature *features) __asm__("FUN_0810d29c");
int Srec_ProcessFeatures(struct Srec *srec, struct SrecFeature *features, int last) __asm__("FUN_080b76e4");
int Srec_ProcessInput(struct Srec *srec, int last) __asm__("FUN_080b6d48");

int Srec_ProcessInput(struct Srec *srec, int last)
{
    int error;
    struct SrecSession *session = &srec->session;
    int size = srec->frameSize;
    int rest;
    int count;
    int rest2;
    int count2;
    const short *input;
    const short *input2;

    input2 = 0;
    rest = session->rest;
    count = session->count + rest;
    rest2 = session->rest2;
    count2 = session->count2 + rest2;
    if (session->delay > 0)
        count += session->delay;
    else
        count2 = count2 - session->delay;
    if (session->f4)
        sseSetParam(srec->sse, 7, 2);
    else
        sseSetParam(srec->sse, 7, 1);
    while (count >= size && (!session->f4 || count2 >= size)) {
        if (session->f4) {
            if (session->delay > 0) {
                if (session->delay > size) {
                    StarRec_PAL_memcpy(session->buffer, session->delayed, size * 2);
                    session->delayed += size;
                    session->delay = session->delay - size;
                    rest = size;
                } else {
                    StarRec_PAL_memcpy(session->buffer, session->delayed, session->delay * 2);
                    rest = session->delay;
                    session->delay = 0;
                }
            } else if (session->delay < 0) {
                if (-session->delay > size) {
                    StarRec_PAL_memcpy(session->buffer2, session->delayed, size * 2);
                    session->delayed += size;
                    session->delay = session->delay + size;
                    rest2 = size;
                } else {
                    StarRec_PAL_memcpy(session->buffer2, session->delayed, session->delay * -2);
                    rest2 = -session->delay;
                    session->delay = 0;
                }
            }
            if (rest2) {
                if (rest2 < size) {
                    StarRec_PAL_memcpy(session->buffer2 + rest2, session->input2, (size - rest2) * 2);
                    session->input2 += size - rest2;
                }
                input2 = session->buffer2;
                session->rest2 = rest2 = 0;
            } else {
                input2 = session->input2;
                session->input2 += size;
            }
            count2 -= size;
        }
        if (rest) {
            if (rest < size) {
                StarRec_PAL_memcpy(session->buffer + rest, session->input, (size - rest) * 2);
                session->input += size - rest;
            }
            input = session->buffer;
            session->rest = rest = 0;
        } else {
            input = session->input;
            session->input += size;
        }
        count = count - size;
        Srec_013(srec->profile, 10, 0);
        sseProcess(srec->sse, srec->signal, &input, 0, &input2);
        Srec_013(srec->profile, 10, 0);
        if (session->skip > 0) {
            session->skip = session->skip - 1;
            continue;
        }
        if (session->samples.print)
            session->samples.print(session->samples.context, session->samples.user, input, size, 2);
        if (srec->f628) {
            int written;
            int room = session->pcm->size - DsrPhase_2549(session->pcm);

            if (room < size)
                DataBuf_Skip(session->pcm, size);
            written = DataBuf_Write(session->pcm, *srec->signal->samples, size);
        }
        Srec_004(srec->f716, *srec->signal->samples, size);
        if (srec->sink.write) {
            char *data;
            struct SrecRecord record;
            struct SrecSink sink = srec->sink;
            unsigned short length = size * 2 + 2;

            if (!srec->f720 || srec->f724 < length) {
                srec->f720 = internStarRec_PAL_realloc(srec->f720, length);
                if (!srec->f720)
                    return 9;
                srec->f724 = length;
            }
            data = srec->f720;
            *data++ = 10;
            *data++ = size;
            StarRec_PAL_memcpy(data, *srec->signal->samples, size * 2);
            record.size = length;
            record.data = srec->f720;
            sink.write(sink.context, 10, &record, sink.user);
        }
        Srec_ComputeFeatures(srec->f196, *srec->signal->samples, srec->features);
        error = Srec_ProcessFeatures(srec, srec->features, last);
        if (error)
            return error;
    }
    if (count > size) {
        if (session->delay + count > session->maxDelay)
            return 15;
        session->delay = session->delay + count;
        StarRec_PAL_memcpy(session->delayBuffer + session->delay, session->input, count * 2);
        session->delayed = session->delayBuffer;
        count = 0;
    }
    session->rest = count;
    if (count > 0)
        StarRec_PAL_memcpy(session->buffer + rest, session->input, (count - rest) * 2);
    if (count2 > size) {
        if (session->delay + count2 > session->maxDelay)
            return 15;
        session->delay = session->delay - count2;
        StarRec_PAL_memcpy(session->delayBuffer + -session->delay, session->input2, count2 * 2);
        session->delayed = session->delayBuffer;
        count2 = 0;
    }
    session->rest2 = count2;
    if (count2 > 0)
        StarRec_PAL_memcpy(session->buffer2, session->input2, count2 * 2);
    return 0;
}
