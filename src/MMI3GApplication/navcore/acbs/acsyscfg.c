/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 memcmp=0x0804b44c memset=0x0804b7cc strncpy=0x0804b1ac */
enum { ConfigVersion = 0x130e2d1, ConfigError = -1, MaxWaits = 20 };
enum { MarketAmerica = 2 };
enum { ConfigUnread, ConfigReading, ConfigRead };

typedef struct {
    int m_version;
    short m_values[6];
    char m_16;
    char m_17;
    char m_18;
    unsigned char m_timeFormat;
    short m_20;
    short m_distanceUnit;
    char m_country[4];
    char m_language[4];
    int m_32[2];
    short m_40;
    int m_44[2];
    char m_name[16];
} SSystemConfig;

typedef struct {
    int m_0[2];
    int m_market;
} SNavConfig;

extern const SNavConfig *g_navConfig __asm__("d_09874968");
extern int g_errorLog __asm__("d_09a5b6a4");
extern const char g_countryAmerica[] __asm__("s_098750a8");
extern const char g_countryGermany[] __asm__("s_098750ac");
extern const char g_defaultName[] __asm__("s_098750b0");
extern const char g_initFailed[] __asm__("s_098750b4");
extern const char g_noConfig[] __asm__("s_09875128");
extern const char g_invalidSize[] __asm__("s_0987519c");
extern const char g_sizeFormat[] __asm__("s_09875230");
extern const char g_oldFormat[] __asm__("s_09875264");
extern const char g_illegalTimeFormat[] __asm__("s_098752ec");
extern const char g_illegalDistanceUnit[] __asm__("s_09875364");
extern const char g_waitFailed[] __asm__("s_09875404");
extern const char g_waitFunction[] __asm__("s_09875480");
extern const char g_waiting[] __asm__("s_09875490");
extern const char g_nothingChanged[] __asm__("s_098754b0");
extern const char g_writeFailed[] __asm__("s_098754e0");
extern const char g_configWritten[] __asm__("s_09875554");
extern const char g_configCleared[] __asm__("s_09875578");
extern const char g_dumpTitle[] __asm__("s_0987559c");
extern const char g_dumpGeneral[] __asm__("s_098755bc");
extern const char g_dumpArrival[] __asm__("s_098755ec");
extern const char g_dumpUnits[] __asm__("s_0987560c");
extern const char g_dumpLanguages[] __asm__("s_09875634");
extern const char g_noDialect[] __asm__("s_09875664");
extern volatile char g_configState __asm__("d_09a5b6d8");
extern SSystemConfig g_systemConfig __asm__("d_09d12c58");
extern const char g_validConfig[] __asm__("s_098753dc");

#define REPORT_ERROR(format, ...) \
    do { \
        printDebprotLine(&g_errorLog, format, __VA_ARGS__); \
    } while (0)

int memcmp(const void *left, const void *right, unsigned size);
void *memcpy(void *target, const void *source, unsigned size);
void *memset(void *target, int value, unsigned size);
char *strncpy(char *target, const char *source, unsigned size);
void printDebprotLine(const void *config, const char *format, ...) __asm__("FUN_08e832b0");
void printAcbsLog(const char *format, ...) __asm__("FUN_08e830f0");
int initConfigStore() __asm__("FUN_08e8b9c0");
int getConfigStoreBase() __asm__("FUN_09388044");
int readConfigStore(unsigned short number, unsigned size, unsigned short *readSize, void *data) __asm__("FUN_08e8b904");
int writeConfigStore(unsigned short number, unsigned size, const void *data) __asm__("FUN_08e8b804");
void reportFatalError(const char *function) __asm__("FUN_08e8b9ec");
int sleepTicks(unsigned short ticks) __asm__("FUN_08e880d8");
int lockConfig() __asm__("FUN_08e88dc8");
int unlockConfig() __asm__("FUN_08e88de0");

void copyCountryCode(char *target, const char *source) __asm__("FUN_08e84684");
void copyConfigName(char *target, const char *source) __asm__("FUN_08e846d0");
void setDefaultConfig(SSystemConfig *config) __asm__("FUN_08e8471c");
void readSystemConfig(SSystemConfig *config) __asm__("FUN_08e847c0");
SSystemConfig *getSystemConfig() __asm__("FUN_08e8494c");
void saveSystemConfig() __asm__("FUN_08e84f40");
void clearSystemConfig() __asm__("FUN_08e85058");
void dumpSystemConfig(const char *title) __asm__("FUN_08e8510c");

static inline int isTimeFormatInvalid(int format) { return format != 1 && format != 2; }

static inline int isDistanceUnitInvalid(int unit) { return unit != 1 && unit != 2 && unit != 3; }

void copyCountryCode(char *target, const char *source)
{
    if (target && source) {
        memset(target, 0, 4);
        strncpy(target, source, 3);
    }
}

void copyConfigName(char *target, const char *source)
{
    if (target && source) {
        memset(target, 0, 16);
        strncpy(target, source, 15);
    }
}

