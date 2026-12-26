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
