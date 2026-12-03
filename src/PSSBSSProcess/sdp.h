#ifndef SDP_H
#define SDP_H

#include "dlist.h"

struct bt_sdpConn {
    char pad0[8];
    unsigned char *buf;
    char pad0c[0x3c - 0xc];
    struct bt_sdpAttr *attr;
    struct bt_sdpRec *rec;
    int used;
    unsigned int len;
    unsigned int rlen;
    unsigned short cid;
    unsigned short mask;
    unsigned short total;
    unsigned short sent;
    unsigned short vlen;
    unsigned short voff;
    unsigned char hlen;
    unsigned char hoff;
    unsigned char st;
    unsigned char cont;
    unsigned char busy;
    unsigned char hdr[0x69 - 0x61];
    unsigned char data[0xe4 - 0x69];
};

struct bt_sdpReq;

struct bt_sdpFrame {
    char pad0[8];
    unsigned char *data;
    unsigned short len;
    unsigned char fe;
    char padf[0x14 - 0xf];
    void *f14;
    unsigned short f18;
    char pad1a[0x1f - 0x1a];
    unsigned char f1f;
    char pad20[0x34 - 0x20];
    unsigned char f34;
};

struct bt_sdpSrv {
    char pad0[0x43];
    unsigned char f43;
    char pad44[0x72 - 0x44];
    unsigned char state;
    char pad73[0x9c - 0x73];
    unsigned short cid9c;
    char pad9e[2];
    struct dl reqs;
    struct bt_sdpFrame fr;
    char pade0[0xe4 - 0xe0];
    unsigned short tid;
    unsigned char fe6;
    char pade7;
    struct bt_sdpReq *cur;
    struct bt_sdpConn *conn;
};

struct bt_sdpReq {
    struct dl link;
    struct bt_sdpSrv *srv;
    unsigned char type;
    char padd[3];
    void *f10;
    unsigned short f14;
    char pad16[2];
    void (*cb)(void *ev);
    void *f1c;
    unsigned char f20;
    char pad21;
    unsigned short f22;
    unsigned char *f24;
    unsigned short f28;
};

#endif
