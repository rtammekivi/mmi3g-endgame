/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringD1Ev=0x08609ae0 _ZN11CSWByteListC1Ev=0x08085636 _ZN11CSWByteListD1Ev=0x0808588c */
#include "CSWSecureSilicon.h"
#include "CHBTrace.h"
#include "CSWFile.h"
#include "CSWString.h"

struct CSWFlashGeometry {
    int m_width;
    int m_interleave;
    int m_total;
    int m_chipWidth;
};

struct CSWProcessMap {
    int m_0[2];
    char m_path[264];
};

struct dirent {
    int m_0[5];
    char d_name[1];
};

struct DIR;
struct CSWKeyData {
    char m_data[128];
};

struct CSWFlashInfo {
    int m_0[2];
    long long m_address;
    unsigned m_size;
    unsigned short m_interleave;
    unsigned short m_chipWidth;
    int m_24[18];
};

int *errnoLocation() __asm__("FUN_0804acc0");
int devctl(int file, int command, void *data, int size, int *info) __asm__("FUN_086e8bdc");
int openFile(const char *path, int flags, int mode) __asm__("FUN_086e86f4");
int closeFile(int file) __asm__("FUN_086e8aac");
int killProcess(int process, int signal) __asm__("FUN_0804a80c");
int unmapMemory(void *memory, unsigned size) __asm__("FUN_0804c16c");
char *errorText(int error) __asm__("FUN_080491bc");
void printError(const char *text) __asm__("FUN_080499f0");
int formatText(char *text, const char *format, ...) __asm__("FUN_0804bf58");
char *appendText(char *text, const char *other) __asm__("FUN_08048cd0");
char *findLast(const char *text, int character) __asm__("FUN_0804a550");
int compareText(const char *a, const char *b) __asm__("FUN_0804bcd4");
int parseNumber(const char *text, char **end, int base) __asm__("FUN_08049dfc");
void *copyMemory(void *to, const void *from, unsigned size) __asm__("FUN_08049910");
DIR *openDirectory(const char *path) __asm__("FUN_086e8e54");
dirent *readDirectory(DIR *directory) __asm__("FUN_08049f4c");
int closeDirectory(DIR *directory) __asm__("FUN_086e8f84");
void flashcfg_setup() __asm__("FUN_089f7020");
void *fillMemory(void *memory, int value, unsigned size) __asm__("FUN_0804b7cc");
void *mapDevice(void *address, unsigned size, int protection, int flags, long long physical) __asm__("FUN_0804b120");

extern CSWFlashGeometry s_geometry __asm__("d_09a504f0");
extern CSWByteList s_key __asm__("d_09ce49f8");
extern const CSWKeyData s_expectedKey __asm__("d_095bfe34");
extern const short *const s_characterTypes __asm__("d_09a610f0");
extern const CHBTraceInfo s_trace __asm__("d_09ce4a0c");
extern const char s_flashDriver[] __asm__("s_095bfd2c");
extern const char s_noProcess[] __asm__("s_095bfd3c");
extern const char s_noProcessText[] __asm__("s_095bfd70");
extern const char s_flashDevice[] __asm__("s_095bfda4");
extern const char s_open[] __asm__("s_095bfdb0");
extern const char s_geometryFailed[] __asm__("s_095bfdb8");
extern const char s_mapFailed[] __asm__("s_095bfdd8");
extern const char s_lockFailed[] __asm__("s_095bfdf0");
extern const char s_sendSignal[] __asm__("s_095bfccc");
extern const char s_addressSpace[] __asm__("s_095bfce0");
extern const char s_processes[] __asm__("s_095bfce8");
extern const char s_devctl[] __asm__("s_095bfcf0");
extern const char s_empty[] __asm__("d_095bfd08");
extern const char s_openDirectory[] __asm__("s_095bfd0c");
extern const char s_readDirectory[] __asm__("s_095bfd24");
extern const char s_text[] __asm__("s_095bfdd4");
extern const char s_cachedContent[] __asm__("s_095bff18");
extern const char s_simulateFile[] __asm__("s_095bff40");
extern const char s_simulated[] __asm__("s_095bff68");
extern const char s_wrongSize[] __asm__("s_095bff78");
extern const char s_content[] __asm__("s_095bff90");
extern const char s_checkFailed[] __asm__("s_095bffb4");
extern const char s_retry[] __asm__("s_095bffe8");
extern const char s_givingUp[] __asm__("s_095c0004");

void CSWSecureSilicon::selectAddresses()
{
    if (s_geometry.m_interleave == 1) {
        m_unlockAddress1 = 0xaaa;
        m_unlockAddress2 = 0x555;
    } else {
        m_unlockAddress1 = 0x555;
        m_unlockAddress2 = 0x2aa;
    }
    m_unlockAddress1 *= s_geometry.m_width;
    m_unlockAddress2 *= s_geometry.m_width;
}

void CSWSecureSilicon::unmap()
{
    CHBTrace trace(&s_trace);
    if (m_process != -1) {
        trace.info(s_sendSignal);
        killProcess(m_process, 17);
        m_process = -1;
    }
    if (m_memory != reinterpret_cast<char *>(-1)) {
        unmapMemory(m_memory, m_size);
        m_memory = reinterpret_cast<char *>(-1);
    }
    if (m_flash != -1) {
        closeFile(m_flash);
        m_flash = -1;
    }
}