void setDefaultConfig(SSystemConfig *config)
{
    const char *country;
    memset(config, 0, sizeof(*config));
    config->m_values[0] = 0;
    config->m_values[1] = 0;
    config->m_values[2] = 0;
    config->m_values[3] = 0;
    config->m_values[4] = 0;
    config->m_values[5] = 0;
    config->m_17 = 0;
    config->m_timeFormat = 1;
    config->m_distanceUnit = 1;
    if (g_navConfig->m_market == MarketAmerica)
        country = g_countryAmerica;
    else
        country = g_countryGermany;
    copyCountryCode(config->m_country, country);
    copyCountryCode(config->m_language, country);
    copyConfigName(config->m_name, g_defaultName);
    config->m_40 = 0;
    config->m_version = 0;
}

void readSystemConfig(SSystemConfig *config)
{
    SSystemConfig stored;
    unsigned short size;
    int result;
    setDefaultConfig(&stored);
    result = initConfigStore();
    if (result < 0) {
        REPORT_ERROR(g_initFailed, result, 259);
    } else if (readConfigStore(getConfigStoreBase() + 67, sizeof(stored), &size, &stored) < 0) {
        REPORT_ERROR(g_noConfig, ConfigError, 270);
        setDefaultConfig(&stored);
    } else if (size > sizeof(stored)) {
        REPORT_ERROR(g_invalidSize, ConfigError, 277, size, sizeof(stored));
        setDefaultConfig(&stored);
    } else {
        printAcbsLog(g_sizeFormat, size, sizeof(stored));
        if (stored.m_version != ConfigVersion) {
            REPORT_ERROR(g_oldFormat, ConfigError, 286, stored.m_version, ConfigVersion);
            setDefaultConfig(&stored);
        } else if (isTimeFormatInvalid(stored.m_timeFormat)) {
            REPORT_ERROR(g_illegalTimeFormat, ConfigError, 306, stored.m_timeFormat);
            setDefaultConfig(&stored);
        } else if (isDistanceUnitInvalid(stored.m_distanceUnit)) {
            REPORT_ERROR(g_illegalDistanceUnit, ConfigError, 322, stored.m_distanceUnit);
            setDefaultConfig(&stored);
        } else {
            printAcbsLog(g_validConfig);
        }
    }
    lockConfig();
    memcpy(config, &stored, sizeof(stored));
    unlockConfig();
}

SSystemConfig *getSystemConfig()
{
    if (g_configState != ConfigRead) {
        lockConfig();
        if (g_configState == ConfigUnread) {
            g_configState = ConfigReading;
            unlockConfig();
            readSystemConfig(&g_systemConfig);
            lockConfig();
            g_configState = ConfigRead;
            unlockConfig();
        } else {
            int waits;
            unlockConfig();
            waits = 0;
            while (g_configState != ConfigRead) {
                if (waits > MaxWaits) {
                    REPORT_ERROR(g_waitFailed, ConfigError, 458);
                    reportFatalError(g_waitFunction);
                }
                sleepTicks(25);
                waits++;
                printAcbsLog(g_waiting);
            }
        }
    }
    return &g_systemConfig;
}

void saveSystemConfig()
{
    SSystemConfig stored;
    SSystemConfig *config = getSystemConfig();
    config->m_version = ConfigVersion;
    readSystemConfig(&stored);
    lockConfig();
    if (memcmp(&stored, config, sizeof(stored)) == 0) {
        unlockConfig();
        printAcbsLog(g_nothingChanged);
    } else {
        int size;
        int result;
        memcpy(&stored, config, sizeof(stored));
        size = sizeof(stored);
        unlockConfig();
        if (!stored.m_name[0])
            size = 54;
        result = initConfigStore();
        if (result < 0)
            REPORT_ERROR(g_initFailed, result, 403);
        result = writeConfigStore(getConfigStoreBase() + 67, size, &stored);
        if (result < 0)
            REPORT_ERROR(g_writeFailed, result, 410);
        else
            printAcbsLog(g_configWritten);
    }
}

void clearSystemConfig()
{
    SSystemConfig *config = getSystemConfig();
    int result;
    lockConfig();
    memset(config, 0, sizeof(*config));
    setDefaultConfig(config);
    unlockConfig();
    result = initConfigStore();
    if (result < 0)
        REPORT_ERROR(g_initFailed, result, 805);
    result = writeConfigStore(getConfigStoreBase() + 67, 0, &config);
    if (result < 0)
        REPORT_ERROR(g_writeFailed, result, 812);
    else
        printAcbsLog(g_configCleared);
}

void dumpSystemConfig(const char *title)
{
    SSystemConfig config;
    SSystemConfig *current = getSystemConfig();
    lockConfig();
    memcpy(&config, current, sizeof(config));
    unlockConfig();
    printAcbsLog(g_dumpTitle, title);
    printAcbsLog(g_dumpGeneral, config.m_version, config.m_values[0], config.m_values[1], config.m_17, config.m_40);
    printAcbsLog(g_dumpArrival, config.m_values[2], config.m_values[3], config.m_values[4], config.m_values[5]);
    printAcbsLog(g_dumpUnits, config.m_timeFormat, config.m_distanceUnit, 0);
    printAcbsLog(g_dumpLanguages, config.m_country, config.m_language, g_noDialect, 0, config.m_name);
}
