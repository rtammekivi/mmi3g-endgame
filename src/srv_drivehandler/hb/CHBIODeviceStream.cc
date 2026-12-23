/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
extern const char ioDeviceStreamFile[] __asm__("s_08076f84");

class CHBIODevice {
public:
    int isOpen() __asm__("FUN_0805963c");
    int read(void *data, int size, int timeout) __asm__("FUN_08056a14");
    int write(const void *data, int size, int timeout) __asm__("FUN_08056b04");
};

class CHBIODeviceStream {
public:
    int read(void *data, int size) __asm__("FUN_080537f0");
    int write(const void *data, int size) __asm__("FUN_08053898");

private:
    int m_0[2];
    CHBIODevice *m_device;
    int m_readTimeout;
    int m_writeTimeout;
};

int CHBIODeviceStream::read(void *data, int size)
{
    int missing = data == 0;
    if ((data == 0 && size != 0) != 0)
        hbAssertFailed(64, ioDeviceStreamFile);
    int count = 0;
    if (m_device->isOpen() && missing <= 0) {
        count = m_device->read(data, size, m_readTimeout);
        if (count < 0)
            count = 0;
    }
    return count;
}

int CHBIODeviceStream::write(const void *data, int size)
{
    int missing = data == 0;
    if ((data == 0 && size != 0) != 0)
        hbAssertFailed(102, ioDeviceStreamFile);
    int count = 0;
    if (m_device->isOpen() && missing <= 0) {
        count = m_device->write(data, size, m_writeTimeout);
        if (count < 0)
            count = 0;
    }
    return count;
}
