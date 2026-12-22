/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV12CGrammarFile=0x0986d5b8 _ZN12CGrammarFileD0Ev=0x08e5b768 _ZN12CGrammarFileD1Ev=0x08e5b730 _ZN16CGrammarFileBaseD2Ev=0x0809b45c _ZdlPv=0x0807e414 ferror=0x0804ae10 feof=0x08049be8 fclose=0x0804b98c _ZN12CGrammarNameC1ERKS_=0x08078b38 */
#pragma interface

struct FILE;
extern "C" int ferror(FILE *file);
extern "C" int feof(FILE *file);
extern "C" int fclose(FILE *file);

class CGrammarFileBase {
public:
    virtual ~CGrammarFileBase();
};

class CGrammarFile : public CGrammarFileBase {
public:
    virtual ~CGrammarFile();
    int isReadable() const __asm__("FUN_08e5b7f0");

private:
    FILE *m_file;
};

CGrammarFile::~CGrammarFile()
{
    if (m_file)
        fclose(m_file);
}

int CGrammarFile::isReadable() const
{
    int ok = 0;
    if (m_file && !ferror(m_file) && !feof(m_file))
        ok = 1;
    return ok;
}

class CGrammarName {
public:
    CGrammarName(const CGrammarName &name);

private:
    const char *m_text;
};

class CGrammarDate {
public:
    int isSet() const __asm__("FUN_0807a160");

private:
    unsigned short m_0[3];
};

class CGrammarFileHeader {
public:
    int isEmpty() const __asm__("FUN_08e5b8b4");

private:
    CGrammarDate m_dates[3];
    const int *m_comment;
};

int CGrammarFileHeader::isEmpty() const
{
    int empty = 0;
    if (m_comment[3] == 0 && !m_dates[0].isSet() && !m_dates[1].isSet() && !m_dates[2].isSet())
        empty = 1;
    return empty;
}

class CGrammarSource {
public:
    CGrammarName name() const __asm__("FUN_08e728d8");
};

class CGrammarSession {
public:
    CGrammarName name() const __asm__("FUN_08e5b9dc");

private:
    int m_0[3];
    CGrammarSource m_source;
};

CGrammarName CGrammarSession::name() const
{
    return m_source.name();
}
