/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringD1Ev=0x08077774 _ZplRK9CHBStringS1_=0x0806a180 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN12CGrammarFileC1ERK9CHBStringi=0x08e5b6d8 _ZN12CGrammarFileD1Ev=0x08e5b730 _ZN16CGrammarCompilerC1Ev=0x08e5ba3c _ZN16CGrammarCompilerD1Ev=0x08e5ba68 _ZN14CGrammarReaderC1ER12CGrammarFileR16CGrammarCompiler=0x08e5cf34 _ZN14CGrammarReaderD1Ev=0x08e5cf08 _ZN15CGrammarVersionD1Ev=0x08084da2 strncpy=0x0804b1ac strcpy=0x08048cd0 */
#define CHBSTRING_CAPACITY_CTOR
#include "CHBString.h"

extern "C" char *strncpy(char *target, const char *source, unsigned size);
extern "C" char *strcpy(char *target, const char *source);

extern const char pathSeparator[] __asm__("s_0986d554");
extern const char grammarPrefix[] __asm__("s_0986d558");
extern const char grammarSuffix[] __asm__("s_0986d560");
extern char loadedGrammarPath[] __asm__("d_09d113ac");

class CGrammarFile {
public:
    CGrammarFile(const CHBString &path, int mode);
    ~CGrammarFile();
    int isReadable() const __asm__("FUN_08e5b7f0");

private:
    int m_0[3];
};

class CGrammarVersion {
public:
    ~CGrammarVersion();

    unsigned short m_major;
    unsigned short m_minor;
    int m_4;
};

inline int isAtLeast(int major, const CGrammarVersion &version)
{
    return major >= version.m_major;
}

inline int isNewer(int major, const CGrammarVersion &version)
{
    return major > version.m_major;
}

inline int isSameMajor(int major, const CGrammarVersion &version)
{
    return major == version.m_major;
}

inline int hasMinor(int minor, const CGrammarVersion &version)
{
    return minor >= version.m_minor;
}

inline int succeeded(int result)
{
    return result;
}

class CGrammarFileHeader {
public:
    int isEmpty() const __asm__("FUN_08e5b8b4");
    CGrammarVersion version() const __asm__("FUN_08e5b904");
    CGrammarVersion newestVersion() const __asm__("FUN_08e5b928");
};

class CGrammar {
public:
    virtual ~CGrammar();
};

class CGrammarCompiler {
public:
    CGrammarCompiler();
    ~CGrammarCompiler();
    CGrammarFileHeader *header() __asm__("FUN_08e5baf4");
    CGrammar *takeGrammar() __asm__("FUN_08e5bae0");

private:
    int m_0[8];
};

class CGrammarReader {
public:
    CGrammarReader(CGrammarFile &file, CGrammarCompiler &compiler);
    ~CGrammarReader();
    int read() __asm__("FUN_08e5d8b0");

private:
    int m_0[30];
};

void resetGrammarSymbols() __asm__("FUN_08e5db78");

struct SGrammarVersions {
    int m_major;
    int m_minor;
};

class CSpeechStatus {
public:
    void set(int status) __asm__("FUN_08e5a7e0");

private:
    int m_0[2];
};

class CSpeechGrammar {
public:
    int load(const char *directory, const char *language, const SGrammarVersions *versions) __asm__("FUN_08e5a7f8");

private:
    int m_0[2];
    CSpeechStatus m_status;
    int m_16[2];
    CGrammar *m_grammar;
    char *m_directory;
    char *m_language;
};

int CSpeechGrammar::load(const char *directoryName, const char *languageName, const SGrammarVersions *versions)
{
    int status = 0;
    CHBString directory(directoryName);
    CHBString language(languageName);
    if (language.length() == 0)
        status = 2;
    else if (succeeded(directory != CHBString(m_directory) || language != CHBString(m_language))) {
        CHBString path(64u);
        path.append(directory);
        if (directory.length() != 0)
            path.append(pathSeparator);
        path.append(grammarPrefix);
        path.append(language + CHBString(grammarSuffix));
        strncpy(loadedGrammarPath, path.c_str(), 64);
        CGrammarFile file(path, 1);
        if (!file.isReadable())
            status = 2;
        else {
            resetGrammarSymbols();
            CGrammarCompiler compiler;
            CGrammarReader reader(file, compiler);
            if (!reader.read())
                status = 3;
            else {
                const CGrammarFileHeader *header = compiler.header();
                if (header->isEmpty())
                    status = 9;
                else {
                    int ok = isAtLeast(versions->m_major, header->version())
                        && !isNewer(versions->m_major, header->newestVersion());
                    if (!ok)
                        status = 7;
                    else if (versions->m_minor != -1) {
                        ok = isSameMajor(versions->m_major, header->version())
                            && hasMinor(versions->m_minor, header->version());
                        if (!ok)
                            status = 8;
                    }
                    if (ok) {
                        CGrammar *grammar = compiler.takeGrammar();
                        if (grammar) {
                            if (m_grammar) {
                                delete m_grammar;
                                delete[] m_directory;
                                delete[] m_language;
                            }
                            m_grammar = grammar;
                            m_directory = new char[directory.length() + 1];
                            strcpy(m_directory, directory.c_str());
                            m_language = new char[language.length() + 1];
                            strcpy(m_language, language.c_str());
                        }
                    }
                }
            }
        }
    }
    m_status.set(status);
    if (status == 0)
        return 1;
    return 0;
}
