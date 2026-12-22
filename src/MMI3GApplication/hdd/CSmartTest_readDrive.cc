/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: open=0x0804cc5c rand=0x0804ae9c read=0x0804af98 close=0x0804d12c lseek64=0x0804cc24 __udivdi3_i4=0x0804c428 */
extern "C" {
int open(const char *path, int flags, ...);
int rand(void);
int read(int file, void *data, unsigned size);
int close(int file);
long long lseek64(int file, long long offset, int whence);
}

enum { DRIVE_READABLE = 0, DRIVE_BUSY = 1 };
enum { STATUS_PASSED = 0, STATUS_FAILED = 1 };
enum { OPEN_NONBLOCKING = 128, SECTOR_SHIFT = 2 };

class CSmartTest {
public:
    void readDrive() __asm__("FUN_085e4b24");

private:
    int m_file;
    long long m_position;
    char m_buffer[4];
    int m_state;
    int m_status;
};

extern const char sDrive[] __asm__("s_095948d0");
extern unsigned long long testedSize __asm__("d_09a38388");

void CSmartTest::readDrive()
{
    if ((m_file = open(sDrive, OPEN_NONBLOCKING)) < 0) {
        m_status = STATUS_FAILED;
        return;
    }
    m_position = rand();
    m_position <<= 15;
    m_position += rand();
    m_position <<= 2;
    m_position %= testedSize;
    if (lseek64(m_file, m_position, 0) == -1) {
        m_status = STATUS_FAILED;
        return;
    }
    if (read(m_file, m_buffer, 1) == 1) {
        m_state = DRIVE_READABLE;
        close(m_file);
    } else {
        m_state = DRIVE_BUSY;
    }
}
