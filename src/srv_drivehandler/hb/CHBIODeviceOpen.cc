/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
const char *hbDevicePath(const char *path) __asm__("FUN_080595fc");
int openFile(const char *path, int flags, ...) __asm__("FUN_08043574");
int hbLastError() __asm__("FUN_08058394");
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

extern const char deviceFile[] __asm__("s_080775bc");
extern const int openFlags[] __asm__("d_080775ac");

class CHBDeviceConnection {
public:
    int open(const char *path, int mode) __asm__("FUN_080593d8");

    int m_connection;
};

class CHBIODevice {
public:
    int open(const char *path, int mode) __asm__("FUN_080568f8");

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
