#ifndef MMI3G_IOM_H
#define MMI3G_IOM_H

#include <stdint.h>

#define IOM_DCMD_CREATE_INIT 0xc0040f00
#define IOM_DCMD_ATTACH_INPUT 0x80040f01
#define IOM_DCMD_STOP 0x00000f07
#define IOM_DCMD_PLAY 0x00000f06
#define IOM_DCMD_GET_TIME 0x40200f08
#define IOM_DCMD_GET_STATUS 0x40180f09
#define IOM_DCMD_ATTACH_OUTPUT 0x80040f20

#define IOM_STATUS_SIZE 0x18
#define IOM_TIME_SIZE 0x20

int iom_create_graph(const char *type, const char *name, int flags);
int iom_attach_input(int fd, const char *url, uint64_t fid);
int iom_attach_output(int fd, const char *name);
int iom_play(int fd);
int iom_stop(int fd);
int iom_get_status(int fd, void *buf);
int iom_get_time(int fd, void *buf);

#endif
