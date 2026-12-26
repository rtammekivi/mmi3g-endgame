/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN8CNmeaOutC1Ev=0x0807c62c */
#include <string.h>
#include "tokenizer.h"

const char *tokCurrent(CTokenizer *t) __asm__("FUN_08080f70");
int tokMatch(CTokenizer *t, const char *s) __asm__("FUN_080814e0");
char *rleDecode(const char *src, char *dst, int size) __asm__("FUN_08080b00");

struct BitReader {
    long long a;
    long long b;
    int ok;
};

void bitReaderInit(BitReader *r, const char *buf) __asm__("FUN_08081568");
int bitGet(BitReader *r, int n, int sign) __asm__("FUN_0808158c");

struct SensorMsg {
    int type;
    union {
        struct {
            short len;
            char text[0x1ae];
        } nmea;
        char text[0x1b0];
    };
};

void sensorMsgSwap(SensorMsg *m) __asm__("FUN_0807c63c");

class CNmeaOut {
public:
    CNmeaOut();
    int Read(CTokenizer *t, SensorMsg *m, int *len) __asm__("FUN_0807cba4");
};

CNmeaOut::CNmeaOut()
{
}

int CNmeaOut::Read(CTokenizer *t, SensorMsg *m, int *len)
{
    char buf[500];
    BitReader r;
    if (!tokMatch(t, "M "))
        return 0;
    memset(m, 0, sizeof(*m));
    rleDecode(tokCurrent(t), buf, sizeof(buf));
    bitReaderInit(&r, buf);
    m->type = bitGet(&r, 7, 1);
    *len = 4;
    if (m->type == 4) {
        m->nmea.len = bitGet(&r, 16, 1);
        tokSkip(t);
        strncpy(m->nmea.text, tokCurrent(t), 0x104);
        m->nmea.text[0x103] = 0;
        sensorMsgSwap(m);
        *len += 2;
        *len += strlen(m->nmea.text) + 1;
    } else if (m->type == 5) {
        tokSkip(t);
        strncpy(m->text, tokCurrent(t), 0x104);
        m->text[0x103] = 0;
        *len += strlen(m->text) + 1;
    } else {
        char *d = m->text;
        while (r.ok && *len <= 0x1af) {
            *d++ = bitGet(&r, 8, 1);
            (*len)++;
        }
        sensorMsgSwap(m);
    }
    return 1;
}

unsigned sensorMsgSize(const int *m, int n) __asm__("FUN_0807cd34");
unsigned sensorMsgSize(const int *m, int n)
{
    unsigned size;
    if (n < 4)
        return 0;
    size = 4;
    switch (*m) {
    case 21:
    case 31:
        size += *(const unsigned short *)(m + 2) + 8;
        break;
    case 2:
    case 7:
        size += 8;
        break;
    case 20:
        size += 8;
        break;
    case 3:
    case 33:
        size += 12;
        break;
    case 9:
        size += 12;
        break;
    case 24:
        size += 56;
        break;
    case 25:
        size += 18;
        break;
    case 26:
        size += 16;
        break;
    case 27:
        size += 20;
        break;
    case 28:
        size += 0x9c;
        break;
    case 23:
        size += 0x1b0;
        break;
    case 10:
        size += 4;
        break;
    case 1:
    case 6:
        size += 14;
        break;
    case 4:
    case 8:
        size += strlen((const char *)m + 6) + 3;
        break;
    case 22:
    case 32:
        size += 6;
        break;
    case 0:
        size = 0;
        break;
    case 5:
        size += strlen((const char *)m + 4) + 1;
        break;
    case 29:
        size += 84;
        break;
    }
    if (size > 0x1b4)
        size = 0;
    return size;
}
