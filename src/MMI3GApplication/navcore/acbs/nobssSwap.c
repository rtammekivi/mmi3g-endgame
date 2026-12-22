/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc memcmp=0x0804b44c lseek=0x0804a17c write=0x0804a72c read=0x0804af98 open=0x0804cc5c close=0x0804d12c fsync=0x0804c284 asctime_r=0x0804b794 clock=0x0804cccc time=0x0804ba6c gmtime_r=0x0804a304 __get_errno_ptr=0x0804acc0 strerror=0x080491bc */
enum { HeaderSize = 512, TimeTextSize = 26, PaddingSize = 16 };
enum { OpenReadWrite = 2, CreateFlags = 0x112, CreateMode = 0x180 };
enum {
    SwapFailed = -1,
    SwapHeaderFailed = -10,
    SwapUnused = -11,
    SwapPaddingFailed = -11,
    SwapEndDiffers = -12,
    SwapSeedDiffers = -13,
    SwapSizeDiffers = -15,
    SwapEndFailed = -100
};

typedef struct {
    int m_fields[11];
} STimeFields;

typedef struct {
    int m_sequence;
    int m_seed;
    int m_ticks;
    int m_processorTime;
    STimeFields m_time;
    int m_size;
} SSwapHeader;

typedef struct {
    int m_0[14];
    int m_swapRetries;
} SAcbsSettings;

extern const SAcbsSettings g_settings __asm__("d_098749e8");
extern void *const g_timing __asm__("d_09874e68");
extern const char g_padding[] __asm__("d_09875cd0");
extern int g_swapSequence __asm__("d_09a5b6e0");
extern const char *g_swapName __asm__("d_09d13168");
extern const char g_invalidateFailed[] __asm__("s_09875a34");
extern const char g_createFailed[] __asm__("s_09875a58");
extern const char g_writeStart[] __asm__("s_09875a98");
extern const char g_writeFailed[] __asm__("s_09875aac");
extern const char g_writeEnd[] __asm__("s_09875af4");
extern const char g_written[] __asm__("s_09875b08");
extern const char g_nothingToInvalidate[] __asm__("s_09875b4c");
extern const char g_invalidated[] __asm__("s_09875b9c");
extern const char g_nothingToLoad[] __asm__("s_09875bcc");
extern const char g_swapNotFound[] __asm__("s_09875c14");
extern const char g_readStart[] __asm__("s_09875c30");
extern const char g_loaded[] __asm__("s_09875c44");
extern const char g_readEnd[] __asm__("s_09875c7c");
extern const char g_readFailed[] __asm__("s_09875c8c");

void *memcpy(void *target, const void *source, unsigned size);
void *memset(void *target, int value, unsigned size);
int memcmp(const void *left, const void *right, unsigned size);
int lseek(int file, int offset, int origin);
int write(int file, const void *data, int size);
int read(int file, void *data, int size);
int open(const char *name, int flags, ...);
int close(int file);
int fsync(int file);
char *asctime_r(const STimeFields *time, char *text);
int clock();
int time(int *seconds);
STimeFields *gmtime_r(const int *seconds, STimeFields *time);
int *__get_errno_ptr();
char *strerror(int error);

void printAcbsLog(const char *format, ...) __asm__("FUN_08e830f0");
void traceTiming(void *timing, const char *text) __asm__("FUN_08e89ac0");
void reportSwapError(const char *text) __asm__("FUN_08e89910");
int getSystemTicks() __asm__("FUN_08e882c4");
int sleepTicks(unsigned short ticks) __asm__("FUN_08e880d8");
int readBlocks(int file, void *data, int size, int blockSize, long long offset) __asm__("FUN_08e8ace0");
int lockSwap() __asm__("FUN_08e87be4");
int unlockSwap() __asm__("FUN_08e87c04");
const char *getSwapName() __asm__("FUN_08e85bcc");

void invalidateSwapFile(int file) __asm__("FUN_08e85c08");
int writeSwapHeader(int file, int isStart, const SSwapHeader *header) __asm__("FUN_08e85c7c");
int readSwapHeader(int file, int isEnd, const SSwapHeader *expected, SSwapHeader *result) __asm__("FUN_08e85d18");
void saveNobssSwap(int seed, const void *start, int size) __asm__("FUN_08e85d9c");
void invalidateNobssSwap() __asm__("FUN_08e85f68");
int loadNobssSwap(int seed, void *start, int size) __asm__("FUN_08e86008");

void invalidateSwapFile(int file)
{
    char header[HeaderSize];
    int error = 0;
    if (lseek(file, 0, 0) != 0) {
        error = 1;
    } else {
        memset(header, 0, sizeof(header));
        if (write(file, header, sizeof(header)) != sizeof(header))
            error = 2;
        else
            fsync(file);
    }
    if (error)
        printAcbsLog(g_invalidateFailed, error);
}

