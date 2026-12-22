/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: strcmp=0x0804bcd4 */

extern "C" int strcmp(const char *a, const char *b);

struct CHBStringData {
    int m_0[3];
    int m_length;
    char m_16;
    char m_text[1];
};

struct CHBTableString {
    int isEqual(const CHBTableString &other) const
    {
        return m_data->m_length == other.m_data->m_length &&
               (m_data == other.m_data || !strcmp(m_data->m_text, other.m_data->m_text));
    }

    const CHBStringData *m_data;
};

class CHBStringTable {
public:
    int indexOf(const CHBTableString &text) const __asm__("FUN_080af8b8");

private:
    int m_count;
    int m_capacity;
    const CHBTableString *m_data;
};

int CHBStringTable::indexOf(const CHBTableString &text) const
{
    int i = -1;
    int count = m_count;
    if (count > 0) {
        i = count;
        do {
            --i;
        } while (i != -1 && !text.isEqual(m_data[i]));
    }
    return i;
}
