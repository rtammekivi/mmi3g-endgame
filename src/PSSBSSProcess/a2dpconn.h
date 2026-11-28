#include "sbc.h"
#include "dlist.h"

struct a2dp_buf {
    struct dl node;
    int index;
    void *data;
    unsigned short len;
    unsigned short cap;
};

struct a2dp_connBuf {
    unsigned char type;
    unsigned char len;
    char pad2[2];
    void *data;
};

struct a2dp_rtp {
    unsigned char v;
    unsigned char p;
    unsigned char m;
    unsigned char pt;
    unsigned short seq;
    unsigned int ts;
    unsigned int ssrc;
    unsigned char cc;
    unsigned int csrc[15];
};

struct a2dp_media {
    char pad0[0x10];
    unsigned short mtu;
    char pad12[0x8c - 0x12];
    struct a2dp_rtp rtp;
    char paddc[0x138 - 0xdc];
};

struct a2dp_connMsg {
    unsigned char tl;
    unsigned char b1;
    void *p;
};

struct a2dp_bufq {
    struct dl list;
    void *semA;
    void *semB;
    void *lock;
};

struct a2dp_srcParams {
    int on;
    unsigned int rateIn;
    unsigned int rateOut;
    int bufSize;
    int blockSize;
    int maxSize;
    int mode;
    int pad1c;
    void *filter;
};

struct a2dp_audioCfg {
    char name[0x100];
    int f04;
    int f08;
    char f0c[0x100];
    int f10;
    int f14;
    int f18;
    int f1c;
    int f20;
    int outMode;
    unsigned short rates[10];
};

struct a2dp_encoder {
    const char *name;
    int f04;
    int f08;
    int f0c;
    int f10;
    int f14;
    int f18;
    int f1c;
    int f20;
    int outMode;
    unsigned short rates[10];
    int f3c;
    int f40;
    void *audioOut;
    void *ring;
    void *thread0;
    void *thread1;
    void *thread2;
    struct sbc sbc;
    unsigned char fc0c;
    char padc0d;
    unsigned short seq;
    int seqValid;
    int resample;
    struct a2dp_buf *pool0;
    struct a2dp_bufq q0;
    struct a2dp_bufq q1;
    int n0;
    int n1;
    struct a2dp_buf *pool2;
    struct a2dp_bufq q2;
    struct a2dp_bufq q3;
    unsigned short rate;
    short padc7a;
    int n2;
    int n3;
    struct a2dp_buf *pool4;
    struct a2dp_bufq q4;
    struct a2dp_bufq q5;
    int n4;
    int n5;
    void *src[2];
    struct a2dp_srcParams srcParams[2];
    struct a2dp_buf inL;
    struct a2dp_buf inR;
    struct a2dp_buf outL;
    struct a2dp_buf outR;
    int running;
    unsigned short maxRate;
    unsigned short channels;
    unsigned short baseRate;
    short padd62;
};

struct a2dp_decoder {
    const char *name;
    int f04;
    int f08;
    int f0c;
    int f10;
    int f14;
    int f18;
    int f1c;
    int f20;
    int outMode;
    unsigned short rates[10];
    int f3c;
    int f40;
    void *audioIn;
    void *pcm;
    void *thread0;
    void *thread1;
    void *thread2;
    struct sbc_enc sbc;
    unsigned char f850;
    char pad851[3];
    int f854;
    int resample;
    struct a2dp_buf *pool0;
    struct a2dp_bufq q0;
    struct a2dp_bufq q1;
    unsigned short rate;
    short pad88a;
    int n0;
    int n1;
    struct a2dp_buf *pool2;
    struct a2dp_bufq q2;
    struct a2dp_bufq q3;
    int n2;
    int n3;
    struct a2dp_buf *pool4;
    struct a2dp_bufq q4;
    struct a2dp_bufq q5;
    int n4;
    int n5;
    void *src[2];
    struct a2dp_srcParams srcParams[2];
    struct a2dp_buf inL;
    struct a2dp_buf inR;
    struct a2dp_buf outL;
    struct a2dp_buf outR;
    int running;
    unsigned short maxRate;
    unsigned short channels;
};

