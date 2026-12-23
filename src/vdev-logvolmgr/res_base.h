#ifndef RES_BASE_H
#define RES_BASE_H

#include <pthread.h>
#include "res_callback.h"
#include "tool_auth.h"

#define RES_FILEDB_MAX 0x100
#define RES_PACKAGE_MAX 0x40
#define RES_DIGEST_MAX 10

#define RES_MAGIC_FILEDB 0x16369412
#define RES_MAGIC_FILEDEF 0x61b4c2a5
#define RES_MAGIC_PACKAGE 0xab0ba521
#define RES_MAGIC_STORAGEDEV 0x4c35d2b7

enum res_flags {
    RES_FLAG_READONLY = 1,
    RES_FLAG_CREATE = 2,
    RES_FLAG_NODB = 4,
    RES_FLAG_SYMLINK = 8
};

typedef struct res_info {
    unsigned long long size;
    unsigned long long space;
    int state;
    int type;
    char mounted;
    char version[0x10];
    char kind[0x10];
    char name[0x30];
    char owner[0x30];
    char path[0xff];
    char device[0x100];
    int flags;
    int checks;
    char authentic;
    int reserved;
} res_info_t;

typedef struct res_base {
    res_object_t obj;
    int reserved;
    res_info_t info;
    res_callbacks_t callbacks;
    res_object_t *owner;
} res_base_t;

typedef struct res_child_args {
    const char *path;
    res_object_t *owner;
} res_child_args_t;

typedef struct res_storagedev_args {
    const char *device;
    const char *path;
    int flags;
} res_storagedev_args_t;

typedef struct res_config_nfm {
    char type[0xff];
    char name[0xff];
    char version[0xff];
    char format[0xff];
    char pkgpath[0xff];
    char userflags[0xff];
    int lines;
} res_config_nfm_t;

typedef struct res_storagedev {
    res_base_t base;
    res_storagedev_args_t args;
    int retries;
    res_config_nfm_t config;
    int writers;
    pthread_mutex_t mutex;
    unsigned char digest[0x10];
    int locks;
    tool_media_id_t media;
} res_storagedev_t;

typedef struct res_filedb {
    res_base_t base;
    int retries;
    res_object_t *objects[RES_FILEDB_MAX];
    int locks;
    pthread_mutex_t mutex;
    char owner_name[0x104];
} res_filedb_t;

typedef struct res_filedef_config {
    char name[0xff];
    char type[0xff];
    char description[0xff];
    char target[0xff];
    char reserved[0xff];
    char check[0x105];
    unsigned long long size;
    char version[0x100];
    char digest_type;
    long digest_blocks;
    int ndigests;
    char *digests[RES_DIGEST_MAX];
    char reserved1[0x34];
    char authentication[0x21];
    unsigned char md5[0x13];
    unsigned int auth_size;
    int lines;
    int in_file;
    int error;
    int crc_expected;
    int crc;
    char has_crc;
} res_filedef_config_t;

typedef struct res_filedef {
    res_base_t base;
    char path[0x400];
    char target_path[0x401];
    char dbc_path[0x401];
    char reserved3[0x412];
    int check_level;
    int refs;
    res_filedef_config_t config;
    pthread_mutex_t mutex;
    int links;
    int locks;
    char *area[4];
    int area_count;
    char dbc_running;
    int dbc_pid;
    int area_flags;
} res_filedef_t;

typedef struct res_package_config {
    char version[0xff];
    char customer[0xff];
    char market[0xff];
    char type[0x20];
    char description[0xff];
    char name[0xff];
    char project[0xff];
    char filedefs[RES_PACKAGE_MAX][0x30];
    int filedef_crcs[RES_PACKAGE_MAX];
    char has_filedef_crc[RES_PACKAGE_MAX];
    char userflags[0xff];
    char set_type[0xf];
    int current_disk;
    int overall_disks;
    unsigned char md5[0x11];
    char next_package[0xff];
    int in_set;
    int nfiledefs;
    int lines;
    int error;
    int scrambled;
    int crc_expected;
    int crc;
    char has_crc;
} res_package_config_t;

typedef struct res_package_set {
    int overall_disks;
    char next_package[0xff];
    char type[0xf];
    int current_disk;
} res_package_set_t;

typedef struct res_package {
    res_base_t base;
    res_object_t *filedefs[RES_PACKAGE_MAX];
    unsigned char digest[0x11];
    char path[0x400];
    char signature[0x403];
    res_package_config_t config;
    pthread_mutex_t mutex;
    int locks;
    char reserved[0x400];
    int activations;
    int reserved1;
} res_package_t;

typedef struct res_package_filedefs {
    int max;
    int count;
    struct {
        const char *name;
        res_object_t *obj;
    } entries[1];
} res_package_filedefs_t;

typedef int (*res_create_t)(int cmd, int flags, res_cb_create_t *arg);
typedef int (*res_event_t)(int cmd, int flags, res_cb_change_t *arg);

#endif
