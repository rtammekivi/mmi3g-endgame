#ifndef HGSDATA_H
#define HGSDATA_H

extern void free(void *p);
extern void *malloc(unsigned n);
extern void *memset(void *p, int c, unsigned n);
extern void *pthread_getspecific(int key);
extern int pthread_setspecific(int key, const void *value);
extern int pthread_key_create(int *key, void (*dtor)(void *));
extern int pthread_mutex_lock(void *m);
extern int pthread_mutex_unlock(void *m);
extern int open(const char *path, int flags, ...);
extern int close(int fd);
extern int devctl(int fd, int cmd, void *msg, unsigned n, int *info);
extern int *__get_errno_ptr(void);

extern int hgsKey __asm__("d_0004be24");

#endif
