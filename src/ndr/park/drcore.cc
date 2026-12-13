#include <string.h>

struct BitWriter {
    char *buf;
    int pos;
    int size;
    int ok;
    int acc;
    int nbits;
};

struct LogStream {
    char *buf;
    int size;
    unsigned mode;
    BitWriter bits;
    int done;
};

struct DrChannel {
    char *prev;
    int size;
    unsigned prevLen;
    int count;
    int period;
};

extern "C" {
void bitWriterInit(BitWriter *w, char *buf, int size) __asm__("FUN_08080b18");
void bitPut(BitWriter *w, int v, int n) __asm__("FUN_08080b4c");
char *bitFinish(BitWriter *w) __asm__("FUN_08080bf8");
char *rleEncode(char *s) __asm__("FUN_08080d54");
char *streamData(LogStream *s, unsigned *len) __asm__("FUN_08081b64");
int encodeId(int *out, unsigned id) __asm__("FUN_08081600");
unsigned checksum(const char *p, int n) __asm__("FUN_080815c8");
}

int drCoreRun(DrChannel **core, LogStream *s, char *out, unsigned size, int *outLen) __asm__("FUN_08081658");
int drCoreRun(DrChannel **core, LogStream *s, char *out, unsigned size, int *outLen)
{
    BitWriter w;
    unsigned len;
    int id;
    DrChannel *ch = 0;
    char *data = streamData(s, &len);
    unsigned kind;
    int nbits;
    int n;
    unsigned crc;
    if (len + 8 > size)
        return -4097;
    if (data == 0)
        return -4106;
    kind = s->mode;
    if (kind <= 255) {
        ch = core[kind];
        if (ch != 0 && ++ch->count > ch->period)
            ch->count = 0;
    }
    out[0] = 0xa7;
    out[1] = 0x27;
    out[2] = 9;
    bitWriterInit(&w, out + 5, 4);
    nbits = encodeId(&id, kind);
    if (nbits == 0)
        return -4103;
    bitPut(&w, id, nbits);
    n = 2;
    if (nbits == 7)
        n = 1;
    if (ch != 0) {
        n++;
        bitPut(&w, ch->count, 7);
    }
    bitFinish(&w);
    if (ch == 0)
        memcpy(out + n + 5, data, len);
    else {
        if (ch->count == 0)
            memcpy(out + n + 5, data, len);
        else {
            unsigned i;
            for (i = ch->prevLen; i < len; i++)
                ch->prev[i] = '%';
            ch->prev[i] = 0;
            for (i = 0; i < len; i++)
                out[n + 5 + i] = (((data[i] - 0x25) ^ (ch->prev[i] - 0x25)) & 0x7f) + 0x25;
        }
        memcpy(ch->prev, data, len);
        ch->prevLen = len;
    }
    n += len;
    out[n + 5] = 0;
    if (ch != 0) {
        rleEncode(out + 5);
        n = strlen(out + 5);
    }
    out[n + 5] = '\n';
    out[n + 6] = 0;
    crc = checksum(out + 5, n);
    out[3] = (crc & 0x3f) + 0x30;
    out[4] = ((crc >> 6) & 0x3f) + 0x30;
    if (outLen != 0)
        *outLen = n + 6;
    return 0;
}
