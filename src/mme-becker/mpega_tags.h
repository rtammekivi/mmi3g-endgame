#ifndef MPEGA_TAGS_H
#define MPEGA_TAGS_H

#include <pthread.h>

struct mpega_tags {
    int f0;
    int f4;
    char *buf;
    char *name[100];
    char *value[100];
    int b[100];
    int c[100];
    int owned[100];
    int count;
};

struct mpega_priv {
    char pad0[16];
    pthread_mutex_t m10;
    pthread_mutex_t m18;
    char pad1[152 - 32];
    struct mpega_tags *tags;
    char *f9c;
    char pad3[16];
    char *fb0;
    void (*close_cb)(void);
};

struct mpega_pad {
    int type;
    char *name;
};

struct mpega_filter {
    int type;
    char *name;
    struct mpega_pad *pad2;
    struct mpega_pad *pad;
    struct mpega_priv *priv;
};

#endif
