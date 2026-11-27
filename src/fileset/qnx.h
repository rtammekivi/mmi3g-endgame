#ifndef QNX_H
#define QNX_H

typedef unsigned int size_t;
typedef int ssize_t;
typedef long off_t;
typedef long long off64_t;
typedef long time_t;
typedef unsigned long ino_t;
typedef unsigned int dev_t;
typedef int uid_t;
typedef int gid_t;
typedef unsigned int mode_t;
typedef unsigned int nlink_t;
typedef unsigned long long paddr64_t;
typedef unsigned int paddr_t;

typedef struct _Filet {
    char _opaque[80];
} FILE;

struct stat {
    ino_t st_ino;
    ino_t st_ino_hi;
    off_t st_size;
    off_t st_size_hi;
    dev_t st_dev;
    dev_t st_rdev;
    uid_t st_uid;
    gid_t st_gid;
    time_t st_mtime;
    time_t st_atime;
    time_t st_ctime;
    mode_t st_mode;
    nlink_t st_nlink;
    int st_blocksize;
    int st_nblocks;
    int st_blksize;
    int st_blocks;
    int st_blocks_hi;
};

struct utimbuf {
    time_t actime;
    time_t modtime;
};

struct dirent {
    ino_t d_ino;
    ino_t d_ino_hi;
    off_t d_offset;
    off_t d_offset_hi;
    short d_reclen;
    short d_namelen;
    char d_name[1];
};

typedef struct _dir DIR;

struct fs_directio {
    off64_t offset;
    int nbytes;
    int flags;
    paddr_t paddr;
    unsigned reserved;
};

struct fs_paddr_vec {
    paddr64_t paddr;
    unsigned reserved;
    unsigned nbytes;
    unsigned spare[2];
};

#define FS_PADDR_NVEC 16

struct fs_paddrs {
    off64_t offset;
    int mode;
    int spare;
    struct fs_paddr_vec vec[FS_PADDR_NVEC];
};

#define NULL ((void *)0)

#define O_RDONLY 0x0000
#define O_WRONLY 0x0001
#define O_RDWR 0x0002
#define O_CREAT 0x0100
#define O_TRUNC 0x0200

#define S_IFMT 0xf000
#define S_IFDIR 0x4000
#define S_ISDIR(m) (((m) & S_IFMT) == S_IFDIR)

#define ENOENT 2
#define EIO 5
#define EINVAL 22
#define ENFILE 23

#define DIRECTIO_READ 1
#define DIRECTIO_WRITE 2

#define DCMD_FSYS_PADDRS 0xc1900f04
#define DCMD_FSYS_PREALLOC 0x80080f05
#define DCMD_FSYS_PREGROW_FILE 0x8008020e
#define DCMD_FSYS_DIRECT_IO 0x8018020f

extern int *__get_errno_ptr(void) __attribute__((__const__));
#define errno (*__get_errno_ptr())

extern FILE _Stderr;
#define stderr (&_Stderr)

extern const short *_Tolotab;
#define tolower(c) (_Tolotab[c])

extern char *optarg;
extern int optind;

extern unsigned __stackavail(void);
#define alloca(size) (__stackavail() > (size) ? __builtin_alloca(size) : 0)

extern int printf(const char *format, ...);
extern int fprintf(FILE *stream, const char *format, ...);
extern int sprintf(char *s, const char *format, ...);
extern void *calloc(size_t nmemb, size_t size);
extern void *memset(void *s, int c, size_t n);
extern char *strcpy(char *dst, const char *src);
extern int strcmp(const char *s1, const char *s2);
extern char *strchr(const char *s, int c);
extern char *strerror(int errnum);
extern void exit(int status) __attribute__((__noreturn__));
extern int getopt(int argc, char *const argv[], const char *optstring);
extern int fnmatch(const char *pattern, const char *string, int flags);
extern int open(const char *path, int oflag, ...);
extern int close(int fd);
extern ssize_t read(int fd, void *buf, size_t nbytes);
extern ssize_t write(int fd, const void *buf, size_t nbytes);
extern int fsync(int fd);
extern int ftruncate64(int fd, off64_t length);
extern int unlink(const char *path);
extern int mkdir(const char *path, mode_t mode);
extern int stat(const char *path, struct stat *buf);
extern int fstat(int fd, struct stat *buf);
extern int utime(const char *path, const struct utimbuf *times);
extern DIR *opendir(const char *dirname);
extern struct dirent *readdir(DIR *dirp);
extern int devctl(int fd, int dcmd, void *data, size_t nbytes, int *info);

#endif
