/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc printf=0x08048fc4 open=0x0804cc5c close=0x0804d12c lseek=0x0804a17c mmap=0x0804a240 mem_offset=0x0804bb14 devctl=0x0804acdc strerror=0x080491bc __get_errno_ptr=0x0804acc0 shm_open=0x080493d0 shm_unlink=0x0804bcb8 shm_ctl=0x0804b008 memalign=0x0804bf3c */
enum { OpenReadOnly = 0, OpenReadWrite = 2, OpenCreate = 0x102, CreateMode = 0x1ff, SeekEnd = 2 };
enum { ProtectReadWrite = 0x300, MapShared = 0x4001, ControlAnonymous = 0x11, AnyFile = -1 };
enum { SelfRefreshStatus = 0x40040502, ClearSize = 4096, Alignment = 32 };
enum { AreaFailed = -1, AreaOpenFailed = -1, SharedOpenFailed = -2, SharedControlFailed = -3, SharedMapFailed = -4 };
enum { MinAreaSize = 0x10000, MinSwapSize = 0x800000 };
enum { MemoryNone = 1, MemoryDevice, MemoryShared, MemoryHeap };

typedef struct {
    char *m_start;
    int m_size;
    const char *m_name;
} SMemoryArea;

typedef struct {
    unsigned m_address;
    int m_size;
    int m_error;
} SPhysicalArea;

typedef struct SMappedArea {
    char *m_start;
    int m_size;
    const char *m_name;
    SPhysicalArea *m_physical;
    struct SMappedArea *m_next;
} SMappedArea;

typedef struct {
    int m_0[11];
    unsigned m_memoryType;
} SAcbsConfiguration;

typedef struct {
    int m_0[15];
    unsigned m_nobssSize;
} SAcbsSettings;

extern const SAcbsConfiguration g_configuration __asm__("d_098749ac");
extern const SAcbsSettings g_settings __asm__("d_098749e8");
extern int g_printsErrors __asm__("d_09a5b740");
extern int g_printsWarnings __asm__("d_09a5b744");
extern SMappedArea *g_mappedAreas __asm__("d_09a5bb9c");
extern SMappedArea g_mappedArea __asm__("d_09d16910");
extern SPhysicalArea g_physicalArea __asm__("d_09d16924");
extern SMemoryArea g_nobssArea __asm__("d_09d16930");
extern const char g_logOpenFailed[] __asm__("s_098769fc");
extern const char g_printOpenFailed[] __asm__("s_09876a30");
extern const char g_logOpened[] __asm__("s_09876a60");
extern const char g_printOpened[] __asm__("s_09876a8c");
extern const char g_logSizeFailed[] __asm__("s_09876ab8");
extern const char g_printSizeFailed[] __asm__("s_09876af0");
extern const char g_logSize[] __asm__("s_09876b24");
extern const char g_printSize[] __asm__("s_09876b54");
extern const char g_logMapFailed[] __asm__("s_09876b84");
extern const char g_printMapFailed[] __asm__("s_09876bb4");
extern const char g_logMapped[] __asm__("s_09876be4");
extern const char g_printMapped[] __asm__("s_09876c0c");
extern const char g_logOffsetFailed[] __asm__("s_09876c38");
extern const char g_printOffsetFailed[] __asm__("s_09876c70");
extern const char g_logPhysical[] __asm__("s_09876ca4");
extern const char g_printPhysical[] __asm__("s_09876cd8");
extern const char g_logTranslation[] __asm__("s_09876d0c");
extern const char g_deviceName[] __asm__("s_09876d44");
extern const char g_sharedName[] __asm__("s_09876d54");
extern const char g_sharedOpenFailed[] __asm__("s_09876d64");
extern const char g_sharedControlFailed[] __asm__("s_09876d98");
extern const char g_sharedMapFailed[] __asm__("s_09876dd0");
extern const char g_sharedPath[] __asm__("s_09876e04");
extern const char g_heapFailed[] __asm__("s_09876e20");
extern const char g_areaFailed[] __asm__("s_09876e60");
extern const char g_logTooSmall[] __asm__("s_09876e84");
extern const char g_printTooSmall[] __asm__("s_09876eb4");
extern const char g_controlName[] __asm__("s_09876ee4");
extern const char g_controlOpenFailed[] __asm__("s_09876ef4");
extern const char g_controlFailed[] __asm__("s_09876f34");
extern const char g_selfRefresh[] __asm__("s_09876f88");

