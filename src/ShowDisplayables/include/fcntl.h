#ifndef _FCNTL_H_INCLUDED
#define _FCNTL_H_INCLUDED

#define O_RDWR 2
#define O_REALIDS 0x2000

int open(const char *path, int oflag, ...);
int close(int fd);

#endif
