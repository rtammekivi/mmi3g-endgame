#ifndef _ERRNO_H_INCLUDED
#define _ERRNO_H_INCLUDED

#define EOK 0
#define EINTR 4
#define ENOSYS 89
#define ETIMEDOUT 260

int *__get_errno_ptr(void) __attribute__((__const__));
#define errno (*__get_errno_ptr())

#endif
