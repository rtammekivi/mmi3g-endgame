#ifndef HGSDATA_H
#define HGSDATA_H

extern void free(void *p);
extern void *malloc(unsigned n);
extern void *memset(void *p, int c, unsigned n);
extern unsigned strlen(const char *s);
extern char *strcpy(char *d, const char *s);
extern void *pthread_getspecific(int key);
extern int pthread_setspecific(int key, const void *value);
extern int pthread_key_create(int *key, void (*dtor)(void *));
extern int pthread_mutex_lock(void *m);
extern int pthread_mutex_unlock(void *m);
extern int open(const char *path, int flags, ...);
extern int close(int fd);
extern int devctl(int fd, int cmd, void *msg, unsigned n, int *info);
extern int *__get_errno_ptr(void);

extern int hgsKey;
extern int hgsInit;
extern char hgsMutex[];
extern const char hgsPath[];
extern int hgsDevFd;
extern const char hgsDevPath[];

extern void hgsFree(void *p);
extern int hgsOpen(const char *path);
extern int hgsClose(int fd);
extern int hgsSend(int fd, int cmd, void *msg, int n);
extern int hgsConnect(void);
extern int hgsDisconnect(void);

#endif
