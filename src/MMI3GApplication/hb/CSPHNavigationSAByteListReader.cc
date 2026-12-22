/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8ByteListC1Ei=0x081b5dbc _ZN8ByteListD1Ev=0x0808588c */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const char sourceFile[] __asm__("s_099b22c8");

class ByteList {
public:
    ByteList(int capacity);
    ~ByteList();
    ByteList &operator=(const ByteList &list) __asm__("FUN_08086194");
    void append(const char &value) __asm__("FUN_08066ae0");

private:
    int m_0[4];
};

class CSPHNavigationSAStream {
public:
    void get(ByteList &list) __asm__("FUN_090e4580");

private:
    int readInt32() __asm__("FUN_086ffbb4");
    unsigned char readByte() __asm__("FUN_086ffc0c");
};

void CSPHNavigationSAStream::get(ByteList &list)
{
    if (!this)
        hbAssertFailed(2857, sourceFile);
    int count = readInt32();
    if (lockStatus(&saLock) != -1)
        return;
    ByteList bytes(count);
    for (int i = 0; i < count; ++i) {
        unsigned char value = readByte();
        if (lockStatus(&saLock) != -1)
            return;
        bytes.append(value);
    }
    list = bytes;
}
