/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: strcmp=0x0804bcd4 strlen=0x0804cc08 memset=0x0804b7cc */
#include "CLwtSDSFileHeader.h"
#include "CISLitText.h"
#include "lwtTracing.h"

extern "C" int strcmp(const char *first, const char *second);
extern "C" unsigned strlen(const char *text);
extern "C" void *memset(void *target, int value, unsigned size);
int decodeLatin1(const char *source, unsigned *target, unsigned size) __asm__("FUN_08e7e7dc");
int encodeUtf8Text(const unsigned *source, char *target, int size) __asm__("FUN_08e7e708");

static inline int isGiven(const char *text)
{
    return text != 0;
}

static inline int isPositive(int index)
{
    return index >= 0;
}

extern const char utf8Name[] __asm__("s_099221d8");
extern const char conversionFailed[] __asm__("s_099221e0");
extern const char headerFormat[] __asm__("s_0992220c");
extern const char sortFormat[] __asm__("s_0992221c");
extern const char orderFormat[] __asm__("s_09922228");
extern const char contentFormat[] __asm__("s_09922234");
extern const char noSelection[] __asm__("d_09922244");
extern const char selectionFormat[] __asm__("s_09922248");
extern const char separatorFormat[] __asm__("s_09922264");
extern const char parameterFormat[] __asm__("s_099221b8");
extern const char columnTag[] __asm__("s_099221c4");
extern const char columnFormat[] __asm__("s_099221cc");

const char *CLwtSDSFileHeader::getColumnTitle(unsigned column)
{
    if (column < ColumnTypeAmount)
        return lwtSDSColumns[column].m_texts[SLwtSDSColumnName::Title];
    return 0;
}

const char *CLwtSDSFileHeader::getOrderTitle(unsigned order)
{
    if (order < OrderAmount)
        return lwtSDSOrders[order].m_title;
    return 0;
}

const char *CLwtSDSFileHeader::getFileExtension() const
{
    if ((unsigned)m_format < FormatAmount)
        return lwtSDSFormats[m_format].m_title;
    return 0;
}

int CLwtSDSFileHeader::getFormatName(int format, char *name, int size) const
{
    int isKnown = 0;
    if ((isGiven(name) & isPositive(format)) && format < FormatAmount) {
        copyLitText(name, lwtSDSFormats[format].m_name, size);
        isKnown = 1;
    }
    return isKnown;
}

int CLwtSDSFileHeader::getColumnName(unsigned column, char *name, int size, int isTitle) const
{
    int isKnown = 0;
    if (column < ColumnTypeAmount) {
        if (copyLitText(name, lwtSDSColumns[column].m_texts[isTitle ? SLwtSDSColumnName::Title : SLwtSDSColumnName::Name], size))
            isKnown = 1;
    }
    return isKnown;
}

int CLwtSDSFileHeader::printColumn(int index, char *text, int size) const
{
    char name[256];
    int length = 0;
    if ((isGiven(text) & isPositive(index)) && index < ColumnAmount) {
        int column = m_columns[index];
        text[0] = 0;
        if (getColumnName(column, name, sizeof name, 1)) {
            if (m_isParameter[index])
                length = navPrint(text, size, parameterFormat, columnTag, index + 1, name);
            else
                length = navPrint(text, size, columnFormat, columnTag, index + 1, name);
        }
    }
    return length;
}

void CLwtSDSFileHeader::setOrder(const char *name)
{
    for (unsigned i = 0; i < OrderAmount; i++) {
        if (!compareLitText(name, lwtSDSOrders[i].m_name)) {
            m_order = i;
            i = OrderAmount;
        }
    }
}

void CLwtSDSFileHeader::setEncoding(const char *encoding)
{
    if (encoding) {
        if (!compareLitText(encoding, utf8Name, 5))
            m_encoding = 0;
    }
}

void CLwtSDSFileHeader::addColumn(int column, int isParameter)
{
    if (column != -1 && m_columnAmount < ColumnAmount) {
        m_isParameter[m_columnAmount] = isParameter;
        m_columns[m_columnAmount++] = column;
    }
}

int CLwtSDSFileHeader::getColumn(unsigned index) const
{
    int column = -1;
    if (index < m_columnAmount)
        column = m_columns[index];
    return column;
}

int CLwtSDSFileHeader::isParameter(unsigned index) const
{
    if (index < m_columnAmount)
        return m_isParameter[index];
    return 1;
}

int CLwtSDSFileHeader::findFormat(const char *name)
{
    int format = -1;
    if (name) {
        const SLwtSDSName *known = lwtSDSFormats;
        for (int i = 0; i < FormatAmount; i++) {
            if (!strcmp(name, (known++)->m_name))
                format = i;
        }
    }
    return format;
}

int CLwtSDSFileHeader::convertToUtf8(char *text, int size, char *buffer, int bufferSize)
{
    int length = 0;
    if (decodeLatin1(text, (unsigned *)buffer, (unsigned)bufferSize / 4) == -1
        || (length = encodeUtf8Text((const unsigned *)buffer, text, size)) == -1)
        lwtTrace(lwtTraceInfo, conversionFailed);
    return length;
}

const char *CLwtSDSFileHeader::getText()
{
    char buffer[BufferSize];
    char *const start = m_text;
    char *text = start;
    char *end = (char *)&m_amount;
    memset(start, 0, TextSize);
    if (getFormatName(m_format, buffer, sizeof buffer)) {
        int size = end - start;
        if (navPrint(start, size, headerFormat, buffer, m_version, utf8Name, m_language) > 0
            && convertToUtf8(start, size, buffer, sizeof buffer))
            text += strlen(start);
    }
    for (unsigned i = 0; i < m_columnAmount; i++) {
        int size = end - text;
        if (printColumn(i, text, size) && convertToUtf8(text, size, buffer, sizeof buffer))
            text += strlen(text);
    }
    if (m_sortColumn != -1) {
        int size = end - text;
        if (navPrint(text, size, sortFormat, getColumnTitle(m_sortColumn))
            && convertToUtf8(text, size, buffer, sizeof buffer))
            text += strlen(text);
    }
    if (m_order != -1) {
        int size = end - text;
        if (navPrint(text, size, orderFormat, getOrderTitle(m_order))
            && convertToUtf8(text, size, buffer, sizeof buffer))
            text += strlen(text);
    }
    if (m_content != -1) {
        int size = end - text;
        if (navPrint(text, size, contentFormat, getContentTitle(m_content))
            && convertToUtf8(text, size, buffer, sizeof buffer))
            text += strlen(text);
    }
    if (m_hasSelection) {
        int size = end - text;
        if (navPrint(text, size, selectionFormat, *m_selection ? m_selection : noSelection)
            && (m_isUtf8 || convertToUtf8(text, size, buffer, sizeof buffer)))
            text += strlen(text);
    }
    int size = end - text;
    if (navPrint(text, size, separatorFormat, m_separator) > 0 && convertToUtf8(text, size, buffer, sizeof buffer))
        text += strlen(text);
    return start;
}
