/* cflags: -gcc=3.4 -O0 -fPIC */
/* asmtree-syms: .rodata=0x09a26b04 sprintf=0x0804bf58 open=0x0804cc5c close=0x0804d12c devctl=0x0804acdc read=0x0804af98 write=0x0804a72c select=0x08049f30 memset=0x0804b7cc ionotify=0x0804b954 ipcSwitchOn=0x093bcfc0 ipcSwitchOff=0x093bd064 ipcOpen=0x093bd108 ipcClose=0x093bd140 ipcRead=0x093bd184 ipcReadTimeout=0x093bd1cc ipcWrite=0x093bd30c ipcNotifyInput=0x093bd354 ipcSetState=0x093bd394 ipcState=0x093bd404 ipcReceived=0x093bd460 ipcSent=0x093bd4b8 ipcWaitException=0x093bd510 ipcNotifyException=0x093bd614 ipcOpenWatchdog=0x093bd654 ipcCloseWatchdog=0x093bd6ac ipcTrigger=0x093bd6f0 */
typedef __SIZE_TYPE__ size_t;

struct timeval {
    long tv_sec;
    long tv_usec;
};

struct fd_set {
    long bits[8];
};

struct sigevent;

int sprintf(char *to, const char *format, ...);
int open(const char *path, int flags, ...);
int close(int file);
int devctl(int file, int command, void *data, size_t size, int *info);
int read(int file, void *to, size_t size);
int write(int file, const void *from, size_t size);
int select(int count, struct fd_set *input, struct fd_set *output, struct fd_set *exception, struct timeval *timeout);
void *memset(void *to, int value, size_t size);
int ionotify(int file, int action, int flags, const struct sigevent *event);

enum { SetBits = 32 };
enum { PollArm = 3, NotifyInput = 0x10000000, NotifyException = 0x40000000 };
enum { CommandOn = 0x503, CommandOff = 0x504, CommandState = 0x40010501, CommandSetState = 0x80010502 };
enum { CommandReceived = 0x40040505, CommandSent = 0x40040506 };
enum { AccessMode = 0x80 };

int ipcSwitchOn(const char *device)
{
    char path[50];
    int file;
    sprintf(path, "%s/onoff", device);
    file = open(path, 0);
    if (file == -1)
        return -1;
    if (devctl(file, CommandOn, 0, 0, 0))
        return -1;
    return close(file);
}

int ipcSwitchOff(const char *device)
{
    char path[50];
    int file;
    sprintf(path, "%s/onoff", device);
    file = open(path, 0);
    if (file == -1)
        return -1;
    if (devctl(file, CommandOff, 0, 0, 0))
        return -1;
    return close(file);
}

int ipcOpen(const char *device, int flags)
{
    return open(device, flags);
}

int ipcClose(int handle)
{
    if (handle != -1)
        return close(handle);
    return -1;
}

int ipcRead(int handle, void *data, unsigned char size)
{
    return read(handle, data, size);
}

int ipcReadTimeout(unsigned handle, unsigned milliseconds, void *data, unsigned char size)
{
    struct timeval timeout;
    struct fd_set input;
    int result;
    memset(&input, 0, sizeof(input));
    input.bits[handle / SetBits] |= 1L << handle % SetBits;
    timeout.tv_sec = milliseconds / 1000;
    timeout.tv_usec = (milliseconds - timeout.tv_sec * 1000) * 1000;
    result = select(handle + 1, &input, 0, 0, &timeout);
    switch (result) {
    case -1:
    case 0:
        break;
    default:
        if ((input.bits[handle / SetBits] & 1L << handle % SetBits) != 0)
            result = read(handle, data, size);
        break;
    }
    return result;
}

int ipcWrite(int handle, const void *data, unsigned char size)
{
    return write(handle, data, size);
}

int ipcNotifyInput(int handle, const struct sigevent *event)
{
    return ionotify(handle, PollArm, NotifyInput, event);
}

int ipcSetState(int handle, unsigned char state)
{
    unsigned char value = state;
    if (devctl(handle, CommandSetState, &value, sizeof(value), 0))
        return -1;
    return 0;
}

int ipcState(int handle)
{
    unsigned char value;
    int result = -1;
    devctl(handle, CommandState, &value, sizeof(value), 0);
    result = value;
    return result;
}

int ipcReceived(int handle)
{
    int value;
    int result = -1;
    devctl(handle, CommandReceived, &value, sizeof(value), 0);
    result = value;
    return result;
}

int ipcSent(int handle)
{
    int value;
    int result = -1;
    devctl(handle, CommandSent, &value, sizeof(value), 0);
    result = value;
    return result;
}

int ipcWaitException(unsigned handle, unsigned milliseconds)
{
    struct timeval timeout;
    struct fd_set exception;
    int result;
    memset(&exception, 0, sizeof(exception));
    exception.bits[handle / SetBits] |= 1L << handle % SetBits;
    if (milliseconds == 0) {
        result = select(handle + 1, 0, 0, &exception, 0);
    } else {
        timeout.tv_sec = milliseconds / 1000;
        timeout.tv_usec = (milliseconds - timeout.tv_sec * 1000) * 1000;
        result = select(handle + 1, 0, 0, &exception, &timeout);
    }
    return result;
}

int ipcNotifyException(int handle, const struct sigevent *event)
{
    return ionotify(handle, PollArm, NotifyException, event);
}

int ipcOpenWatchdog(const char *device, int flags)
{
    char path[50];
    sprintf(path, "%s/watchdog", device);
    return open(path, flags & AccessMode);
}

int ipcCloseWatchdog(int handle)
{
    if (handle != -1)
        return close(handle);
    return -1;
}

int ipcTrigger(int handle)
{
    return read(handle, 0, 0);
}
