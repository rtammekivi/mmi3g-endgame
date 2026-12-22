/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdaPv=0x0807e79c _Znaj=0x0807e760 __get_errno_ptr=0x0804acc0 access=0x0804c620 fclose=0x0804b98c fopen=0x0804b778 mkdir=0x0804d110 strcpy=0x08048cd0 strncmp=0x0804b0cc */
#include "CHBDmsSqlServiceImpl.h"
#include "CHBTrace.h"

extern const CHBTraceInfo tiMakeDirectory __asm__("d_09cd8b68");
extern const CHBTraceInfo tiCheckExistensOfFile __asm__("d_09cd8b44");
extern const char directoryError[] __asm__("s_09486f74");
extern const char inMemory[] __asm__("s_09486f98");
extern const char updateMode[] __asm__("s_09486fe4");
extern const char noFile[] __asm__("s_09486fe8");
extern const char emptyPath[] __asm__("s_09487004");

enum { SQL_DIRECTORY_ERROR = 10 };

extern "C" int access(const char *path, int mode);
extern "C" int mkdir(const char *path, int mode);
extern "C" int *__get_errno_ptr();
extern "C" int strncmp(const char *a, const char *b, unsigned size);
extern "C" char *strcpy(char *to, const char *from);
extern "C" void *fopen(const char *path, const char *mode);
extern "C" int fclose(void *file);
void *operator new[](unsigned size) throw();

inline int isSlash(char letter)
{
    return (letter == '\\') | (letter == '/');
}

CHBSqlResult CHBDmsSqlServiceImpl::makeDirectory(const CHBString &path)
{
    CHBTrace trace(&tiMakeDirectory);
    CHBSqlResult result(SQL_OK);
    const char *name = path.c_str();
    if (path.length() && access(name, 1) && mkdir(name, 0777)) {
        result.set(SQL_DIRECTORY_ERROR);
        trace.info(directoryError, *__get_errno_ptr(), name);
    }
    return result;
}

CHBSqlResult CHBDmsSqlServiceImpl::makeDirectories(const CHBString &path)
{
    CHBSqlResult result(SQL_OK);
    char *text = const_cast<char *>(path.c_str());
    char *p;
    char previous = 0;
    for (p = text; *p;) {
        char letter = *p;
        if (isSlash(letter)) {
            int isEmpty = (p[1] == letter) | (p == text);
            if (isEmpty) {
                p++;
            } else if (previous != ':') {
                *p = 0;
                result = makeDirectory(CHBString(text));
                if (result.m_code)
                    break;
                *p = letter;
            }
        }
        previous = *p++;
    }
    return result;
}

CHBSqlResult CHBDmsSqlServiceImpl::makePath(const CHBString &file)
{
    CHBSqlResult result(SQL_OK);
    char *text = new char[file.length() + 1];
    strcpy(text, file.c_str());
    CHBString path(text);
    for (char *p = text; *p; p++) {
        if (isSlash(*p)) {
            *p = 0;
            if (!strncmp(inMemory, text, 9))
                path += p + 1;
        }
    }
    delete[] text;
    return makeDirectories(path);
}

int CHBDmsSqlServiceImpl::prepareAttach(const CHBString &file)
{
    CHBTrace trace(&tiCheckExistensOfFile);
    if (file.length()) {
        void *handle = fopen(file.c_str(), updateMode);
        if (!handle) {
            trace.info(noFile, file.c_str());
            return 0;
        }
        fclose(handle);
        return 1;
    }
    trace.info(emptyPath);
    return 0;
}
