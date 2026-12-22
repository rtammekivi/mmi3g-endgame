/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: strlen=0x0804cc08 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */

extern "C" unsigned strlen(const char *text);

struct CHBStringData {
    int m_0[2];
    int m_length;
    int m_12;
    char m_16;
    char m_text[1];
};

class CHBString {
public:
    CHBString(const char *text);
    ~CHBString();
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");
    int length() const { return m_data->m_length; }
    const char *text() const { return m_data->m_text; }

private:
    CHBStringData *m_data;
};

extern char convertedText[] __asm__("d_09a39688");

int convertToUtf8(const char *text, char *result, unsigned short length, int size, int status) __asm__("FUN_0804b350");

class CMediaTextConverter {
public:
    bool isWide(const CHBString &text) __asm__("FUN_0876e464");
    void convert(const CHBString &text, CHBString &result) __asm__("FUN_0876e4e0");

private:
    const char *narrow(const CHBString &text) __asm__("FUN_0876e3c8");
};

void CMediaTextConverter::convert(const CHBString &text, CHBString &result)
{
    const char *source;
    if (isWide(text))
        source = text.text();
    else
        source = narrow(text);
    int status = 0;
    status = convertToUtf8(source, convertedText, strlen(source), 600, status);
    if (status != -1)
        result = CHBString(convertedText);
    else
        result = CHBString(source);
}
