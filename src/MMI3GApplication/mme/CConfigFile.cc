/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 d_09a31390=0x09a31390 _Znaj=0x0807e760 strcasecmp=0x0804a764 strcmp=0x0804bcd4 fgets=0x080497a4 feof=0x08049be8 fopen=0x0804b778 fclose=0x0804b98c _ZN10CConfigKeyC1Ev=0x083eb4b8 _ZN10CConfigKeyD1Ev=0x083eb4d8 _ZN14CConfigSectionC1Ev=0x083eb578 _ZN14CConfigSectionD1Ev=0x083eb598 */
#include "CConfigFile.h"
#include "CHBTrace.h"

extern "C" {
int strcasecmp(const char *a, const char *b);
int strcmp(const char *a, const char *b);
char *fgets(char *buffer, int size, FILE *file);
int feof(FILE *file);
FILE *fopen(const char *name, const char *mode);
int fclose(FILE *file);
}

extern const CHBTraceInfo configFileTrace __asm__("d_09cdab28");

extern const char sComment[] __asm__("s_0950040c");
extern const char sKeyFound[] __asm__("s_09500420");
extern const char sNoKeyFound[] __asm__("s_09500440");
extern const char sTrue[] __asm__("s_09500464");
extern const char sFalse[] __asm__("s_0950046c");
extern const char sKeyHasValue[] __asm__("s_09500474");
extern const char sNullPointer[] __asm__("s_09500490");
extern const char sSectionEnd[] __asm__("s_095004a0");
extern const char sAssign[] __asm__("s_095004a4");
extern const char sKeyValue[] __asm__("s_095004a8");
extern const char sReadMode[] __asm__("s_095004bc");
extern const char sSection[] __asm__("s_095004c0");

void truncateAt(CHBString &text, const CHBStringIterator &at) __asm__("FUN_08078750");
CHBString &lastValue(CConfigValueList &values) __asm__("FUN_080e4a84");

static inline int isGiven(const void *p) { return p != 0; }

enum { LINE_SIZE = 1024 };

void CConfigFile::readLine(FILE *file)
{
    m_line.truncate(0);
    while (fgets(m_buffer, LINE_SIZE, file)) {
        m_line += m_buffer;
        CHBStringIterator comment = m_line.find(sComment);
        truncateAt(m_line, comment);
        m_line.trim();
        if (m_line.length())
            break;
    }
}

int CConfigFile::indexOf(const CConfigSection &section, const char *key) const
{
    int index = -1;
    for (int i = 0; i < section.m_keys.count(); i++) {
        if (!strcasecmp(section.m_keys[i].m_name.c_str(), key)) {
            index = i;
            break;
        }
    }
    return index;
}

const CConfigValueList *CConfigFile::getKeyValues(const char *section, const char *key) const
{
    CHBTrace trace(&configFileTrace);
    if (isGiven(section) & isGiven(key)) {
        int index = -1;
        int i;
        for (i = 0; i < m_sections.count(); i++) {
            if (!strcasecmp(m_sections[i].m_name.c_str(), section)) {
                index = indexOf(m_sections[i], key);
                break;
            }
        }
        if (index >= 0) {
            trace.info(sKeyFound, m_sections[i].m_name.c_str(), key);
            return &m_sections[i].m_keys[index].m_values;
        }
        trace.info(sNoKeyFound, m_sections[i].m_name.c_str(), key);
    }
    return 0;
}

int CConfigFile::keyHasValue(const char *section, const char *key, const char *value) const
{
    int found = 0;
    CHBTrace trace(&configFileTrace);
    if (isGiven(section) & isGiven(key) && value) {
        const CConfigValueList *values = getKeyValues(section, key);
        if (values) {
            for (int i = 0; i < values->count(); i++) {
                if (!strcmp(value, (*values)[i].c_str()))
                    found = 1;
            }
        }
        trace.info(sKeyHasValue, section, key, value, found ? sTrue : sFalse);
    } else {
        trace.warning(sNullPointer);
    }
    return found;
}

void CConfigFile::readSection(FILE *file, CConfigSection &section)
{
    CHBTrace trace(&configFileTrace);
    for (;;) {
        CHBStringIterator position;
        CConfigKey key;
        readLine(file);
        if (!m_line.length())
            break;
        if (m_line.charAt(0) == '[' && m_line.find(sSectionEnd) != m_line.end())
            break;
        position = m_line.find(sAssign);
        if (position == m_line.end())
            continue;
        key.m_name = m_line.left(position);
        key.m_name.trim();
        position++;
        int index = indexOf(section, key.m_name.c_str());
        if (index < 0) {
            section.m_keys.append(key);
            index = section.m_keys.count() - 1;
        }
        section.m_keys[index].m_values.append(m_line.mid(position));
        lastValue(section.m_keys[index].m_values).trim();
        trace.info(sKeyValue, section.m_keys[index].m_name.c_str(), lastValue(section.m_keys[index].m_values).c_str());
    }
}

int CConfigFile::load()
{
    CHBTrace trace(&configFileTrace);
    CConfigSection section;
    if (!m_fileName)
        return 1;
    FILE *file = fopen(m_fileName, sReadMode);
    if (!file)
        return 1;
    m_line.reserve(LINE_SIZE);
    m_buffer = new char[LINE_SIZE];
    if (lineCapacity() < LINE_SIZE || !m_buffer) {
        fclose(file);
        return 2;
    }
    int needsLine = 1;
    CHBStringIterator position;
    while (!feof(file)) {
        if (needsLine)
            readLine(file);
        needsLine = 1;
        if (!m_line.length())
            break;
        if (m_line.charAt(0) == '[') {
            position = m_line.find(sSectionEnd);
            if (position == m_line.end())
                continue;
            truncateAt(m_line, position);
            position = m_line.begin();
            position++;
            section.m_name = m_line.mid(position);
            trace.info(sSection, section.m_name.c_str());
            if (section.m_name.length()) {
                m_sections.append(section);
                readSection(file, m_sections.last());
                needsLine = 0;
            }
        }
    }
    fclose(file);
    return 0;
}