int writeSwapHeader(int file, int isStart, const SSwapHeader *header)
{
    char text[TimeTextSize];
    int written = write(file, header, sizeof(*header));
    if (written != sizeof(*header))
        return SwapHeaderFailed;
    if (isStart) {
        if (asctime_r(&header->m_time, text))
            written = write(file, text, TimeTextSize) + sizeof(*header);
        while (written < HeaderSize) {
            int size = HeaderSize - written;
            if (size > PaddingSize)
                size = PaddingSize;
            if (size != write(file, g_padding, size))
                return SwapPaddingFailed;
            written += size;
        }
    }
    return 0;
}

int readSwapHeader(int file, int isEnd, const SSwapHeader *expected, SSwapHeader *result)
{
    SSwapHeader header;
    if (read(file, &header, sizeof(header)) != sizeof(header))
        return SwapHeaderFailed;
    if (!header.m_sequence)
        return SwapUnused;
    if (isEnd) {
        if (memcmp(expected, &header, sizeof(header)) != 0)
            return SwapEndDiffers;
    } else {
        if (expected->m_seed != header.m_seed)
            return SwapSeedDiffers;
        if (expected->m_size != header.m_size)
            return SwapSizeDiffers;
    }
    if (result)
        memcpy(result, &header, sizeof(header));
    return 0;
}

void saveNobssSwap(int seed, const void *start, int size)
{
    SSwapHeader header;
    int now;
    int file;
    lockSwap();
    g_swapName = getSwapName();
    file = open(g_swapName, CreateFlags, CreateMode);
    if (file < 0) {
        printAcbsLog(g_createFailed, g_swapName, getSystemTicks(), strerror(*__get_errno_ptr()));
        g_swapSequence = 0;
    } else {
        int error;
        traceTiming(g_timing, g_writeStart);
        g_swapSequence++;
        if (!g_swapSequence)
            g_swapSequence = 1;
        memset(&header, 0, sizeof(header));
        header.m_sequence = g_swapSequence;
        header.m_seed = seed;
        header.m_ticks = getSystemTicks();
        header.m_processorTime = clock();
        header.m_size = size;
        time(&now);
        gmtime_r(&now, &header.m_time);
        error = writeSwapHeader(file, 1, &header);
        if (!error) {
            if (size != write(file, start, size)) {
                error = SwapFailed;
            } else {
                error = writeSwapHeader(file, 0, &header);
                if (error)
                    error += SwapEndFailed;
            }
        }
        if (error) {
            printAcbsLog(g_writeFailed, g_swapName, getSystemTicks(), error, strerror(*__get_errno_ptr()));
            invalidateSwapFile(file);
            g_swapSequence = 0;
        } else {
            fsync(file);
            traceTiming(g_timing, g_writeEnd);
            printAcbsLog(g_written, g_swapSequence, g_swapName);
        }
        close(file);
    }
    unlockSwap();
}

void invalidateNobssSwap()
{
    const char *name;
    int file;
    lockSwap();
    name = getSwapName();
    file = open(name, OpenReadWrite);
    if (file < 0) {
        printAcbsLog(g_nothingToInvalidate, getSystemTicks(), name, strerror(*__get_errno_ptr()));
    } else {
        invalidateSwapFile(file);
        close(file);
        printAcbsLog(g_invalidated, name);
    }
    unlockSwap();
}

int loadNobssSwap(int seed, void *start, int size)
{
    SSwapHeader header;
    const char *name;
    int retries;
    int file;
    int result;
    lockSwap();
    name = getSwapName();
    retries = g_settings.m_swapRetries;
    do {
        file = open(name, OpenReadWrite);
        if (file < 0) {
            retries--;
            printAcbsLog(g_nothingToLoad, getSystemTicks(), name, strerror(*__get_errno_ptr()));
            if (retries >= 0)
                sleepTicks(100);
            else
                reportSwapError(g_swapNotFound);
        }
    } while (file < 0 && retries >= 0);
    result = SwapUnused;
    if (file >= 0) {
        traceTiming(g_timing, g_readStart);
        memset(&header, 0, sizeof(header));
        header.m_seed = seed;
        header.m_size = size;
        result = readSwapHeader(file, 0, &header, &header);
        if (!result) {
            result = readBlocks(file, start, size, HeaderSize, HeaderSize);
            lseek(file, size + HeaderSize, 0);
            if (result != size) {
                result = SwapFailed;
            } else {
                result = readSwapHeader(file, 1, &header, 0);
                if (result)
                    result += SwapEndFailed;
            }
        }
        invalidateSwapFile(file);
        close(file);
        if (!result) {
            g_swapSequence = header.m_sequence;
            printAcbsLog(g_loaded, header.m_sequence, name);
            traceTiming(g_timing, g_readEnd);
        } else {
            printAcbsLog(g_readFailed, name, result);
        }
    }
    if (result)
        g_swapSequence = 0;
    unlockSwap();
    return result;
}
