#include <string.h>

typedef struct {
    char *buf;
    int pos;
    int size;
    int ok;
    int acc;
    int nbits;
} BitWriter;

typedef struct {
    char *buf;
    int size;
    int mode;
    BitWriter bits;
    int done;
} LogStream;

void bitWriterInit(BitWriter *w, char *buf, int size) __asm__("FUN_08080b18");
char *bitFinish(BitWriter *w) __asm__("FUN_08080bf8");

int streamReset(LogStream *s, int mode) __asm__("FUN_08081b04");
int streamReset(LogStream *s, int mode)
{
    s->done = 0;
    s->mode = mode;
    bitWriterInit(&s->bits, s->buf, s->size);
    return 0;
}

int streamFinish(LogStream *s) __asm__("FUN_08081b2c");
int streamFinish(LogStream *s)
{
    if (s->done != 0)
        return -4099;
    s->done = 1;
    if (bitFinish(&s->bits) != 0)
        return 0;
    return -4097;
}

char *streamData(LogStream *s, int *len) __asm__("FUN_08081b64");
char *streamData(LogStream *s, int *len)
{
    if (s->done == 0)
        return 0;
    *len = strlen(s->buf);
    return s->buf;
}
