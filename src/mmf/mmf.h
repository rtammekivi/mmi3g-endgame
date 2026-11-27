#ifndef MMF_H
#define MMF_H

#include <stdlib.h>
#include <string.h>
#include <errno.h>

void *AoGetInterface(void *ctrl, const char *name, int version, int index);

struct mmf_channel {
    char pad0[20];
    void *ctrl;
    char pad18[24];
    void *instream;
    struct mmf_channel *outstream;
};

struct mmf_filter {
    char pad0[12];
    unsigned flags;
    char pad10[0x470 - 0x10];
    struct mmf_channel *output;
    char pad474[4];
    struct mmf_channel *input;
};

struct mmf_graph {
    char pad0[16];
    void *clock;
    void *sync;
    void *timebase;
    char pad1c[88 - 0x1c];
    void *params;
    char pad5c[4];
    char **strings;
};

struct mmf_readlist;

struct mmf_entry {
    int pad[6];
};

struct mmf_list {
    struct mmf_readlist *owner;
    int size;
    int count;
    int padc;
    struct mmf_entry *entries;
};

struct mmf_listreader {
    int (*set_mode)(void *stream, unsigned mode);
    int (*next)(void *stream, void *list);
};

struct mmf_listmaker {
    int (*make)(struct mmf_filter *filter, void **list, int arg);
};

struct mmf_readlist {
    int nlists;
    int nentries;
    int current;
    struct mmf_channel *stream;
    struct mmf_filter *filter;
    struct mmf_listreader *reader;
    struct mmf_listmaker *maker;
    struct mmf_entry *entries;
    struct mmf_list *lists;
};

int MmfGetNextReadList(struct mmf_readlist *rl, int arg);

#endif
