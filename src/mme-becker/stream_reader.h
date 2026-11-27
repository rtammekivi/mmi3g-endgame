#ifndef STREAM_READER_H
#define STREAM_READER_H

#include <stdint.h>
#include <pthread.h>

struct sr_vt {
    char pad[0x14];
    int64_t (*seek)(void *, int64_t, int);
    int64_t (*tell)(void *);
    int64_t (*size)(void *);
};

struct sr_src {
    int pad;
    struct sr_vt *vt;
    void *ctrl;
    void *cookie;
};

struct sr_ops {
    struct sr_src *src;
    int (**res)(void *);
    void *f8;
    int fc;
    void *f10;
    int f14;
    pthread_mutex_t m18;
    pthread_mutex_t m20;
    int f28;
    int f2c;
    int f30;
    int f34;
    int f38;
    int f3c;
    int64_t f40;
    int f48;
    int pad4c;
    int64_t f50;
    int64_t pos;
    void *seektime;
    void (**stream)(void *, void *);
    int f68;
    int f6c;
    int f70;
    int f74;
    int f78;
    int f7c;
};

struct sr_pad {
    int type;
    char *name;
    int f8;
    int fc;
    int f10;
    char pad[0x43c - 0x14];
    int f43c;
    int f440;
    int f444;
    char pad2[0x458 - 0x448];
    int f458;
    char pad3[0x470 - 0x45c];
    void *cookie;
    char pad4[12];
    struct sr_ops *ops;
};

struct sr_obj {
    int type;
    char *name;
    int f8;
    struct sr_pad *pad;
    int f10;
    int f14;
    int f18;
};

#endif
