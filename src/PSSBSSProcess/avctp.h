#ifndef AVCTP_H
#define AVCTP_H
#include "avct.h"
#include "obexlink.h"

struct avctp;

enum { AVCTP_TXBUF = 0x200 };

struct avctp_req {
    unsigned char pdu;
    unsigned char f1;
    unsigned short len;
    unsigned char *data;
    int cont;
    unsigned short pos;
    unsigned short sent;
    unsigned char cpdu;
};

struct avctp_ev {
    unsigned char type;
    unsigned char f1[3];
    struct avctp *c;
    unsigned char f8[8];
    union {
        int arg;
        unsigned short key;
    } u;
    int press;
    unsigned char label;
    unsigned char f19[0x68 - 0x19];
};

struct avctp_tmr {
    unsigned char f0[8];
    struct avctp *c;
    void (*fn)(void *t);
};

struct avctp_attr {
    unsigned char id;
    unsigned char type;
};

struct avctp_pas {
    const char *name;
    unsigned char nlen;
    union {
        struct {
            const char *v[2];
            unsigned char len[2];
        } a2;
        struct {
            const char *v[3];
            unsigned char len[3];
        } a3;
        struct {
            const char *v[4];
            unsigned char len[4];
        } a4;
    } u;
};

struct avctp_elem {
    int id;
    const char *text;
    unsigned short len;
};

struct avctp_search {
    unsigned char f0[8];
    void *f8;
    unsigned char fc;
    unsigned char fd[3];
    const unsigned char *uuid;
    unsigned short f14;
    unsigned char f16[2];
    void (*cb)(void *e);
    unsigned char f1c[0x2a - 0x1c];
    unsigned short f2a;
    unsigned short f2c;
    unsigned char f2e;
    unsigned char f2f[0x74 - 0x2f];
};

struct avctp {
    unsigned short f0;
    unsigned char f2[2];
    void (*cb)(struct avctp *c, struct avctp_ev *e);
    struct avct_chan ch;
    unsigned char cur;
    unsigned char label;
    unsigned char f112[2];
    struct obex_link link;
    unsigned char f198[0x19c - 0x114 - sizeof(struct obex_link)];
    struct avctp_search svc;
    unsigned char sdpUuid[24];
    unsigned short features;
    unsigned char kstate;
    unsigned char f22b;
    struct avctp_tmr timer;
    unsigned char f23c[8];
    union {
        struct {
            union {
                unsigned short key;
                unsigned short keys[15];
            };
            unsigned char khead;
            unsigned char ktail;
            struct avct_pkt pkt;
            unsigned char f280[12];
        };
        struct {
            unsigned short tkey;
            unsigned char trc;
            unsigned char f247;
            struct avct_pkt tpkt;
            unsigned char f264[4];
            unsigned char tbuf[8];
        };
    };
    unsigned char nattr;
    unsigned char f28d;
    unsigned char f28e;
    struct avctp_attr attr[4];
    unsigned char f297;
    struct avctp_pas pas[4];
    struct avctp_elem elem[7];
    int f35c;
    int f360;
    unsigned char f364;
    unsigned char f365[3];
    unsigned char f368;
    unsigned char f369;
    unsigned char f36a[2];
    int f36c;
    unsigned char f370;
    unsigned char f371;
    unsigned short f372;
    unsigned char f374[0x386 - 0x374];
    unsigned short f386;
    char f388;
    unsigned char f389[3];
    int f38c;
    int f390;
    int busy;
    struct avct_pkt vpkt;
    unsigned char f3b4[4];
    unsigned char used[16];
    int cbusy;
    struct avct_pkt cpkt;
    unsigned char f3e8[8];
    struct avctp_req req;
    int f404;
    unsigned char cbuf[0x200];
    int f608;
    struct avctp_req rsp;
    int f620;
    unsigned char *rbase;
    unsigned short rsize;
    unsigned char rbuf[0x400];
    unsigned char fa2a[2];
    int fa2c;
};

#endif
