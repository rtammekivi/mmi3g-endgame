#ifndef CIODEVICE_H
#define CIODEVICE_H

#pragma interface

enum { INFINITE_TIMEOUT = -1 };

class CIODevice {
public:
    CIODevice();
    ~CIODevice();
    int open(const char *path, int flags) __asm__("FUN_080568f8");
    bool close() __asm__("FUN_080569a4");
    int read(void *data, int size, int timeout) __asm__("FUN_08056a14");
    int write(const void *data, int size, int timeout) __asm__("FUN_08056b04");
    bool devctl(int command, void *data, int size, int *info, int timeout) __asm__("FUN_08056c14");
    bool isOpen() __asm__("FUN_0805963c");

private:
    enum Status { STATUS_OK, STATUS_TIMEOUT, STATUS_2, STATUS_ERROR };

    int m_status;
    int m_descriptor;
    int m_localDevice;
};

bool hbLocalClose(int *device) __asm__("FUN_08059328");
int hbLocalRead(int *device, void *data, int size, int timeout) __asm__("FUN_080592b8");
int hbLocalWrite(int *device, const void *data, int size, int timeout) __asm__("FUN_08059248");
bool hbLocalDevctl(int *device, int command, void *data, int size, int *info, int timeout) __asm__("FUN_080591cc");
bool hbLocalIsOpen(int *device) __asm__("FUN_08059380");

#endif
