/* asmtree-syms: _ZN7CDrCoreC1Ev=0x08081858 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include <string.h>

void *operator new(unsigned n) throw();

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

extern "C" {
void bitWriterInit(BitWriter *w, char *buf, int size) __asm__("FUN_08080b18");
void bitPut(BitWriter *w, int v, int n) __asm__("FUN_08080b4c");
char *bitFinish(BitWriter *w) __asm__("FUN_08080bf8");
char *rleEncode(char *s) __asm__("FUN_08080d54");
char *streamData(LogStream *s, unsigned *len) __asm__("FUN_08081b64");
int encodeId(int *out, unsigned id) __asm__("FUN_08081600");
unsigned checksum(const char *p, int n) __asm__("FUN_080815c8");
}

struct DrChannel {
    DrChannel(char *p, int n, int per) : prev(p), size(n), prevLen(0), count(-1), period(per) {}
    char *prev;
    int size;
    unsigned prevLen;
    int count;
    int period;
};

class CDrCore {
public:
    CDrCore();
    int run(LogStream *s, char *out, unsigned size, int *outLen) __asm__("FUN_08081658");
    DrChannel *mCh[256];
};

int CDrCore::run(LogStream *s, char *out, unsigned size, int *outLen)
{
    BitWriter w;
    unsigned len;
    int id;
    DrChannel *ch = 0;
    char *data = streamData(s, &len);
    unsigned kind;
    int nbits;
    int n = 0;
    unsigned crc;
    if (len + 8 > size)
        return -4097;
    if (data == 0)
        return -4106;
    kind = s->mode;
    if (kind <= 255) {
        ch = mCh[kind];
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
    if (nbits == 7)
        n++;
    else
        n += 2;
    if (ch != 0) {
        bitPut(&w, ch->count, 7);
        n++;
    }
    bitFinish(&w);
    if (ch != 0) {
        if (ch->count != 0) {
            unsigned i;
            for (i = ch->prevLen; i < len; i++)
                ch->prev[i] = '%';
            ch->prev[i] = 0;
            for (i = 0; i < len; i++)
                out[n + 5 + i] = (((data[i] - 0x25) ^ (ch->prev[i] - 0x25)) & 0x7f) + 0x25;
        } else
            memcpy(&out[n + 5], data, len);
        memcpy(ch->prev, data, len);
        ch->prevLen = len;
    } else
        memcpy(&out[n + 5], data, len);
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

CDrCore::CDrCore()
{
    memset(mCh, 0, sizeof(mCh));
    mCh[26] = new DrChannel(new char[0x200], 0x200, 10);
    mCh[28] = new DrChannel(new char[0x200], 0x200, 10);
    mCh[31] = new DrChannel(new char[0x200], 0x200, 10);
    mCh[29] = new DrChannel(new char[0x200], 0x200, 10);
    mCh[30] = new DrChannel(new char[0x200], 0x200, 10);
    mCh[32] = new DrChannel(new char[0x200], 0x200, 10);
    mCh[33] = new DrChannel(new char[0x200], 0x200, 10);
    mCh[34] = new DrChannel(new char[0x200], 0x200, 0);
    mCh[35] = new DrChannel(new char[0x200], 0x200, 0);
    mCh[36] = new DrChannel(new char[0x200], 0x200, 0);
    mCh[21] = new DrChannel(new char[0x200], 0x200, 10);
    mCh[22] = new DrChannel(new char[64], 64, 0);
    mCh[39] = new DrChannel(new char[3000], 39, 0);
    mCh[41] = new DrChannel(new char[0x200], 0x200, 0);
}
