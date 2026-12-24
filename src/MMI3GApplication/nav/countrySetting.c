/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: atomic_clr_value=0x0804b36c getenv=0x08049494 memset=0x0804b7cc delay=0x0804be08 */

typedef struct SDebprot SDebprot;

typedef struct {
    int m_0[2];
    int m_country;
    int m_12[4];
    const char *m_databaseFile;
} SNavCoreConfiguration;

enum { TextSize = 10, CountryCommand = 17, NormalCountry = 1, UsaCountry = 2, RetryTime = 250 };

enum { InitPending = 1, InitDone = 2 };

extern SNavCoreConfiguration *g_configuration __asm__("d_098710cc");
extern volatile unsigned g_initState __asm__("d_09a5fa48");
extern const SDebprot g_information __asm__("d_09a5b694");
extern const SDebprot g_error __asm__("d_09a5b6a4");
extern const char g_databaseVariable[] __asm__("s_09a1cb08");
extern const char g_notAvailable[] __asm__("s_09a1cb18");
extern const char g_notInitialized[] __asm__("s_09a1cb3c");
extern const char g_reading[] __asm__("s_09a1cb64");
extern const char g_setting[] __asm__("s_09a1cb88");
extern const char g_usaText[] __asm__("s_09a1cbc4");
extern const char g_normalText[] __asm__("s_09a1cbf0");
extern const char g_notRead[] __asm__("s_09a1cc28");

unsigned atomic_clr_value(volatile unsigned *value, unsigned bits);
char *getenv(const char *name);
void *memset(void *target, int value, unsigned size);
unsigned delay(unsigned time);
int waitTicks(int amount) __asm__("FUN_08e880d8");
int isSettingServiceAvailable() __asm__("FUN_08ea2014");
int isSettingServiceReady() __asm__("FUN_08ea2024");
int getSettingCommand(int command) __asm__("FUN_08ea1dc4");
int readSetting(int command, char *text, int size) __asm__("FUN_08ea2aa8");
int getSettingError() __asm__("FUN_09387df8");
void setCountry(const char *text) __asm__("FUN_09387e40");
void applyCountry() __asm__("FUN_09387e10");
void printDebprot(const SDebprot *config, const char *format, ...) __asm__("FUN_08e832b0");

void readCountrySetting() __asm__("FUN_09387e74");

static inline int hasState(unsigned state, int bit)
{
    return state >> bit & 1;
}

void readCountrySetting()
{
    unsigned state;
    const char *file;
    do {
        state = atomic_clr_value(&g_initState, InitPending);
        if (hasState(state, 1))
            return;
        if (hasState(state, 0))
            waitTicks(1);
    } while (state);
    file = getenv(g_databaseVariable);
    if (file)
        g_configuration->m_databaseFile = file;
    for (;;) {
        if (!isSettingServiceAvailable()) {
            printDebprot(&g_error, g_notAvailable, getSettingError());
        } else if (!isSettingServiceReady()) {
            printDebprot(&g_error, g_notInitialized, getSettingError());
        } else {
            char text[TextSize];
            memset(text, 0, sizeof text);
            printDebprot(&g_information, g_reading);
            if (readSetting(getSettingCommand(CountryCommand), text, sizeof text)) {
                text[TextSize - 1] = 0;
                printDebprot(&g_information, g_setting, text);
                setCountry(text);
                switch (g_configuration->m_country) {
                case UsaCountry:
                    printDebprot(&g_information, g_usaText);
                    break;
                case NormalCountry:
                    printDebprot(&g_information, g_normalText);
                    break;
                }
                break;
            }
            printDebprot(&g_error, g_notRead, getSettingError());
        }
        delay(RetryTime);
    }
    applyCountry();
    atomic_clr_value(&g_initState, InitDone);
}
