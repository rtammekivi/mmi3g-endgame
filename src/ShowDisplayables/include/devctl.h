#ifndef __DEVCTL_H_INCLUDED
#define __DEVCTL_H_INCLUDED

#define _DCMD_MISC 0x05
#define DEVDIR_TO 0x80000000
#define DEVDIR_TOFROM 0xc0000000
#define __DIOT(class, cmd, data) ((sizeof(data) << 16) + ((class) << 8) + (cmd) + DEVDIR_TO)
#define __DIOTF(class, cmd, data) ((sizeof(data) << 16) + ((class) << 8) + (cmd) + DEVDIR_TOFROM)

int devctl(int fd, int dcmd, void *dev_data_ptr, unsigned int nbytes, int *dev_info_ptr);

#endif
