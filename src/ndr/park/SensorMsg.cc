/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include <stdio.h>
#include <string.h>

void swap16(void *p) __asm__("FUN_08080846");
void swap32(void *p) __asm__("FUN_0808086a");
char *rleEncode(char *s) __asm__("FUN_08080d54");

struct BitWriter {
    char *buf;
    int pos;
    int size;
    int ok;
    int acc;
    int nbits;
};

void bitWriterInit(BitWriter *w, char *buf, int size) __asm__("FUN_08080b18");
void bitPut(BitWriter *w, int v, int n) __asm__("FUN_08080b4c");
char *bitFinish(BitWriter *w) __asm__("FUN_08080bf8");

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

unsigned sensorMsgSize(const SensorMsg *m, int n) __asm__("FUN_0807cd34");

class CSenLog {
public:
    virtual void Log(const char *fmt, ...);
    void Send(const SensorMsg *msg, int n) __asm__("FUN_0807ceb8");
};

#define S(o) swap16(p + (o))
#define L(o) swap32(p + (o))

void sensorMsgSwap(SensorMsg *m) __asm__("FUN_0807c63c");
void sensorMsgSwap(SensorMsg *m)
{
    char *p = (char *)m;
    int i;
    switch (m->type) {
    case 1:
    case 6:
        S(4); S(8); S(10); S(12); S(14); S(6); S(16);
        break;
    case 2:
    case 7:
        S(4); S(10); S(8); S(6);
        break;
    case 4:
    case 8:
        S(4);
        break;
    case 9:
        S(4); S(6); S(8); S(10); L(12);
        break;
    case 10:
        S(4); S(6);
        break;
    case 20:
        S(4); S(6); L(8);
        break;
    case 23:
        L(4); L(16); L(12); L(16); L(20); S(24); L(28);
        S(32); S(34); S(36); S(38); S(40); S(42); S(44); S(46); S(48); S(50);
        L(52); L(56); L(60); L(64); L(68); L(72);
        S(76); S(78); S(80); S(82); S(84);
        L(88); S(92);
        for (i = 0; i < 16; i++) {
            S(94 + 2 * i); S(0x8e + 2 * i); S(0xae + 2 * i); S(0xce + 2 * i);
            L(0xf0 + 4 * i); L(0x138 + 4 * i);
        }
        S(0x130); L(0x134); L(0x178); L(0x17c); S(0x180); L(0x184); L(0x188); L(0x18c); S(0x190); L(0x194);
        L(0x198);
        break;
    case 24:
        L(12); L(16); L(20); L(24); S(28); S(30); S(32); S(34); L(36); L(40); L(44); S(48); S(50); S(52); S(56);
        S(58);
        break;
    case 25:
        S(18); S(16); S(6); S(8); S(10); S(12); S(14); S(20); S(4);
        break;
    case 26:
        L(4); L(8); L(12); S(16); S(18);
        break;
    case 27:
        S(8); S(4); S(6); L(12); L(16); L(20);
        break;
    case 28:
        S(4); S(6); L(8); L(12); L(16); L(20);
        S(24); S(26); S(28); S(30); S(32); S(34); S(36); S(38); S(40); S(42); S(44);
        L(48); L(52); L(56); L(60); L(64); L(68);
        S(72); S(74); S(76); S(78); S(80); S(82);
        L(84); L(0x98); L(0x9c);
        for (i = 0; i < 16; i++)
            L(88 + 4 * i);
        break;
    case 21:
    case 31:
        S(4); S(8);
        break;
    case 22:
    case 32:
        S(4); S(8); S(6);
        break;
    case 3:
    case 33:
        S(4); L(8); S(12); S(6);
        break;
    case 29:
        S(4); S(6);
        for (i = 0; i < 10; i++) {
            S(8 + 2 * i); S(28 + 2 * i); S(48 + 2 * i); S(68 + 2 * i);
        }
        break;
    }
}

void CSenLog::Send(const SensorMsg *msg, int n)
{
    SensorMsg m;
    char buf[0x1fc];
    BitWriter w;
    char out[0x1fc];
    SensorMsg *p = &m;
    unsigned char *d;
    char *s;
    int cnt;
    int i;
    if (n == 0)
        n = sensorMsgSize(msg, sizeof(m));
    if (n == 0)
        return;
    memcpy(p, msg, n);
    sensorMsgSwap(p);
    bitWriterInit(&w, buf, sizeof(buf));
    bitPut(&w, p->type, 7);
    if (p->type == 4)
        cnt = 2;
    else if (p->type == 5)
        cnt = 0;
    else
        cnt = n - 4;
    d = (unsigned char *)p->text;
    for (i = 0; i < cnt; i++) {
        unsigned char *q = d;
        q += i;
        bitPut(&w, *q, 8);
    }
    s = bitFinish(&w);
    if (s == 0)
        return;
    if (p->type == 4)
        Log("M %s %s", s, p->nmea.text);
    else if (p->type == 5)
        Log("M %s %s", s, p->text);
    else {
        snprintf(out, sizeof(out), "%s", s);
        rleEncode(out);
        Log("M %s", out);
    }
}
