/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN13CLwtSDSFileIOC1Ev=0x08f238a4 _ZN19CLwtSDSOptionStringC1EPKccci=0x08f204fc _ZN19CLwtSDSOptionStringD1Ev=0x08f2056c opendir=0x0804ba88 readdir=0x08049f4c closedir=0x0804cee0 fopen=0x0804b778 fclose=0x0804b98c feof=0x08049be8 fgetc=0x0804bf04 fseek=0x0804ab8c memset=0x0804b7cc */
#include "CLwtSDSFileIO.h"
#include "CLwtSDSFileHeader.h"
#include "CLwtSDSOptionString.h"
#include "lwtTracing.h"

extern "C" {
DIR *opendir(const char *path);
SLwtDirectoryEntry *readdir(DIR *directory);
int closedir(DIR *directory);
void *memset(void *data, int value, unsigned size);
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *file);
int feof(FILE *file);
int fgetc(FILE *file);
int fseek(FILE *file, long offset, int origin);
}

struct SNavPaths {
    int m_0[6];
    const char *m_root;
};

extern const SNavPaths navPaths __asm__("d_09874a68");
extern const char sdsDirectory[] __asm__("s_0992266c");
extern const char temporaryName[] __asm__("s_09922674");
extern const char fileStillOpen[] __asm__("s_09922680");
extern const char writeMode[] __asm__("s_099226bc");
extern const char invalidName[] __asm__("s_09922780");
extern const char hexFormat[] __asm__("s_099227c4");
int formatText(char *text, const char *format, ...) __asm__("FUN_08e85900");
extern const char readFileStillOpen[] __asm__("s_099226c0");
extern const char pathSeparator[] __asm__("s_09922704");
extern const char readMode[] __asm__("s_09922708");
extern const char emptyText[] __asm__("d_09922710");
extern const char pathFormat[] __asm__("s_09922714");
extern const char nameFormat[] __asm__("s_0992271c");
extern const char filePathFormat[] __asm__("s_09922720");
extern const char directoryNotFound[] __asm__("s_09922728");
extern const char levelPrefix[] __asm__("s_099227c8");
extern const char nameSeparator[] __asm__("s_099227cc");
extern const char numberSeparator[] __asm__("s_099227d0");
extern const char languagePrefix[] __asm__("s_099227d4");

static inline int isSet(const void *pointer)
{
    return pointer != 0;
}

static inline int isType(int type, int expected)
{
    return type == expected;
}

static inline const char *getColumnText(const CISLitColumns &location, int column)
{
    return location.m_columns[column].m_text;
}

CLwtSDSFileIO::CLwtSDSFileIO()
{
    m_file = 0;
    m_type = 0;
    m_subType = 0;
    m_directory[0] = 0;
    m_root[0] = 0;
    m_subDirectory[0] = 0;
    m_name[0] = 0;
    m_fileName[0] = 0;
    m_defaultName[0] = 0;
    m_directoryHandle = 0;
    CLwtSDSOptionString path(sdsDirectory, 1, 1, 0);
    copyLitText(m_directory, path.getText(), sizeof m_directory);
    path.append(temporaryName);
    copyLitText(m_defaultName, path.getText(), NameSize);
    copyLitText(m_root, navPaths.m_root, sizeof m_root);
}

const char *CLwtSDSFileIO::getFileExtension(unsigned format)
{
    if (format < CLwtSDSFileHeader::FormatAmount)
        return lwtSDSFormats[format].m_title;
    return 0;
}

int CLwtSDSFileIO::openFile()
{
    int isOpen = 0;
    if (m_file) {
        lwtTrace(lwtTraceInfo, fileStillOpen);
        fclose(m_file);
        m_file = 0;
    }
    m_file = fopen(*m_fileName ? m_fileName : m_defaultName, writeMode);
    if (m_file)
        isOpen = 1;
    return isOpen;
}

int CLwtSDSFileIO::openFileForRead(const char *name, const char *directory)
{
    int isOpen = 0;
    if (name) {
        if (m_file) {
            lwtTrace(lwtTraceInfo, readFileStillOpen);
            fclose(m_file);
            m_file = 0;
        }
        CLwtSDSOptionString path(0, 1, 1, 0);
        path.append(m_directory);
        if (directory) {
            path.append(directory);
            path.append(pathSeparator);
        }
        path.append(name);
        m_file = fopen(path.getText(), readMode);
        if (m_file)
            isOpen = 1;
    }
    return isOpen;
}

int CLwtSDSFileIO::read(char *buffer, int size)
{
    int isComplete = 0;
    if (isSet(m_file) & isSet(buffer)) {
        char *position = buffer;
        char *end = buffer + size;
        while (!feof(m_file) && position < end)
            *position++ = fgetc(m_file);
        isComplete = position - buffer == size;
    }
    return isComplete;
}

int CLwtSDSFileIO::readAt(int offset, char *buffer, int size)
{
    int isComplete = 0;
    if (isSet(m_file) & isSet(buffer)) {
        fseek(m_file, offset, 0);
        isComplete = read(buffer, size);
    }
    return isComplete;
}

void CLwtSDSFileIO::setFileName(const char *name)
{
    copyLitText(m_fileName, name, NameSize);
}

