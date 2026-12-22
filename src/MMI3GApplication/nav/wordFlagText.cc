/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CTextTableC1EPK9STextNamei=0x08294504 */
struct STextName {
    const char *m_text;
    int m_value;
};

class CTextTable {
public:
    CTextTable(const STextName *names, int count);
    const char *text(int value) const __asm__("FUN_08294528");

    const STextName *m_names;
    int m_count;
};

struct SWordFlags {
    int value() const __asm__("FUN_08294516");
};

struct SManeuverRule {
    int m_0[9];
    SWordFlags m_flags;
};

extern const STextName flagNames[] __asm__("s_0945c39c");
extern const char s_separator[] __asm__("s_0945c35c");
extern char flagText[] __asm__("d_09c9b688");

char *appendText(char *text, const char *addition) __asm__("FUN_08294e94");
const char *plainText(const char *text) __asm__("FUN_08289e2c");
const char *ruleFlagText(const SManeuverRule *rule) __asm__("FUN_08294f0c");

const char *ruleFlagText(const SManeuverRule *rule)
{
    CTextTable table(flagNames, 6);
    flagText[0] = 0;
    for (unsigned int i = 0; i <= 15; i++) {
        if ((rule->m_flags.value() >> i) & 1) {
            appendText(flagText, table.text(1 << i));
            appendText(flagText, s_separator);
        }
    }
    return plainText(flagText);
}