void *memset(void *target, int value, unsigned size);
void *memalign(unsigned alignment, unsigned size);
int printf(const char *format, ...);
int open(const char *name, int flags, ...);
int close(int file);
int lseek(int file, int offset, int origin);
void *mmap(void *address, unsigned size, int protection, int flags, int file, int offset);
int mem_offset(const void *address, int file, unsigned size, unsigned *offset, unsigned *length);
int devctl(int file, int command, void *data, unsigned size, int *info);
int shm_open(const char *name, int flags, int mode);
int shm_unlink(const char *name);
int shm_ctl(int file, int flags, unsigned long long address, unsigned long long size);
char *strerror(int error);
int *__get_errno_ptr();
int lockAreas() __asm__("FUN_08e87be4");
int unlockAreas() __asm__("FUN_08e87c04");
void printAcbsLog(const char *format, ...) __asm__("FUN_08e830f0");
int allocateSharedArea(const char *name, void *address, SMemoryArea *area) __asm__("FUN_08e8b164");
int getMemoryLayout(char **start, int *size, const char **name) __asm__("FUN_08e8b3d8");

int allocateSharedArea(const char *name, void *address, SMemoryArea *area)
{
    int file;
    int size;
    char *start;
    unsigned physical;
    int result;
    if (area->m_start)
        return 0;
    file = open(name, OpenReadWrite);
    if (file < 0) {
        int *error = __get_errno_ptr();
        printAcbsLog(g_logOpenFailed, name, strerror(*error));
        if (g_printsErrors)
            printf(g_printOpenFailed, name, strerror(*error));
        return AreaFailed;
    }
    printAcbsLog(g_logOpened, name, file);
    printf(g_printOpened, name, file);
    size = lseek(file, 0, SeekEnd);
    if (size < 0) {
        int *error = __get_errno_ptr();
        printAcbsLog(g_logSizeFailed, name, strerror(*error));
        if (g_printsErrors)
            printf(g_printSizeFailed, name, strerror(*error));
        close(file);
        return AreaFailed;
    }
    printAcbsLog(g_logSize, name, size);
    printf(g_printSize, name, size);
    start = mmap(address, size, ProtectReadWrite, MapShared, file, 0);
    close(file);
    if (start == (char *)-1) {
        int *error = __get_errno_ptr();
        printAcbsLog(g_logMapFailed, name, strerror(*error));
        if (g_printsErrors)
            printf(g_printMapFailed, name, strerror(*error));
        return AreaFailed;
    }
    printAcbsLog(g_logMapped, name, start);
    printf(g_printMapped, name, start);
    area->m_start = start;
    area->m_size = size;
    area->m_name = name;
    result = mem_offset(start, AnyFile, 1, &physical, 0);
    if (result) {
        int *error = __get_errno_ptr();
        printAcbsLog(g_logOffsetFailed, name, strerror(*error));
        if (g_printsWarnings)
            printf(g_printOffsetFailed, name, strerror(*error));
    } else {
        printAcbsLog(g_logPhysical, name, start, physical);
        printf(g_printPhysical, name, start, physical);
        g_physicalArea.m_address = physical;
        g_physicalArea.m_size = size;
        g_physicalArea.m_error = result;
        g_mappedArea.m_name = name;
        g_mappedArea.m_start = start;
        g_mappedArea.m_size = size;
        g_mappedArea.m_physical = &g_physicalArea;
        g_mappedArea.m_next = 0;
        printAcbsLog(g_logTranslation, start, size, physical);
        lockAreas();
        g_mappedArea.m_next = g_mappedAreas;
        g_mappedAreas = &g_mappedArea;
        unlockAreas();
    }
    return 0;
}

