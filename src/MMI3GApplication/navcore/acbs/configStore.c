/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: open=0x0804cc5c close=0x0804d12c read=0x0804af98 write=0x0804a72c mkdir=0x0804d110 __get_errno_ptr=0x0804acc0 */
enum { NameSize = 256, StoreFailed = -2, CreateFlags = 0x302, CreateMode = 0x180 };

extern const char g_nameFormat[] __asm__("s_09876fb4");
extern const char g_directory[] __asm__("s_09876fc0");
extern const char g_createFailed[] __asm__("s_09876fc8");
extern const char g_writeFailed[] __asm__("s_09876fec");
extern const char g_writtenPartly[] __asm__("s_09877014");
extern const char g_openFailed[] __asm__("s_09877044");
extern const char g_readFailed[] __asm__("s_09877068");

int open(const char *name, int flags, ...);
int close(int file);
int read(int file, void *data, int size);
int write(int file, const void *data, int size);
int mkdir(const char *name, int mode);
int *__get_errno_ptr();
int formatText(char *text, unsigned size, const char *format, ...) __asm__("FUN_08e85840");
void printAcbsLog(const char *format, ...) __asm__("FUN_08e830f0");
int lockStore() __asm__("FUN_08e87be4");
int unlockStore() __asm__("FUN_08e87c04");

int writeConfigStore(int number, int size, const void *data) __asm__("FUN_08e8b804");
int readConfigStore(int number, int size, unsigned short *readSize, void *data) __asm__("FUN_08e8b904");

int writeConfigStore(int number, int size, const void *data)
{
    char name[NameSize];
    int result = 0;
    int file;
    formatText(name, sizeof(name), g_nameFormat, number);
    lockStore();
    file = open(name, CreateFlags, CreateMode);
    if (file < 0) {
        mkdir(g_directory, CreateMode);
        file = open(name, CreateFlags, CreateMode);
    }
    if (file < 0) {
        result = StoreFailed;
        printAcbsLog(g_createFailed, name, *__get_errno_ptr());
    } else {
        int written = write(file, data, size);
        close(file);
        if (written < 0) {
            result = StoreFailed;
            printAcbsLog(g_writeFailed, name, *__get_errno_ptr());
        } else if (written != size) {
            printAcbsLog(g_writtenPartly, size, written, name);
            result = StoreFailed;
        }
    }
    unlockStore();
    return result;
}

int readConfigStore(int number, int size, unsigned short *readSize, void *data)
{
    char name[NameSize];
    int result;
    int file;
    *readSize = 0;
    result = 0;
    formatText(name, sizeof(name), g_nameFormat, number);
    lockStore();
    file = open(name, 0);
    if (file < 0) {
        printAcbsLog(g_openFailed, name);
        result = StoreFailed;
    } else {
        int length = read(file, data, size);
        close(file);
        if (length < 0) {
            printAcbsLog(g_readFailed, name);
            result = StoreFailed;
        } else {
            *readSize = length;
        }
    }
    unlockStore();
    return result;
}