struct a2dp_connSep {
    char pad0[8];
    unsigned short delay;
    unsigned char f10;
    long f12;
};

struct a2dp_connDelay {
    unsigned short delay;
    int f4;
    unsigned char f8;
};

struct a2dp_connEvent {
    signed char type;
    signed char b1;
    signed char b2;
    char pad3;
    int f4;
    union {
        void *arg;
        struct {
            unsigned char seid;
            int len;
            void *data;
            unsigned char sink;
            int f10;
        } cfg;
        struct {
            unsigned char seid;
            void *data;
            int len;
            struct a2dp_connDelay d0;
            struct a2dp_connDelay d1;
            int f24;
        } open;
        struct {
            void *data;
            int len;
            unsigned char seid;
            struct a2dp_connDelay d0;
            struct a2dp_connDelay d1;
        } close;
        struct {
            void *data;
            int len;
        } sec;
    };
};

struct a2dp_conn {
    char pad0[8];
    unsigned char isSink;
    char pad9[0x10 - 9];
    void *link;
    struct a2dp_media media;
    int state;
    void (*cb)(struct a2dp_connEvent *ev, void *ctx);
    struct a2dp_connEvent ev;
    int f184;
    struct a2dp_connBuf *buf;
    struct a2dp_connBuf *cfg;
    void *ctx;
    char addr[0x1a8 - 0x194];
    struct a2dp_connSep sep[2];
    struct a2dp_encoder *encoder;
    struct a2dp_decoder *decoder;
    void *mediaAddr;
    char name[0x2d4 - 0x1d4];
    int started;
    int pendingStart;
    int nsent;
    int nconnect;
    int nsignalMsg;
    int ncmds;
    int ndisconnect;
    int nrelease;
    int nreject;
    int nmediaClose;
    int nmediaOpen;
    int nmediaDisconnect;
    int nmediaMsg;
    int nmediaCmd;
    int f30c;
    int f310;
    int f314;
};

void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int avdtp_close(struct a2dp_conn *c) __asm__("FUN_08213e6c");
unsigned int avdtp_signal(struct a2dp_conn *c, int cmd, int len) __asm__("FUN_08214184");
unsigned char *avdtp_nextLabel(struct a2dp_conn *c) __asm__("FUN_08214414");
unsigned int avdtp_signalMsg(struct a2dp_conn *c, struct a2dp_connMsg *msg, int a) __asm__("FUN_082141c4");
unsigned int a2dp_mediaMsg(struct a2dp_media *m, struct a2dp_connMsg *msg, int a) __asm__("FUN_0821c6e0");
unsigned int a2dp_mediaCmd(struct a2dp_media *m, int cmd, int len) __asm__("FUN_0821c784");
unsigned int a2dp_mediaClose(struct a2dp_media *m) __asm__("FUN_0821c804");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");
int bt_parseAddr(const char *s, void *addr) __asm__("FUN_082022e4");
unsigned int avdtp_connect(struct a2dp_conn *c, void *addr) __asm__("FUN_08213f3c");
unsigned int a2dp_mediaOpen(struct a2dp_media *m, int a) __asm__("FUN_0821c87c");
unsigned int a2dp_mediaDisconnect(struct a2dp_media *m) __asm__("FUN_0821c8f4");
unsigned int avdtp_disconnect(struct a2dp_conn *c) __asm__("FUN_08214240");
unsigned int avdtp_respond(struct a2dp_conn *c, int accept) __asm__("FUN_082142c8");
int a2dp_connRelease(struct a2dp_conn *c) __asm__("FUN_0820346c");
int a2dp_connDestroy(struct a2dp_conn *c) __asm__("FUN_08202edc");
void a2dp_connEmit(struct a2dp_conn *c) __asm__("FUN_082035f0");
