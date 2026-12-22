#ifndef TOOL_AUTH_H
#define TOOL_AUTH_H

#define TOOL_MEDIA_ID_SIZE 0x100

enum tool_media_type {
    TOOL_MEDIA_SD = 1,
    TOOL_MEDIA_DVD = 2
};

typedef struct tool_media_id {
    char present;
    char loaded;
    char type;
    char data[TOOL_MEDIA_ID_SIZE];
} tool_media_id_t;

int tool_auth_dvd_has_bca(int fd) __asm__("FUN_0805f060");
int tool_auth_dvd_read_bca(int fd, void *data, int size, int *length) __asm__("FUN_0805f0e0");
int tool_auth_dvd(const char *path, int fd, tool_media_id_t *id) __asm__("FUN_0805f1e0");
int tool_auth_sd(const char *path, int fd, tool_media_id_t *id) __asm__("FUN_0805f4c0");

int tool_cam_scsi_command(int fd, const void *cdb, int cdb_len, int in, void *data, unsigned int size, void *sense,
                          int sense_len) __asm__("FUN_0805f620");

#endif
