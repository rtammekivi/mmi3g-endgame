#ifndef MLDR_H
#define MLDR_H

#include <stddef.h>
#include <time.h>

#define MLDR_EINVAL -1101
#define MLDR_ENODEV -1103
#define MLDR_SLOGC 0x104e2b

struct mldr_iface;

struct mldr_config {
    unsigned char mode;
    char pad1[3];
    unsigned mask;
    int x8;
    int idx;
    unsigned char thread;
    char pad11[3];
    int x14;
    unsigned flags;
};

struct mldr_ops {
    int (*init)();
    int (*shutdown)();
    int (*config)();
    int (*driveaccess_set)();
    int (*driveaccess_get)();
    int (*drivespeed_set)();
    int (*drivespeed_get)();
    int (*eject)();
    int (*retract)();
    int (*driveinfo)();
    int (*load)();
    int (*select_slot)();
    int (*eject_slot)();
    int (*close_door)();
    int (*init_mechanism)();
    int (*poll_drive)();
};

struct mldr_driveinfo {
    unsigned char type;
    char pad1[3];
    int status;
    char vendor[9];
    char product[17];
    char revision[5];
    char vspecific[21];
    char pad[0xbc - 0x3c];
};

struct drive_generic {
    int x0;
    const char *name;
    const char *model;
    int status;
    int type;
    char pad14[0xd8 - 0x14];
    struct mldr_ops ops;
    void *priv;
    unsigned debug;
};

struct cam_device {
    int unit;
    char path[128];
    int fd;
    int fd2;
    int valid;
    struct mldr_driveinfo info;
};

struct atapi_device {
    int unit;
    char path[128];
    int fd;
    int fd2;
    struct drive_generic gen;
    int valid;
    struct mldr_driveinfo info;
};

struct atapi_sense {
    unsigned char b[32];
};

struct dvd_physinfo {
    unsigned char part_version;
    int book_type;
    int layer_type;
    int track_path;
    int num_layers;
    unsigned start_sector;
    unsigned end_sector;
    unsigned end_sector_l0;
};

struct speed_slot {
    unsigned char valid;
    char pad1[3];
    int speed;
    struct {
        int mode;
        int x4;
    } tab[18];
};

#define MLDR_STATUS_COMMON \
    unsigned char nslots; \
    unsigned char x1; \
    char pad2[2]; \
    int slot[10]; \
    int x2c; \
    char pad30[2]; \
    unsigned char bca[188]; \
    char padee[2]; \
    int xf0; \
    int xf4; \
    int xf8; \
    int xfc; \
    unsigned x100; \
    char pad104[0x10c - 0x104]; \
    int x10c; \
    char pad110[0x114 - 0x110]; \
    struct speed_slot spd[4]; \
    unsigned last_sense; \
    unsigned debug

struct mldr_status {
    MLDR_STATUS_COMMON;
    char pad37c[0x3bc - 0x37c];
    int model;
    char pad3c0[0x3d0 - 0x3c0];
    unsigned char x3d0;
    char pad3d1[3];
    struct timespec x3d4;
    unsigned x3dc;
    char pad3e0[0x3e4 - 0x3e0];
};

struct mldr_status_alt {
    MLDR_STATUS_COMMON;
    char pad37c[0x3cc - 0x37c];
    unsigned x3cc;
    char pad3d0[0x3d4 - 0x3d0];
    unsigned char x3d4;
    char pad3d5[3];
    struct timespec x3d8;
};

struct matsushita_status {
    int x0;
    int state;
    int x8;
    int model;
    MLDR_STATUS_COMMON;
    char pad38c[0x3dc - 0x38c];
    int x3dc;
    unsigned char x3e0;
    unsigned char x3e1;
    char pad3e2[2];
    struct timespec x3e4;
    unsigned x3ec;
};

struct mldr_event {
    int xf8;
    int xf0;
    int xf4;
    int x10c;
    unsigned char slots[44];
    int x2c;
    char pad40[0x100 - 0x40];
    unsigned char drive[188];
    int xfc;
    unsigned x100;
    char pad1c4[0x1cc - 0x1c4];
};

struct mldr_iface {
    const char *name;
    int state;
    int type;
    void *arg;
    void *dev;
    int unit;
    char pad18[0xd4 - 0x18];
    unsigned debug;
    int access;
    struct mldr_ops ops;
};

