/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c */

struct CHBStringData {
    int m_0[2];
    int m_length;
    int m_12;
    char m_16;
    char m_text[1];
};

class CHBString {
public:
    int length() const { return m_data->m_length; }
    int toUnicode(unsigned short *text, unsigned &length) const __asm__("FUN_08c79f8c");

private:
    CHBStringData *m_data;
};

class CMediaTextConverter {
public:
    bool isWide(const CHBString &text) __asm__("FUN_0876e464");
};

bool CMediaTextConverter::isWide(const CHBString &text)
{
    bool wide = false;
    unsigned short *buffer = new unsigned short[text.length() + 2];
    unsigned length = text.length() + 2;
    text.toUnicode(buffer, length);
    for (unsigned i = 0; i < length; i++) {
        if (buffer[i] > 255) {
            wide = true;
            break;
        }
    }
    if (buffer)
        delete[] buffer;
    return wide;
}
