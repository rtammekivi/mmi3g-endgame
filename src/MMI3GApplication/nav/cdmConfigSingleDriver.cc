/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct SCdmMutex;
struct SCdmDriver;
struct SCdmDriverExtension;
struct SCdmLogLevel;

struct SCdmConfig {
    int m_0[4];
    int m_driverKind;
};

int lockCdmMutex(SCdmMutex *mutex) __asm__("FUN_08e88e3c");
int checkCdmMutex(SCdmMutex *mutex) __asm__("FUN_08e88f4c");
int unlockCdmMutex(SCdmMutex *mutex) __asm__("FUN_08e88ed8");
void logCdm(const SCdmLogLevel *level, const char *message) __asm__("FUN_08e832b0");
int singleFileDriverId(const SCdmConfig *config) __asm__("FUN_08e93f58");
const char *singleFileName(const SCdmConfig *config) __asm__("FUN_08e93de0");
int singleFileModes(const SCdmConfig *config) __asm__("FUN_08e93ea8");
int singleFileContainer(const SCdmConfig *config) __asm__("FUN_08e93e00");
void useDefaultDriver(const SCdmConfig *config, int enabled) __asm__("FUN_08e939c4");
void initFileDriver(const SCdmConfig *config, SCdmDriver *driver, SCdmDriverExtension *extension, int id,
    const char *name, int modes) __asm__("FUN_08e9c090");
SCdmDriver *singleFileDriver(const SCdmConfig *config) __asm__("FUN_08e9c188");

extern SCdmMutex configMutex __asm__("d_09d22174");
extern SCdmDriver fileDriver __asm__("d_09d22180");
extern SCdmDriverExtension fileDriverExtension __asm__("d_09d221d0");
extern SCdmDriver *selectedDriver __asm__("d_09d2217c");
extern int driverSelected __asm__("d_09a5bd7c");
extern const SCdmLogLevel cdmError __asm__("d_09a5bc04");
extern const SCdmLogLevel cdmWarning __asm__("d_09a5bc24");
extern const char cannotLock[] __asm__("s_0987ea94");
extern const char noSingleDriver[] __asm__("s_0987eab8");
extern const char cannotUnlock[] __asm__("s_0987eae8");

SCdmDriver *singleFileDriver(const SCdmConfig *config)
{
    if (lockCdmMutex(&configMutex) || checkCdmMutex(&configMutex)) {
        logCdm(&cdmError, cannotLock);
        return 0;
    }
    if (!driverSelected) {
        int id = singleFileDriverId(config);
        int kind = config->m_driverKind;
        const char *name;
        int modes;
        if (kind == 1) {
            name = singleFileName(config);
            modes = singleFileModes(config);
            singleFileContainer(config);
            initFileDriver(config, &fileDriver, &fileDriverExtension, id, name, modes);
            selectedDriver = &fileDriver;
            driverSelected = 1;
        } else {
            logCdm(&cdmError, noSingleDriver);
            useDefaultDriver(config, 1);
            name = singleFileName(config);
            modes = singleFileModes(config);
            singleFileContainer(config);
            initFileDriver(config, &fileDriver, &fileDriverExtension, id, name, modes);
            if (kind == 0)
                selectedDriver = &fileDriver;
            else
                selectedDriver = 0;
            driverSelected = 1;
        }
    }
    if (unlockCdmMutex(&configMutex))
        logCdm(&cdmWarning, cannotUnlock);
    return selectedDriver;
}
