/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
extern "C" int strcmp(const char *a, const char *b) __asm__("FUN_0804bcd4");
extern "C" int sscanf(const char *s, const char *format, ...) __asm__("FUN_08e856e8");

struct SLanguageDriver {
    char m_0[132];
    char m_language[20];
    char m_version[20];
};

struct SDriverEntry {
    int m_0[6];
    int (*m_checkVersion)(int major, int minor);
};

extern const char s_noDriver[] __asm__("s_09461954");
extern const char s_unknownDriver[] __asm__("s_09461988");
extern const char s_oldVersion[] __asm__("s_094619bc");
extern const char s_versionFormat[] __asm__("s_094619c0");
extern const char s_badVersion[] __asm__("s_094619cc");
extern const char s_firstVersion[] __asm__("s_094619ec");
extern const char s_wrongVersion[] __asm__("s_09461a28");

void printError(const char *format, ...) __asm__("FUN_08e830f0");
SDriverEntry *findDriver(const char *language) __asm__("FUN_082abaf4");
int checkDriverVersion(const SLanguageDriver *driver) __asm__("FUN_082abbec");

int checkDriverVersion(const SLanguageDriver *driver)
{
    int end;
    int major;
    int minor;
    if (!driver) {
        printError(s_noDriver);
        return -1;
    }
    SDriverEntry *entry = findDriver(driver->m_language);
    if (!entry) {
        printError(s_unknownDriver, driver->m_language);
        return -2;
    }
    if (!strcmp(driver->m_version, s_oldVersion)) {
        major = 1;
        minor = 0;
    } else {
        end = 0;
        int count = sscanf(driver->m_version, s_versionFormat, &major, &minor, &end);
        if (count != 2 || driver->m_version[end]) {
            printError(s_badVersion, driver->m_version, count);
            return -3;
        }
    }
    if (major == 1 && minor == 0) {
        printError(s_firstVersion, driver->m_version, 1, 0);
        return 0;
    }
    if (entry->m_checkVersion)
        return entry->m_checkVersion(major, minor);
    if (major == 1 && minor >= 0)
        return 0;
    printError(s_wrongVersion, driver->m_version, major, minor);
    return -99;
}
