#ifndef CLWTSDSFILEHEADER_H
#define CLWTSDSFILEHEADER_H

#pragma interface

class CISLitColumns;

struct SLwtSDSName {
    const char *m_name;
    const char *m_title;
};

struct SLwtSDSColumnName {
    enum { Name, Title, TextAmount };

    const char *m_texts[TextAmount];
};

class CLwtSDSFileText {
public:
    CLwtSDSFileText();
    virtual ~CLwtSDSFileText();
};

class CLwtSDSFilePart {
public:
    CLwtSDSFilePart();
    virtual ~CLwtSDSFilePart();
    virtual const char *getText() = 0;

    int m_isUtf8;
};

class CLwtSDSFileHeader : public CLwtSDSFilePart {
public:
    enum { FormatAmount = 10, OrderAmount = 3, ColumnAmount = 8, ColumnTypeAmount = 13, TextSize = 4096, BufferSize = 1024 };

    CLwtSDSFileHeader();
    virtual ~CLwtSDSFileHeader();
    virtual const char *getText() __asm__("FUN_08f233a0");

    static const char *getColumnTitle(unsigned column) __asm__("FUN_08f22ed8");
    static const char *getOrderTitle(unsigned order) __asm__("FUN_08f22efc");
    static const char *getContentTitle(unsigned content) __asm__("FUN_08f22f20");
    int getFormat() const __asm__("FUN_08f22f44");
    const char *getFileExtension() const __asm__("FUN_08f22f58");
    int getFormatName(int format, char *name, int size) const __asm__("FUN_08f22f84");
    int getColumnName(unsigned column, char *name, int size, int isTitle) const __asm__("FUN_08f22fcc");
    int printColumn(int index, char *text, int size) const __asm__("FUN_08f23014");
    void setVersion(const char *version) __asm__("FUN_08f230d0");
    void setSortColumn(int column) __asm__("FUN_08f23100");
    void setOrder(int order) __asm__("FUN_08f23114");
    void setOrder(const char *name) __asm__("FUN_08f23128");
    void setContent(int content) __asm__("FUN_08f23174");
    void setEncoding(const char *encoding) __asm__("FUN_08f23188");
    void setSeparator(char separator) __asm__("FUN_08f231c0");
    void setSelection(const char *selection) __asm__("FUN_08f231d4");
    void addColumn(int column, int isParameter) __asm__("FUN_08f23208");
    int getColumn(unsigned index) const __asm__("FUN_08f2323e");
    int getOrder() const __asm__("FUN_08f23264");
    int isParameter(unsigned index) const __asm__("FUN_08f23278");
    int getColumnAmount() const __asm__("FUN_08f2329e");
    char getSeparator() const __asm__("FUN_08f232b2");
    int findFormat(const char *name) __asm__("FUN_08f232c8");
    void setFormat(const char *name) __asm__("FUN_08f23314");
    int setLanguage(const char *language) __asm__("FUN_08f23640");
    int setLanguage(int country) __asm__("FUN_08f23664");
    int setLanguage(const CISLitColumns *columns) __asm__("FUN_08f236a4");
    const char *getLanguage() const __asm__("FUN_08f2374c");
    int getCountry() const __asm__("FUN_08f237a4");
    static const char *getLanguageName(int country) __asm__("FUN_08f23768");
    void setUtf8(int isUtf8) __asm__("FUN_08f16fa8");
    int convertToUtf8(char *text, int size, char *buffer, int bufferSize) __asm__("FUN_08f23338");

    char m_text[TextSize];
    int m_amount;
    int m_format;
    int m_columns[ColumnAmount];
    int m_isParameter[ColumnAmount];
    unsigned m_columnAmount;
    char m_version[8];
    int m_encoding;
    char m_language[6];
    char m_separator;
    char m_reserved[8];
    int m_content;
    int m_sortColumn;
    int m_order;
    char m_selection[128];
    int m_hasSelection;
};

extern const SLwtSDSName lwtSDSOrders[] __asm__("d_09a5c17c");
extern const SLwtSDSName lwtSDSFormats[] __asm__("d_09a5c1dc");
extern const SLwtSDSColumnName lwtSDSColumns[] __asm__("d_09a5c22c");

#endif