struct mldr_callbacks {
    int (*x0)();
    int (*mech)();
    int (*door)();
    int (*disc_status)();
    int (*slot)();
    int (*disc)();
    int (*drive)();
    int (*temp)();
    int (*error)();
};

struct mldr_version {
    unsigned short x0;
    unsigned short x2;
    char date[32];
    char time[32];
};

struct mldr_handle {
    int x0;
    unsigned char mode;
    char pad5[3];
    int x8;
    int xc;
    int idx;
    unsigned char thread;
    char pad15[3];
    int x18;
    unsigned flags;
    char pad20[0x38 - 0x20];
    int tid;
    int chid;
    int timer;
    struct itimerspec its;
    struct mldr_event ev;
    struct mldr_callbacks cb;
    struct mldr_version ver;
    unsigned debug;
    char pad28c[0x294 - 0x28c];
    struct mldr_iface iface[3];
};

struct mldr_interface {
    int x0;
    int (*init)();
};

int slogf(int opcode, int severity, const char *fmt, ...);
int drive_generic_init(struct drive_generic *gen);
int drive_generic_initfn(struct drive_generic *gen);
int drive_generic_initdata(struct drive_generic *gen, struct mldr_status *st);
int AtapiCtrlDevctl(struct atapi_device *dev, int *fd, int cmd, void *data, int size);
int AtapiCtrlDeviceOpen(struct atapi_device *dev, int *fd);
int AtapiCtrlDeviceClose(struct atapi_device *dev, int *fd);
int AtapiCtrlOpEject(struct atapi_device *dev, int *fd);
int AtapiCtrlOpRetract(struct atapi_device *dev, int *fd);
int AtapiCtrlOpReadDvdStructPhysicalInfo(struct atapi_device *dev, int *fd, unsigned char layer,
                                         struct dvd_physinfo *info, unsigned *err);
int AtapiCtrlOpReadDvdStructBCA(struct atapi_device *dev, int *fd, unsigned char layer, unsigned char *bca,
                                unsigned *err);
int AtapiCtrlCmd(struct atapi_device *dev, int *fd, unsigned flags, const void *cdb, unsigned cdblen,
                 void *data, unsigned datalen, unsigned *resid, unsigned char *sense);
unsigned AtapiCtrlGetSenseErrorCode(struct atapi_sense sense);
int AtapiCtrlOpSetCdSpeed(struct atapi_device *dev, int *fd, unsigned *err, int speed);
int AtapiCtrlOpSendCmdOneByteData(struct atapi_device *dev, int *fd, unsigned *err, unsigned char op,
                                  unsigned char value, int pos);
int AtapiCtrlOpTestUnitReady(struct atapi_device *dev, int *fd, unsigned *err, unsigned char *sense_out);
int AtapiCtrlOpRequestSense(struct atapi_device *dev, int *fd, unsigned *err, unsigned char *buf);
int AtapiCtrlOpSendPreparedCmd(struct atapi_device *dev, int *fd, unsigned *err, const unsigned char *cmd);
int AtapiCtrlOpSendPreparedCmdDataOut(struct atapi_device *dev, int *fd, unsigned *err, const unsigned char *cmd,
                                      void *data, unsigned len);
int AtapiCtrlOpReadCapacity(struct atapi_device *dev, int *fd, unsigned *capacity, unsigned *err);
int AtapiCtrlOpMediaStatus(struct atapi_device *dev, int *fd, unsigned char *present, unsigned char *open,
                           unsigned *err);
int drive_generic_checksensecode(struct mldr_status *st, unsigned code, unsigned char *changed);
int drive_generic_detectmediatype(struct mldr_iface *ifc, struct mldr_status *st);
int drive_generic_genevent(struct mldr_iface *ifc, struct mldr_event *ev, struct mldr_status *st);
int drive_generic_emitevent(struct mldr_iface *ifc, struct mldr_event *ev, struct mldr_status *st, int event);
int drive_generic_drivespeed_get(struct mldr_status *h, int slot, int *speed);
int AtapiCtrlOpInquiry(struct atapi_device *dev, int *fd, struct mldr_driveinfo *info, unsigned *err);
int mldr_cb_notify(struct mldr_iface *ifc, int event, void *data);

#endif
