#ifndef CIODEVICE_H
#define CIODEVICE_H

#pragma interface

enum { INFINITE_TIMEOUT = -1 };

class CIODevice {
public:
    CIODevice();
    ~CIODevice();
    int open(const char *path, int flags) __asm__("FUN_0807ff70");
    bool close() __asm__("FUN_0808001c");
    int read(void *data, int size, int timeout) __asm__("FUN_0808008c");
    int write(const void *data, int size, int timeout) __asm__("FUN_0808017c");
    bool devctl(int command, void *data, int size, int *info, int timeout) __asm__("FUN_0808028c");
    bool isOpen() __asm__("FUN_08082e38");

private:
    enum Status { STATUS_OK, STATUS_TIMEOUT, STATUS_2, STATUS_ERROR };

    int m_status;
    int m_descriptor;
    int m_localDevice;
};

bool hbLocalClose(int *device) __asm__("FUN_08082b24");
int hbLocalRead(int *device, void *data, int size, int timeout) __asm__("FUN_08082ab4");
int hbLocalWrite(int *device, const void *data, int size, int timeout) __asm__("FUN_08082a44");
bool hbLocalDevctl(int *device, int command, void *data, int size, int *info, int timeout) __asm__("FUN_080829c8");
bool hbLocalIsOpen(int *device) __asm__("FUN_08082b7c");

#endif
