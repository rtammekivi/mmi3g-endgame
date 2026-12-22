/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 strlen=0x0804cc08 strcpy=0x08048cd0 stat=0x0804c55c opendir=0x0804ba88 readdir=0x08049f4c closedir=0x0804cee0 */
#include "CHBString.h"
#include "CHBTrace.h"

extern "C" {
typedef struct SDir DIR;
struct dirent {
    int d_0[5];
    char d_name[1];
};
struct stat {
    int st_0[11];
    unsigned st_mode;
    int st_48[6];
};
unsigned strlen(const char *s);
char *strcpy(char *to, const char *from);
int stat(const char *path, struct stat *st);
DIR *opendir(const char *path);
struct dirent *readdir(DIR *dir);
int closedir(DIR *dir);
}

extern const CHBTraceInfo languageTrace __asm__("d_09d06000");
extern const char msgClearLanguages[] __asm__("s_096f3498");
extern const char msgGetLanguages[] __asm__("s_096f34e4");
extern const char msgOpenFailed[] __asm__("s_096f3528");
extern const char msgFolderTooLong[] __asm__("s_096f354c");
extern const char msgStatFailed[] __asm__("s_096f358c");
extern const char msgPathTooLong[] __asm__("s_096f35ac");
extern const char msgFoundEntry[] __asm__("s_096f35fc");
extern const char msgFoundLanguage[] __asm__("s_096f3630");
const char *languageFolder() __asm__("FUN_0897a8c8");

static inline int isHiddenEntry(const char *file)
{
    return file[0] == '\0' || file[0] == '.';
}

class CStringList {
public:
    void clear() __asm__("FUN_0806e1c4");
    void append(const CHBString &value) __asm__("FUN_08064d54");

private:
    int m_0[4];
};

class CSSSPresCtrl {
public:
    void resolveLanguageList() __asm__("FUN_0897af0c");

private:
    void updateLanguages(unsigned id) __asm__("FUN_091afd50");

    int m_0[28];
    CStringList m_languages;
    int m_128[35];
    int m_hddState;
    int m_speechState;
};

void CSSSPresCtrl::resolveLanguageList()
{
    CHBTrace trace(&languageTrace);
    const char *folder = languageFolder();
    m_languages.clear();
    if (m_speechState != 1 || m_hddState != 1) {
        trace.info(msgClearLanguages, m_speechState, m_hddState);
    } else {
        trace.info(msgGetLanguages, folder);
        DIR *dir = opendir(folder);
        if (!dir) {
            trace.error(msgOpenFailed, folder);
            return;
        }
        unsigned length = strlen(folder);
        if (length > 256) {
            trace.error(msgFolderTooLong, length);
            return;
        }
        struct stat status;
        char path[512];
        strcpy(path, folder);
        char *name = path + length;
        *name++ = '/';
        struct dirent *entry;
        while ((entry = readdir(dir)) != 0) {
            const char *file = entry->d_name;
            if (isHiddenEntry(file))
                continue;
            if (strlen(file) > sizeof(path) - 2 - length) {
                trace.error(msgPathTooLong, file);
                continue;
            }
            strcpy(name, file);
            if (stat(path, &status) != 0) {
                trace.error(msgStatFailed, path);
                return;
            }
            trace.info(msgFoundEntry, file, CHBString(file).length());
            if ((status.st_mode & 0xf000) == 0x4000 && CHBString(file).length() == 5) {
                trace.info(msgFoundLanguage, file);
                m_languages.append(CHBString(file));
            }
        }
        closedir(dir);
        updateLanguages(0xc0000001);
    }
}
