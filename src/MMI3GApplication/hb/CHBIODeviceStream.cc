/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char ioDeviceStreamFile[] __asm__("s_093d5874");

class CHBIODevice {
public:
    int isOpen() __asm__("FUN_08082e38");
    int read(void *data, int size, int timeout) __asm__("FUN_0808008c");
    int write(const void *data, int size, int timeout) __asm__("FUN_0808017c");
};

class CHBIODeviceStream {
public:
    int read(void *data, int size) __asm__("FUN_0807ca18");
    int write(const void *data, int size) __asm__("FUN_0807cac0");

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
