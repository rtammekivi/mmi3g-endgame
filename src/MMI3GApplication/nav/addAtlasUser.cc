/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
class CGSpinLock {
public:
    void lock() __asm__("FUN_080b570c");
    void unlock() __asm__("FUN_080b5744");
};

extern CGSpinLock atlasUserLock __asm__("d_09a5a520");
extern int atlasUserCount __asm__("d_09a5a51c");
extern const char atlasModuleName[] __asm__("d_09816394");

void registerHeapModule(const char *name) __asm__("FUN_08cdf744");
void addAtlasUser() __asm__("FUN_08ca76a4");

void addAtlasUser()
{
    atlasUserLock.lock();
    if (!atlasUserCount)
        registerHeapModule(atlasModuleName);
    atlasUserCount++;
    atlasUserLock.unlock();
}