static inline int allocateSharedBlock(unsigned size, SMemoryArea *area)
{
    int file;
    char *start;
    area->m_start = 0;
    area->m_size = 0;
    area->m_name = 0;
    shm_unlink(g_sharedName);
    file = shm_open(g_sharedName, OpenCreate, CreateMode);
    if (file == -1) {
        printAcbsLog(g_sharedOpenFailed);
        return SharedOpenFailed;
    }
    if (shm_ctl(file, ControlAnonymous, 0, size) == -1) {
        printAcbsLog(g_sharedControlFailed);
        close(file);
        shm_unlink(g_sharedName);
        return SharedControlFailed;
    }
    start = mmap(0, size, ProtectReadWrite, MapShared, file, 0);
    if (start == (char *)-1) {
        printAcbsLog(g_sharedMapFailed);
        return SharedMapFailed;
    }
    area->m_start = start;
    area->m_size = size;
    area->m_name = g_sharedPath;
    return 0;
}

static inline int allocateHeapBlock(unsigned alignment, unsigned size, SMemoryArea *area)
{
    char *start;
    if (!alignment)
        alignment = Alignment;
    area->m_start = 0;
    area->m_size = 0;
    area->m_name = 0;
    start = memalign(alignment, size);
    if (!start) {
        printAcbsLog(g_heapFailed, alignment, size);
        return AreaFailed;
    }
    area->m_start = start;
    area->m_size = size;
    return 0;
}

static inline int getSelfRefresh()
{
    int status;
    int error;
    int file = open(g_controlName, OpenReadOnly);
    if (file == -1) {
        printAcbsLog(g_controlOpenFailed, strerror(*__get_errno_ptr()));
        return AreaFailed;
    }
    error = devctl(file, SelfRefreshStatus, &status, sizeof(status), 0);
    close(file);
    if (error) {
        printAcbsLog(g_controlFailed, strerror(*__get_errno_ptr()));
        return AreaFailed;
    }
    int isRefreshed = status > 0;
    printAcbsLog(g_selfRefresh, isRefreshed);
    return isRefreshed;
}

int getMemoryLayout(char **start, int *size, const char **name)
{
    int result;
    unsigned minimum;
    *start = g_nobssArea.m_start;
    *size = g_nobssArea.m_size;
    if (name)
        *name = g_nobssArea.m_name;
    if (!g_nobssArea.m_start) {
        switch (g_configuration.m_memoryType) {
        case MemoryNone:
            return AreaFailed;
        case MemoryDevice:
            result = allocateSharedArea(g_deviceName, (void *)0x50000000, &g_nobssArea);
            break;
        case MemoryShared:
            result = allocateSharedBlock(g_settings.m_nobssSize, &g_nobssArea);
            break;
        case MemoryHeap:
            result = allocateHeapBlock(Alignment, g_settings.m_nobssSize, &g_nobssArea);
            break;
        default:
            result = 0;
            break;
        }
        if (result < 0 || !g_nobssArea.m_start || g_nobssArea.m_size < MinAreaSize) {
            printAcbsLog(g_areaFailed);
            if (g_printsErrors)
                printf(g_areaFailed);
            memset(&g_nobssArea, 0, sizeof(g_nobssArea));
            return AreaFailed;
        }
        minimum = g_settings.m_nobssSize > MinSwapSize ? g_settings.m_nobssSize : MinSwapSize;
        if (g_nobssArea.m_size < (int)minimum) {
            printAcbsLog(g_logTooSmall, g_nobssArea.m_size, minimum);
            if (g_printsErrors)
                printf(g_printTooSmall, g_nobssArea.m_size, minimum);
        }
        if (getSelfRefresh() <= 0)
            memset(g_nobssArea.m_start, 0, ClearSize);
        *start = g_nobssArea.m_start;
        *size = g_nobssArea.m_size;
        if (name)
            *name = g_nobssArea.m_name;
    }
    return 0;
}
