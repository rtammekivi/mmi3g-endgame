/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */

int readTag(const char *data, int size, const char **end, short *tag) __asm__("FUN_08e9dbc8");

class CTextBuffer {
public:
    int isChecksumValid(const char *data, int size) const __asm__("FUN_08ea13f4");
    int size() const __asm__("FUN_08ea0cd8");
    int assign(const char *data, int size) __asm__("FUN_0820ea38");

private:
    int m_data[519];
    short m_tag;
};

int CTextBuffer::assign(const char *data, int size)
{
    int isAssigned = 1;
    int hasData = data != 0;
    int hasSize = size != 0;
    if (hasData & hasSize) {
        int isRead = 0;
        if (isChecksumValid(data, size - 2))
            isRead = 1;
        const char *end = data + this->size();
        short tag = 0;
        int isTagged = 0;
        if (isRead && readTag(data, size, &end, &tag))
            isTagged = 1;
        isAssigned = isTagged;
        if (isTagged)
            m_tag = tag;
    }
    return isAssigned;
}
