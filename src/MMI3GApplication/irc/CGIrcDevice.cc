/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fcheck-new -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN11CGIrcDeviceC1EPKc=0x09029620 _ZN11CGIrcDeviceD1Ev=0x09028914 _ZN18CGIrcStatusMessageC1Ev=0x09028948 */
#include "CGIrcFileIOStream.h"

struct IrcMessage {
    unsigned short length;
    unsigned short status;
    unsigned char version;
    unsigned char pad;
    unsigned short id;
};

struct IrcTriggerMessage {
    unsigned short length;
    unsigned short status;
    unsigned char version;
    unsigned char pad[7];
    int triggers[511];
};

struct timeval {
    int tv_sec;
    int tv_usec;
};

struct fd_set {
    unsigned bits[8];
};

extern "C" {
void *memset(void *dst, int c, unsigned n) __asm__("FUN_0804b7cc");
void *memcpy(void *dst, const void *src, unsigned n) __asm__("FUN_08049910");
int open(const char *path, int flags, ...) __asm__("FUN_0804cc5c");
int close(int fd) __asm__("FUN_0804d12c");
int read(int fd, void *data, unsigned size) __asm__("FUN_0804af98");
int write(int fd, const void *data, unsigned size) __asm__("FUN_0804a72c");
int select(int count, fd_set *read, fd_set *write, fd_set *except, timeval *timeout) __asm__("FUN_08049f30");
int *__get_errno_ptr(void) __asm__("FUN_0804acc0");
}

#define errno (*__get_errno_ptr())
#define FD_ZERO(set) memset(set, 0, sizeof(*(set)))
#define FD_SET(fd, set) ((set)->bits[(unsigned)(fd) / 32] |= 1 << ((fd) & 31))

enum { EINTR = 4 };

extern const char ircDeviceName[] __asm__("s_0997c0e4");

class CGIrcStatusMessage : public CGIrcMessage {
public:
    CGIrcStatusMessage();
    virtual ~CGIrcStatusMessage();
    virtual int send(IIrcOutput *output);
};

int ircRequestExport() __asm__("FUN_090287f8");
int ircWaitExport(int fd) __asm__("FUN_09028860");
void ircSendStatus(unsigned short status) __asm__("FUN_0902896c");
void applyTriggers(const int *triggers) __asm__("FUN_090289fc");

int ircRequestExport()
{
    IrcMessage message;
    int fd = open(ircDeviceName, 2, 0);
    if (fd == -1)
        return -2;
    message.status = 0;
    message.version = 9;
    message.length = 6;
    message.id = 0;
    if (write(fd, &message, sizeof(message)) != sizeof(message)) {
        close(fd);
        return -1;
    }
    return fd;
}

int ircWaitExport(int fd)
{
    IrcMessage reply;
    fd_set ready;
    timeval timeout;
    int result = -1;

    if (fd > 0) {
        FD_ZERO(&ready);
        FD_SET(fd, &ready);
        timeout.tv_sec = 10;
        timeout.tv_usec = 0;
        int count = select(fd + 1, &ready, 0, 0, &timeout);
        if (count == -1) {
            result = -2;
        } else if (count == 0) {
            result = -3;
        } else if (read(fd, &reply, sizeof(reply)) != sizeof(reply)) {
            result = -5;
        } else if (reply.version == 10 && reply.id == 0) {
            result = 0;
        } else {
            result = -4;
        }
    }
    close(fd);
    return result;
}

void ircSendStatus(unsigned short status)
{
    CGIrcDevice device(ircDeviceName);
    CGIrcStatusMessage *message = new CGIrcStatusMessage;
    if (message) {
        message->setValue(1283, status);
        if (device.open()) {
            device.request(*message);
            device.close();
        }
        delete message;
    }
}

void applyTriggers(const int *triggers)
{
    IrcTriggerMessage message;
    int fd = open(ircDeviceName, 1, 0);
    if (fd != -1) {
        unsigned attempts;
        int error;
        int again;
        memcpy(message.triggers, triggers, 256);
        message.length = 266;
        message.version = 11;
        message.status = 0;
        attempts = 0;
        do {
            error = 0;
            if (write(fd, &message, 268) < 0) {
                attempts++;
                error = errno;
            }
            again = error == EINTR && attempts < 10;
        } while (again);
        close(fd);
    }
}
