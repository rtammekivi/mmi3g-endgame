/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: fclose=0x0804b98c fopen=0x0804b778 fread=0x0804b5d4 fseek=0x0804ab8c stat=0x0804c55c strlen=0x0804cc08 strncpy=0x0804b1ac */
#include "CPhonemeTable.h"

extern const char available[] __asm__("s_09485aa8");
extern const char notFound[] __asm__("s_09485ab4");
extern const char searchFileText[] __asm__("s_09485ac0");
extern const char readMode[] __asm__("s_09485ad4");
extern const char cannotOpen[] __asm__("s_09485ad8");
extern const char cannotSeek[] __asm__("s_09485b08");
extern const char cannotRead[] __asm__("s_09485b44");
extern const char bytesRead[] __asm__("s_09485b70");
extern const char noHeader[] __asm__("s_09485c50");
extern const char wrongByteOrder[] __asm__("s_09485c6c");
extern const char prepared[] __asm__("s_09485ca0");
extern const char noText[] __asm__("s_09485ce0");

struct FILE;

struct SFileStatus {
    int m_0[11];
    unsigned m_mode;
    int m_48[6];
};

extern const char *defaultFileName __asm__("d_09874aa8");

extern "C" unsigned strlen(const char *text);
extern "C" char *strncpy(char *target, const char *source, unsigned size);
extern "C" int stat(const char *name, SFileStatus *status);
extern "C" FILE *fopen(const char *name, const char *mode);
extern "C" int fseek(FILE *file, long offset, int origin);
extern "C" unsigned fread(void *buffer, unsigned size, unsigned count, FILE *file);
extern "C" int fclose(FILE *file);

void CPhonemeTable::searchFile()
{
    struct SFileStatus status;
    strncpy(m_fileName, defaultFileName, sizeof(m_fileName) - 1);
    m_state = NOT_FOUND;
    if (!stat(m_fileName, &status) && (status.m_mode & 0xf000) == 0x8000)
        m_state = FOUND;
    secInfo.print(searchFileText, m_fileName, m_state == FOUND ? available : notFound);
}

int CPhonemeTable::load(void *buffer, unsigned size, int offset)
{
    int isInvalid = !buffer | !size;
    if (isInvalid)
        return 0;
    FILE *file = fopen(m_fileName, readMode);
    if (!file) {
        secWarning.print(cannotOpen, m_fileName);
        m_state = FAILED;
        return 0;
    }
    if (offset > 0 && fseek(file, offset, 0)) {
        secWarning.print(cannotSeek);
        m_state = FAILED;
        return 0;
    }
    m_bytesRead = 0;
    m_bytesRead = fread(buffer, 1, size, file);
    if (!m_bytesRead) {
        secWarning.print(cannotRead);
        m_state = FAILED;
    }
    fclose(file);
    secInfo.print(bytesRead, m_bytesRead, m_fileName);
    return 1;
}

int CPhonemeTable::prepare(const CPhonemeFileHeader *header, unsigned size)
{
    if (!header) {
        secWarning.print(noHeader);
        return 0;
    }
    if (header->m_byteOrder != 0x1020304) {
        secError.print(wrongByteOrder);
        return 0;
    }
    unsigned version = header->m_version;
    m_count = header->m_count;
    m_namesOffset = header->m_namesOffset;
    m_phonemesOffset = header->m_phonemesOffset;
    m_size = (header->m_size + 15) & ~15;
    secInfo.print(prepared, m_count, version, m_size);
    return 1;
}

const char *CPhonemeTable::name(int index) const
{
    if (index < 0 || index >= m_count)
        return noText;
    if (!m_entries || !m_text)
        return noText;
    return m_text + (m_entries[index] & 0xffffff);
}

const char *CPhonemeTable::phoneme(int index) const
{
    if (index < 0 || index >= m_count)
        return noText;
    if (!m_entries || !m_text)
        return noText;
    const char *text = m_text + (m_entries[index] & 0xffffff);
    return text + strlen(text) + 1;
}