int CLwtSDSFileIO::isReadable(const char *path)
{
    int isExisting = 0;
    FILE *file = fopen(path, readMode);
    if (file) {
        isExisting = 1;
        fclose(file);
    }
    return isExisting;
}

int CLwtSDSFileIO::buildPath(char *path, int size, int hasFileName)
{
    int isBuilt = 0;
    if (path) {
        char *end = path + size;
        char *position = path;
        position += navPrint(position, end - position, pathFormat, m_directory, m_subDirectory, *m_subDirectory ? pathSeparator : emptyText);
        *position = 0;
        if (hasFileName) {
            position += navPrint(position, end - position, nameFormat, m_name);
            *position = 0;
        }
        isBuilt = 1;
    }
    return isBuilt;
}

int CLwtSDSFileIO::isExisting()
{
    char path[PathSize];
    int isExisting = 0;
    if (m_name[0] && buildPath(path, sizeof path, 1) && isReadable(path))
        isExisting = 1;
    return isExisting;
}

const char *CLwtSDSFileIO::findFile(const char *name)
{
    char *position = m_fileName;
    navPrint(m_fileName, NameSize, filePathFormat, m_root, name);
    while (*position) {
        if (*position == '\\')
            *position = '/';
        position++;
    }
    return isReadable(m_fileName) ? m_fileName : 0;
}

void CLwtSDSFileIO::buildFileName()
{
    buildPath(m_fileName, NameSize, 1);
}

inline void CLwtSDSFileIO::closeDirectory()
{
    if (m_directoryHandle)
        closedir(m_directoryHandle);
    m_directoryHandle = 0;
}

const char *CLwtSDSFileIO::getFirstFilename()
{
    char path[PathSize];
    const char *name = 0;
    if (buildPath(path, sizeof path, 0)) {
        m_directoryHandle = opendir(path);
        if (m_directoryHandle && (m_entry = readdir(m_directoryHandle)))
            name = m_entry->m_name;
        else
            closeDirectory();
    }
    if (!name)
        lwtTrace(lwtTraceInfo, directoryNotFound, path);
    return name;
}

int CLwtSDSFileIO::getDirectoryType(int column)
{
    int type = 0;
    switch (column) {
    case 1:
        type = 1;
        break;
    case 2:
    case 29:
        type = 6;
        break;
    case 3:
    case 30:
        type = 2;
        break;
    case 4:
        type = 517;
        break;
    case 5:
    case 31:
        type = 127;
        break;
    case 6:
        type = 16;
        break;
    case 24:
        type = 3;
        break;
    case 25:
    case 28:
        type = 127;
        break;
    case 26:
    case 32:
        type = 4;
        break;
    case 27:
    case 33:
        type = 5;
        break;
    }
    return type;
}

static inline int isDigit(char c)
{
    return c >= '0' && c <= '9';
}

static inline int isUpper(char c)
{
    return c >= 'A' && c <= 'Z';
}

static inline int isEmpty(const char *text)
{
    return text == 0 || *text == 0;
}

int CLwtSDSFileIO::convertLocationName(const char *name, char *text)
{
    int result = 1;
    if (isSet(name) & isSet(text)) {
        memset(text, 0, 4);
        if (isEmpty(name)) {
            lwtTrace(lwtTraceInfo, invalidName);
            result = 0;
        } else {
            int from = 0;
            int to = 0;
            for (char c = name[from]; c; c = name[++from]) {
                if (isDigit(c) | isUpper(c) || (c >= 'a' && c <= 'z')) {
                    text[to++] = c;
                } else {
                    formatText(text + to, hexFormat, (unsigned char)c);
                    to += 3;
                }
            }
            text[to] = 0;
        }
    }
    return result;
}

int CLwtSDSFileIO::setLocation(const CISLitColumns &location, const char *extension, const char *language, int number)
{
    int isValid = 0;
    m_type = getDirectoryType(location.m_type);
    CLwtSDSOptionString path(emptyText, 1, 1, 0);
    m_subDirectory[0] = 0;
    m_name[0] = 0;
    if (m_type) {
        if (isType(m_type, DirectoryCity) | isType(m_type, DirectoryCityStreets)) {
            isValid = 1;
        } else if (location.m_level > 0) {
            isValid = 1;
            path.append(levelPrefix);
            path.append(location.m_level);
            for (unsigned short i = 2; i < (int)location.m_type; i++) {
                const char *name = getColumnText(location, i);
                if (*name) {
                    char text[120];
                    m_subType = getDirectoryType(i);
                    if (m_subType && convertLocationName(name, text)) {
                        path.append(pathSeparator);
                        path.append(m_subType);
                        path.append(nameSeparator);
                        path.append(text);
                    } else {
                        isValid = 0;
                    }
                }
            }
        }
        if (isValid) {
            path.append(emptyText);
            copyLitText(m_subDirectory, path.getText(), DirectorySize);
            if (extension) {
                CLwtSDSOptionString name(emptyText, 1, 1, 0);
                name.append(m_type);
                if (number) {
                    name.append(numberSeparator);
                    name.append(number);
                }
                if (language) {
                    name.append(nameSeparator);
                    name.append(languagePrefix);
                    name.append(language);
                }
                name.append(extension);
                copyLitText(m_name, name.getText(), FileSize);
            }
        }
    }
    return isValid;
}
