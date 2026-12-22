/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
const char *hbDevicePath(const char *path) __asm__("FUN_08082df8");
int openFile(const char *path, int flags, ...) __asm__("FUN_0804cc5c");
int hbLastError() __asm__("FUN_08081b5c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char deviceFile[] __asm__("s_093d5eac");
extern const int openFlags[] __asm__("d_093d5e9c");

class CHBDeviceConnection {
public:
    int open(const char *path, int mode) __asm__("FUN_08082bd4");

    int m_connection;
};

class CHBIODevice {
public:
    int open(const char *path, int mode) __asm__("FUN_0807ff70");

private:
    int m_error;
    int m_file;
    CHBDeviceConnection m_connection;
};

int CHBIODevice::open(const char *path, int mode)
{
    const char *name = hbDevicePath(path);
    if (m_file != -1) {
        m_error = 3;
    } else if (name) {
        m_error = m_connection.open(name, mode) ? 0 : 3;
        if (m_connection.m_connection == -1) {
            m_error = 0;
            int error;
            do {
                m_file = openFile(name, openFlags[mode]);
                error = m_file < 0 ? hbLastError() : 0;
            } while (error == 4);
            if (error)
                m_error = 3;
        }
    } else {
        hbAssertFailed(78, deviceFile);
        m_error = 3;
    }
    return m_error == 0;
}