CHBString CSWSecureSilicon::processName(const char *process, const char *prefix)
{
    CHBTrace trace(&s_trace);
    CSWProcessMap map;
    char path[256];
    formatText(path, s_addressSpace, s_processes, process);
    int file = openFile(path, 0, 0);
    int error = devctl(file, 0x40100803, &map, sizeof map, 0);
    if (error) {
        if (trace.isEnabled(64))
            trace.debug(s_devctl, errorText(error), path);
        return CHBString(s_empty);
    }
    char name[256];
    name[0] = 0;
    appendText(name, prefix);
    appendText(name, findLast(map.m_path, '/') + 1);
    closeFile(file);
    return CHBString(name);
}

int CSWSecureSilicon::findProcess(const char *name)
{
    CHBTrace trace(&s_trace);
    DIR *directory = openDirectory(s_processes);
    if (!directory) {
        trace.error(s_openDirectory, s_processes, errorText(*errnoLocation()));
        return -1;
    }
    int process = -1;
    char prefix[256];
    *errnoLocation() = 0;
    dirent *entry;
    while ((entry = readDirectory(directory)) != 0) {
        int digit = s_characterTypes[entry->d_name[0]] & 32;
        if (digit) {
            CHBString text = processName(entry->d_name, prefix);
            if (text.length() && compareText(name, text.c_str()) == 0) {
                process = parseNumber(entry->d_name, 0, 10);
                break;
            }
            *errnoLocation() = 0;
        }
    }
    if (*errnoLocation()) {
        printError(s_readDirectory);
        return -1;
    }
    closeDirectory(directory);
    return process;
}

bool CSWSecureSilicon::readFlash(CSWByteList &key, CHBString &error)
{
    CHBTrace trace(&s_trace);
    key.clear();
    key.squeeze();
    error = s_empty;
    if (s_key.count() == 128) {
        key = s_key;
        if (trace.isEnabled(64)) {
            unsigned char first = key[0];
            unsigned char second = key[1];
            unsigned char third = key[2];
            unsigned char fourth = key[3];
            trace.debug(s_cachedContent, first, second, third, fourth);
        }
        return true;
    }
    CSWFileReader reader;
    if (reader.exists(CSWString(s_simulateFile), 0)) {
        error = s_simulated;
        return false;
    }
    if (!map(error)) {
        unmap();
        return false;
    }
    selectAddresses();
    enter();
    char content[1024];
    unsigned size = s_geometry.m_chipWidth * 256;
    copyMemory(content, m_memory, size > sizeof content ? sizeof content : size);
    leave();
    unmap();
    for (unsigned i = 0; i < 128; i++) {
        key.append(char(content[i]));
        s_key.append(char(content[i]));
    }
    if (key.count() != 128) {
        s_key.clear();
        s_key.squeeze();
        CHBString text;
        text.format(s_wrongSize, key.count());
        error.append(text);
        trace.error(s_text, text.c_str());
        return false;
    }
    if (trace.isEnabled(64)) {
        unsigned char first = key[0];
        unsigned char second = key[1];
        unsigned char third = key[2];
        unsigned char fourth = key[3];
        trace.debug(s_content, first, second, third, fourth);
    }
    return true;
}

bool CSWSecureSilicon::read(CSWByteList &key, CHBString &error)
{
    CHBTrace trace(&s_trace);
    if (readFlash(key, error)) {
        CSWKeyData expected;
        copyMemory(&expected, &s_expectedKey, sizeof expected);
        CSWByteList reference;
        reference.insert(0, sizeof expected, expected.m_data);
        if (key == reference)
            return true;
        trace.error(s_checkFailed);
        for (signed char i = 0; i < 2; i++) {
            trace.info(s_retry, i + 1);
            s_key.clear();
            key.clear();
            if (readFlash(key, error) && key == reference)
                return true;
        }
        trace.error(s_givingUp);
        return false;
    }
    return false;
}

bool CSWSecureSilicon::map(CHBString &error)
{
    CHBTrace trace(&s_trace);
    m_process = findProcess(s_flashDriver);
    if (m_process == -1) {
        trace.error(s_noProcess);
        error.append(s_noProcessText);
    }
    m_flash = openFile(s_flashDevice, 0, 0);
    if (m_flash == -1) {
        printError(s_open);
        error.append(s_open);
        return false;
    }
    CSWFlashInfo info;
    fillMemory(&info, 0, sizeof info);
    int result = devctl(m_flash, 0xc0600914, &info, sizeof info, 0);
    if (result) {
        CHBString text;
        text.format(s_geometryFailed, errorText(result));
        trace.error(s_text, text.c_str());
        error.append(text);
        return false;
    }
    s_geometry.m_width = info.m_interleave * info.m_chipWidth;
    s_geometry.m_chipWidth = info.m_chipWidth;
    s_geometry.m_interleave = info.m_interleave;
    s_geometry.m_total = s_geometry.m_width;
    flashcfg_setup();
    m_size = info.m_size > 0x40000 ? 0x40000 : info.m_size;
    m_memory = static_cast<char *>(mapDevice(0, m_size, 0xb00, 0, info.m_address));
    if (m_memory == reinterpret_cast<char *>(-1)) {
        trace.error(s_mapFailed);
        error.append(s_mapFailed);
        return false;
    }
    result = devctl(m_flash, 0x800c0911, 0, 0, 0);
    if (result) {
        CHBString text;
        text.format(s_lockFailed, errorText(result));
        trace.error(s_text, text.c_str());
        error.append(text);
        return false;
    }
    return true;
}

