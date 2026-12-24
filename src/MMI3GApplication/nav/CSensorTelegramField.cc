/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin-memcpy */
/* asmtree-syms: __fpscr_values=0x09a61230 __assert=0x0804cd20 memcpy=0x08049910 */
extern "C" {
void __assert(const char *condition, const char *file, int line, const char *function);
void *memcpy(void *target, const void *source, unsigned size);
}

extern const char g_isFloat[] __asm__("s_09a1c150");
extern const char g_file[] __asm__("s_09a1c0dc");

struct SSensorFieldHead {
    unsigned short m_0;
    unsigned short m_length;
};

class CSensorTelegramField {
public:
    unsigned short getLength() const __asm__("FUN_093812f2");
    int getInteger() const __asm__("FUN_09381364");
    float getFloat() const __asm__("FUN_09381418");

private:
    int m_0[9];
    const void *m_telegram;
    int m_40;
    const SSensorFieldHead *m_field;
};

unsigned short CSensorTelegramField::getLength() const
{
    unsigned short length = 0;
    if (m_telegram && m_field)
        length = m_field->m_length;
    return length;
}

float CSensorTelegramField::getFloat() const
{
    float value;
    if (getLength() != sizeof value)
        __assert(g_isFloat, g_file, 365, 0);
    int bits = getInteger();
    memcpy(&value, &bits, sizeof value);
    return value;
}
