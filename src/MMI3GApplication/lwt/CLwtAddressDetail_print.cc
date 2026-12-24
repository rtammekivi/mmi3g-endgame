/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc sprintf=0x0804bf58 */

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
void *memset(void *target, int value, unsigned size);
int sprintf(char *target, const char *format, ...);
}

struct SLwtReplyPart;

extern char g_kindLetter __asm__("d_09a5fa54");
extern const char g_emptyText[] __asm__("d_09a1e480");
extern const char g_oneField[] __asm__("s_09a1e504");
extern const char g_twoFields[] __asm__("s_09a1e50c");

struct SLwtAddress {
    int m_kind;
    char m_street[120];
    char m_place[120];
};

class CLwtAddressDetail {
public:
    int print(char **target, unsigned *space, const SLwtReplyPart *part) __asm__("FUN_0938a580");

private:
    enum { StreetField = 2, PlaceField = 3, TextSize = 130 };

    int append(const char *text, char **target, unsigned *space) __asm__("FUN_0938a890");

    int m_0[2];
    SLwtAddress m_address;
};

int CLwtAddressDetail::print(char **target, unsigned *space, const SLwtReplyPart *part)
{
    memcpy(&m_address, part, sizeof m_address);
    char text[TextSize];
    text[0] = g_emptyText[0];
    memset(text + 1, 0, sizeof text - 1);
    if (m_address.m_street[0] && m_address.m_place[0])
        sprintf(text, g_twoFields, g_kindLetter, StreetField, m_address.m_street, g_kindLetter, PlaceField, m_address.m_place);
    else if (m_address.m_street[0])
        sprintf(text, g_oneField, g_kindLetter, StreetField, m_address.m_street);
    else if (m_address.m_place[0])
        sprintf(text, g_oneField, g_kindLetter, PlaceField, m_address.m_place);
    if (text[0])
        return append(text, target, space);
    return 0;
}
