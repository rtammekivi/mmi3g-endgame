#ifndef MEDIARM_EXT_H
#define MEDIARM_EXT_H

struct a2dp_absvol;

struct MediaRm_ext {
    int t;
    unsigned int notify;
    unsigned int idle;
    unsigned int replies;
    unsigned int bytes;
    unsigned int eof;
    unsigned int reads;
    unsigned int direct;
    unsigned int parked;
    unsigned int depth;
    unsigned int maxdepth;
    unsigned int size;
    int rpid;
    int rtid;
    unsigned int stk[8];
    int stk_t;
    int fetch;
    int stale;
    struct a2dp_absvol *absvol;
    int ended;
    void *reader;
    void *stopped;
    int failed;
    int reports;
};

struct MediaRm_ext *MediaRm_Ext(void *dev);

#endif
