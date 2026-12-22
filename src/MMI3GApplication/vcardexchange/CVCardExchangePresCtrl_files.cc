/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN16CAddressbookNameC1Ev=0x085bf8a4 _ZN16CAddressbookNameD1Ev=0x085bf930 _ZN15CVCardFileNamesC1Ei=0x0806c468 _ZN15CVCardFileNamesD1Ev=0x0804d4b0 */

#include "CVCardExchangePresCtrl.h"

extern const char separatorText[] __asm__("s_0969077c");
extern const char replacementText[] __asm__("s_09690988");
extern const CHBTraceInfo traceCheckAccess __asm__("d_09d00174");
extern const char accessFailedText[] __asm__("s_096908e0");
extern const char mountedReadOnlyText[] __asm__("s_096908f8");
extern const char mountedReadWriteText[] __asm__("s_0969090c");
extern const char vcardExtension[] __asm__("s_09690980");
extern const CHBTraceInfo traceImportFile __asm__("d_09d00210");
extern const char importFileText[] __asm__("s_0969098c");
extern const char cannotOpenFileText[] __asm__("s_0969099c");
extern const char bytesReadText[] __asm__("s_096909c4");
extern const char parseDataFailedText[] __asm__("s_096909b0");
extern const CHBTraceInfo traceListVCardFiles __asm__("d_09d00234");
extern const char noText[] __asm__("s_09690b04");
extern const char cannotOpenFolderText[] __asm__("s_09690b08");
extern const char directoryText[] __asm__("s_09690b20");
extern const char fileNameText[] __asm__("s_09690b30");
extern const char parentFolderText[] __asm__("s_09690c54");

struct dirent {
    int m_0[5];
    char d_name[1];
};

typedef struct _dir DIR;

extern "C" {
int access(const char *path, int mode) __asm__("FUN_0804c620");
int *__get_errno_ptr() __asm__("FUN_0804acc0");
int eof(int file) __asm__("FUN_0804a2cc");
int write(int file, const void *data, unsigned size) __asm__("FUN_0804a72c");
char *hbStrrchr(const char *text, int character) __asm__("FUN_0804a550");
int hbStricmp(const char *a, const char *b) __asm__("FUN_0804a764");
char *hbStrncpy(char *target, const char *source, unsigned size) __asm__("FUN_0804b1ac");
unsigned hbStrlen(const char *text) __asm__("FUN_0804cc08");
DIR *opendir(const char *path) __asm__("FUN_0804ba88");
dirent *readdir(DIR *directory) __asm__("FUN_08049f4c");
int closedir(DIR *directory) __asm__("FUN_0804cee0");
}

#define errno (*__get_errno_ptr())

enum {
    EINTR = 4
};

int openFile(const char *path) __asm__("FUN_088a1aac");
int closeFile(int file) __asm__("FUN_088a1ae8");
int readFile(int file, char *data, unsigned size) __asm__("FUN_088a1b24");
unsigned writeFile(int file, const char *data, unsigned size) __asm__("FUN_088a1d10");
void checkAccess(const char *path) __asm__("FUN_088a16d8");

static inline void replaceSeparators(CHBString &name)
{
    CHBStringIterator it;
    it = name.begin();
    while (true) {
        it = name.find(separatorText, it);
        if (!(name.end() == it))
            name.replace(it, 1, replacementText);
        else
            break;
    }
}

static inline int isControlCharacter(char character)
{
    return (unsigned char)character < 32 || character == 127;
}

void CVCardExchangePresCtrl::replaceIllegalCharacters(char *name, char replacement)
{
    for (; *name; name++)
        if (isControlCharacter(*name) || (unsigned char)*name == 255 || *name == '*' || *name == '?' ||
            *name == ' ' || *name == '"' || *name == '\\' || *name == ':')
            *name = replacement;
}

void checkAccess(const char *path)
{
    CHBTrace trace(&traceCheckAccess);
    if (access(path, 2) == -1) {
        int error = errno;
        if (error != 0)
            trace.error(accessFailedText, error);
        else
            trace.info(mountedReadOnlyText, path);
    } else {
        trace.info(mountedReadWriteText, path);
    }
}

