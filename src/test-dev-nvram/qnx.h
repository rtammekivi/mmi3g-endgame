#ifndef QNX_H
#define QNX_H

#define NULL ((void *)0)

typedef unsigned int size_t;
typedef int off_t;
typedef unsigned short _Uint16t;
typedef unsigned long long _Uint64t;

typedef struct {
    int _opaque[20];
} FILE;
extern FILE _Stderr;
#define stderr (&_Stderr)

extern int *__get_errno_ptr(void) __attribute__((__const__));
#define errno (*__get_errno_ptr())

extern char *__progname;
extern char *optarg;

#define O_RDONLY 0
#define O_RDWR 2

#define PROT_READ 0x100
#define PROT_WRITE 0x200
#define PROT_NOCACHE 0x800
#define MAP_SHARED 0x1
#define MAP_PHYS 0x10000
#define MAP_FAILED ((void *)-1)
#define NOFD (-1)

#define _NTO_TCTL_IO 1

struct stat {
    int st_ino;
    int st_ino_hi;
    off_t st_size;
    off_t st_size_hi;
    int st_rest[14];
};

struct dirent {
    int d_ino;
    int d_ino_hi;
    off_t d_offset;
    off_t d_offset_hi;
    short d_reclen;
    short d_namelen;
    char d_name[1];
};

typedef struct _dir DIR;

typedef struct {
    _Uint16t entry_off;
    _Uint16t entry_size;
} syspage_entry_info;

struct syspage_entry {
    _Uint16t size;
    _Uint16t total_size;
    _Uint16t type;
    _Uint16t num_cpu;
    syspage_entry_info system_private;
    syspage_entry_info asinfo;
    syspage_entry_info meminfo;
    syspage_entry_info hwinfo;
    syspage_entry_info cpuinfo;
    syspage_entry_info cacheattr;
    syspage_entry_info qtime;
    syspage_entry_info callout;
    syspage_entry_info callin;
    syspage_entry_info typed_strings;
    syspage_entry_info strings;
};

struct asinfo_entry {
    _Uint64t start;
    _Uint64t end;
    _Uint16t owner;
    _Uint16t name;
    _Uint16t attr;
    _Uint16t priority;
    int (*alloc_checker)(void);
    unsigned int spare;
};

struct strings_entry {
    char data[4];
};

extern struct syspage_entry *_syspage_ptr;
#define _SYSPAGE_ENTRY(base, field) ((void *)((char *)(base) + (base)->field.entry_off))
#define SYSPAGE_ENTRY(field) ((struct field##_entry *)_SYSPAGE_ENTRY(_syspage_ptr, field))

int printf(const char *format, ...);
int fprintf(FILE *fp, const char *format, ...);
int sprintf(char *s, const char *format, ...);
int snprintf(char *s, size_t n, const char *format, ...);
void perror(const char *s);
char *strerror(int errnum);
size_t strlen(const char *s);
char *strcpy(char *d, const char *s);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, size_t n);
void *memset(void *s, int c, size_t n);
void *malloc(size_t size);
void exit(int status);
int open(const char *path, int oflag, ...);
int close(int fd);
int shm_open(const char *name, int oflag, int mode);
void *mmap(void *addr, size_t len, int prot, int flags, int fd, off_t off);
int devctl(int fd, int dcmd, void *data, size_t nbytes, int *info);
int stat(const char *path, struct stat *buf);
DIR *opendir(const char *name);
struct dirent *readdir(DIR *dir);
int closedir(DIR *dir);
int getopt(int argc, char *const argv[], const char *optstring);
int ThreadCtl(int cmd, void *data);

#endif
