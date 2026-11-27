#ifndef QNX_H
#define QNX_H

typedef unsigned int size_t;
typedef int off_t;
typedef long long off64_t;
typedef unsigned long long uint64_t;
typedef int pid_t;
typedef int pthread_key_t;

typedef struct {
    int count;
    unsigned owner;
} pthread_mutex_t;

typedef struct _dir DIR;

struct dirent {
    uint64_t d_ino;
    uint64_t d_offset;
    short d_reclen;
    short d_namelen;
    char d_name[1];
};

struct _thread_local_storage {
    void (*exitfunc)(void *);
    void *arg;
    int *errptr;
    int errval;
    unsigned flags;
    int pid;
    int tid;
    unsigned owner;
};

struct _io_msg {
    unsigned short type;
    unsigned short combine_len;
    unsigned short mgrid;
    unsigned short subtype;
};

#define NULL ((void *)0)
#define EOK 0
#define NAME_MAX 255
#define PATH_MAX 1024

#define O_RDONLY 0
#define O_RDWR 2
#define SEEK_SET 0
#define SEEK_END 2

#define PROT_READ 0x100
#define PROT_WRITE 0x200
#define PROT_NOCACHE 0x800
#define MAP_SHARED 1
#define MAP_FAILED ((void *)-1)
#define NOFD (-1)

#define _IO_MSG 0x113
#define _IOMGR_DISPLAY 21
#define _NTO_TCTL_IO 1

void *malloc(size_t);
void *calloc(size_t, size_t);
void free(void *);
void *memcpy(void *, const void *, size_t);
void *memset(void *, int, size_t);
size_t strlen(const char *);
char *strchr(const char *, int);
char *strdup(const char *);
int sprintf(char *, const char *, ...);
int open(const char *, int, ...);
int close(int);
off_t lseek(int, off_t, int);
int shm_open(const char *, int, int);
void *mmap(void *, size_t, int, int, int, off_t);
int munmap(void *, size_t);
int mem_offset64(const void *, int, size_t, off64_t *, size_t *);
pid_t getpid(void);
DIR *opendir(const char *);
int readdir_r(DIR *, struct dirent *, struct dirent **);
int closedir(DIR *);
void *dlopen(const char *, int);
void *dlsym(void *, const char *);
int dlclose(void *);
int pthread_key_create(pthread_key_t *, void (*)(void *));
int pthread_key_delete(pthread_key_t);
void *pthread_getspecific(pthread_key_t);
int pthread_setspecific(pthread_key_t, const void *);
int pthread_mutex_init(pthread_mutex_t *, const void *);
int pthread_mutex_destroy(pthread_mutex_t *);
int pthread_mutex_lock(pthread_mutex_t *);
int pthread_mutex_unlock(pthread_mutex_t *);
int ThreadCtl(int, void *);
int MsgSend_r(int, const void *, int, void *, int);
struct _thread_local_storage *__tls(void) __attribute__((__const__));
unsigned __stackavail(void);

#define alloca(n) (__stackavail() > (n) ? __builtin_alloca(n) : 0)

#endif
