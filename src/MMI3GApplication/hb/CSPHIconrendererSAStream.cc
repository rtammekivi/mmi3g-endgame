/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const char sourceFile[] __asm__("s_09985e18");

struct IconRenderingInformation {
    int m_iconId;
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

class CSPHIconrendererSAStream {
public:
    void put(const IconRenderingInformation &value) __asm__("FUN_09051944");

private:
    void writeInt32(int value) __asm__("FUN_0870018c");
};

void CSPHIconrendererSAStream::put(const IconRenderingInformation &value)
{
    if (!this)
        hbAssertFailed(376, sourceFile);
    writeInt32(value.m_iconId);
    if (lockStatus(&saLock) != -1)
        return;
    writeInt32(value.m_left);
    if (lockStatus(&saLock) != -1)
        return;
    writeInt32(value.m_top);
    if (lockStatus(&saLock) != -1)
        return;
    writeInt32(value.m_right);
    if (lockStatus(&saLock) != -1)
        return;
    writeInt32(value.m_bottom);
    if (lockStatus(&saLock) != -1)
        return;
}
