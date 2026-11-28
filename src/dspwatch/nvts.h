#ifndef NVTS_H
#define NVTS_H

#include <stdint.h>

typedef unsigned NvError;

struct nv_client_param {
    unsigned handle;
    unsigned x;
    int fd;
};

struct nv_map_param {
    unsigned handle;
    unsigned x;
    int id;
    unsigned pad[9];
    unsigned addr0;
    unsigned addr1;
};

struct nv_shm_param {
    unsigned handle;
    unsigned x;
    int id;
    unsigned flags;
    unsigned addr;
    unsigned last;
};

struct nv_mem_param {
    unsigned handle;
    unsigned x;
    int kind;
    int id;
    unsigned addr;
    unsigned pad;
    unsigned last;
    unsigned pad2;
};

struct nv_msg_param {
    unsigned handle;
    unsigned x;
    unsigned char data[16];
    int fd;
};

NvError NvTSAlloc(unsigned type, void *param, unsigned size);
NvError NvTSFree(unsigned type, void *param);
NvError NvTSQuery(unsigned handle, unsigned x, unsigned subcmd, void *user);
NvError NvTSProgram(unsigned handle, unsigned x, unsigned subcmd, void *user);
NvError NvTSInit(unsigned handle, unsigned x);
int nvTsWrite(int fd, void *buf, unsigned dest, unsigned len);
int nvTsTestDevCtl(int fd, void *buf, unsigned dest, unsigned len);
NvError NvTSTest(unsigned handle, unsigned x);
NvError NvTSBootDsp(unsigned handle, unsigned x);
NvError NvTSMsg(unsigned handle, unsigned x, unsigned dir, void *param);
NvError NvTSUnblockOSEvent(unsigned handle, unsigned x, int fd);

#endif
