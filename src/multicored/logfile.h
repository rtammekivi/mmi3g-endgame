#ifndef LOGFILE_H
#define LOGFILE_H

typedef struct log_block {
    int size;
    int data_size;
    int used;
    int reserved;
    char *data;
} log_block_t;

typedef struct logfile {
    char path[0x100];
    char dir[0x100];
    int fd;
    int index_fd;
    int toggle_fd;
    char stamp[16];
    char f21c;
    char f21d;
    char f21e;
    char sync[5];
    unsigned int offset;
    unsigned int size;
    unsigned int max_size;
    unsigned int file_size;
    int f234;
    int block_size;
    int block_no;
    unsigned int last_block;
    unsigned int last_offset;
    int f248;
    int toggle_no;
    int stamp_no;
    unsigned int stamp_time;
    unsigned int flags;
    log_block_t *block;
} logfile_t;

int log_block_reset(log_block_t *block) __asm__("FUN_08048060");
unsigned int log_block_number(log_block_t *block, unsigned int number) __asm__("FUN_08048080");
log_block_t *log_block_create(int size) __asm__("FUN_080480c0");
int log_index_open(logfile_t *log) __asm__("FUN_08048160");
int log_index_write(logfile_t *log) __asm__("FUN_080483e0");
unsigned long long log_disk_free(int fd) __asm__("FUN_08048660");
char *log_set_path(logfile_t *log, const char *path) __asm__("FUN_080487c0");
logfile_t *log_init(logfile_t *log, int conns) __asm__("FUN_08048880");
int log_close(logfile_t *log) __asm__("FUN_08048960");
int log_open(logfile_t *log, const char *path, unsigned int size) __asm__("FUN_08049e60");
int log_put_timestamp(logfile_t *log) __asm__("FUN_080489c0");
void log_start(logfile_t *log) __asm__("FUN_08048b00");
int log_put_toggle_num(logfile_t *log) __asm__("FUN_08048bc0");
int log_find_escape(const char *data, int size) __asm__("FUN_080492a0");
int log_write_block(logfile_t *log) __asm__("FUN_08049300");
int log_write(logfile_t *log, int id, const char *data, int size) __asm__("FUN_08049660");
unsigned int log_get_block_no(logfile_t *log, int offset) __asm__("FUN_08049900");

#endif
