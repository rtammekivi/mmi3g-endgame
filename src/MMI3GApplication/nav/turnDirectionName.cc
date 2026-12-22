/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: sprintf=0x08e85900 */
extern "C" int sprintf(char *text, const char *format, ...);

extern char turnDirectionText[] __asm__("d_09b6eb34");
extern const char s_unknown[] __asm__("s_094223a0");
extern const char s_left[] __asm__("s_094223a8");
extern const char s_straight[] __asm__("s_094223b0");
extern const char s_back[] __asm__("s_094223bc");
extern const char s_right[] __asm__("s_094223c4");
extern const char s_leftStraight[] __asm__("s_094223cc");
extern const char s_leftBack[] __asm__("s_094223dc");
extern const char s_rightBack[] __asm__("s_094223e8");
extern const char s_rightStraight[] __asm__("s_094223f4");
extern const char s_direction[] __asm__("s_09422404");

struct SValueName {
    const char *m_name;
    int m_value;
};

extern const SValueName maneuverNames[] __asm__("d_09422414");

class CValueNames {
public:
    void init(const SValueName *names, int count) __asm__("FUN_0821e7c0");
    unsigned size() const __asm__("FUN_0821e7d2");
    const SValueName *at(unsigned index) const __asm__("FUN_0821e7e2");

private:
    const SValueName *m_names;
    int m_count;
};

const char *maneuverName(int value) __asm__("FUN_0821e7f8");
const char *turnDirectionName(unsigned char direction) __asm__("FUN_0821e864");

const char *maneuverName(int value)
{
    CValueNames names;
    names.init(maneuverNames, 50);
    for (unsigned i = 0; i <= names.size(); i++) {
        if (names.at(i)->m_value == value)
            return names.at(i)->m_name;
    }
    return s_unknown;
}

const char *turnDirectionName(unsigned char direction)
{
    const char *name;
    switch (direction) {
    case 0:
        name = s_straight;
        break;
    case 64:
        name = s_left;
        break;
    case 128:
        name = s_back;
        break;
    case 192:
        name = s_right;
        break;
    default:
        if (direction < 64)
            name = s_leftStraight;
        else if (direction < 128)
            name = s_leftBack;
        else if (direction < 192)
            name = s_rightBack;
        else
            name = s_rightStraight;
        break;
    }
    sprintf(turnDirectionText, s_direction, direction, name);
    return turnDirectionText;
}
