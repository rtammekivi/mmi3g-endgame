/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

int lockStatus(char *lock) __asm__("FUN_086fb6d4");
extern char saLock __asm__("d_09cf5e04");

class CSPHStream {
public:
    void get(long long &value) __asm__("FUN_09052ae4");
    void get(float &value) __asm__("FUN_09052b94");

private:
    long long readInt64() __asm__("FUN_086ffaec");
    float readFloat() __asm__("FUN_086ffc50");
};

void CSPHStream::get(long long &value)
{
    value = readInt64();
    if (lockStatus(&saLock) != -1)
        return;
}

void CSPHStream::get(float &value)
{
    value = readFloat();
    if (lockStatus(&saLock) != -1)
        return;
}