bool CVCardExchangePresCtrl::isVCardFile(const char *name)
{
    const char *extension = hbStrrchr(name, '.');
    bool isVCard = false;
    if (extension != 0)
        isVCard = hbStricmp(extension, vcardExtension) == 0;
    return isVCard;
}

CHBString CVCardExchangePresCtrl::fileNameOf(const CAddressbookEntry &entry)
{
    CAddressbookName name;
    entry.name(name);
    CHBString fileName(name.lastName());
    fileName += name.firstName();
    replaceSeparators(fileName);
    return fileName;
}

bool CVCardExchangePresCtrl::importFile(const CHBString &path)
{
    CHBTrace trace(&traceImportFile);
    char data[32768];
    char name[512];
    if (trace.isEnabled(64))
        trace.debug(importFileText, path.c_str());
    bool ok = true;
    hbStrncpy(name, path.c_str(), sizeof(name));
    int file = openFile(name);
    if (file == -1) {
        trace.error(cannotOpenFileText, path.c_str());
        m_importStatus |= 1 << STATUS_MEDIA_REMOVED;
        return false;
    }
    m_parser.reset();
    m_parser.setMaxEntries(maxLocalEntries());
    while (!eof(file)) {
        int size = readFile(file, data, sizeof(data) - 1);
        data[size] = 0;
        trace.info(bytesReadText, size, data);
        if (!m_parser.parse(data, size)) {
            trace.error(parseDataFailedText);
            ok = false;
            break;
        }
        if (hasStatus(m_parser.status(), STATUS_ADB_FULL))
            break;
    }
    m_importStatus |= m_parser.status();
    if (m_parser.isIncomplete())
        m_importStatus |= 1 << STATUS_WRONG_FORMAT;
    closeFile(file);
    return ok;
}

static inline int hasMore(unsigned written, unsigned size, int count)
{
    return written < size && count >= 0;
}

unsigned writeFile(int file, const char *data, unsigned size)
{
    int count = 0;
    unsigned written = 0;
    while (hasMore(written, size, count)) {
        count = write(file, data + written, size - written);
        if (count < 0) {
            if (errno != EINTR)
                break;
            count = 0;
        }
        written += count;
    }
    return written;
}

void CVCardExchangePresCtrl::listVCardFiles(const char *folder, const char *subFolder, CVCardFileNames &names)
{
    CHBTrace trace(&traceListVCardFiles);
    CHBString path(folder);
    CHBString prefix;
    if (subFolder != 0) {
        unsigned length = hbStrlen(subFolder);
        if (length != 0) {
            joinPath(folder, subFolder, path);
            joinPath(subFolder, noText, prefix);
        }
    }
    DIR *directory = opendir(path.c_str());
    if (directory == 0) {
        if (trace.isEnabled(64))
            trace.debug(cannotOpenFolderText, path.c_str());
    } else {
        if (trace.isEnabled(64))
            trace.debug(directoryText, path.c_str());
        while (true) {
            dirent *entry = readdir(directory);
            if (entry == 0)
                break;
            const char *name = entry->d_name;
            if (isVCardFile(name)) {
                CHBString fileName(prefix);
                trace.info(fileNameText, name);
                fileName += name;
                names.append(fileName);
            }
        }
        closedir(directory);
    }
}

void CVCardExchangePresCtrl::updateFileNames(int storage, const CHBString &path)
{
    CVCardFileNames names(20);
    listVCardFiles(path.c_str(), parentFolderText, names);
    listVCardFiles(path.c_str(), 0, names);
    m_fileCounts.replace(storage, names.count());
    switch (storage) {
    case STORAGE_USB:
        m_commandHandler->setUSBFileNames(names);
        break;
    case STORAGE_SD_CARD_LEFT:
        m_commandHandler->setSdCardLeftFileNames(names);
        break;
    case STORAGE_SD_CARD_RIGHT:
        m_commandHandler->setSdCardRightFileNames(names);
        break;
    }
}
