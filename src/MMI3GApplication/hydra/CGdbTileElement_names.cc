/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: strncpy=0x0804b1ac strlen=0x0804cc08 */
#include "CGdbNameLanguage.h"
#include "CGdbTileElements.h"

extern "C" __SIZE_TYPE__ strlen(const char *text);
extern "C" char *strncpy(char *target, const char *text, __SIZE_TYPE__ size);
char *hbStrcpy(char *target, const char *text) __asm__("FUN_08048cd0");
int readNameType(const char **name, unsigned char version) __asm__("FUN_09250484");

extern const CGnTraceContext traceCopyName __asm__("d_099f45c0");
extern const char s_lengthInRange[] __asm__("s_099f44e4");
extern const char s_lengthOutOfRange[] __asm__("s_099f44f8");

const char *SGdbTileElement::getName(const CGdbTileElements *const elements, char &type) const
{
    const char *name = getText(elements);
    type = name ? readNameType(&name, elements->m_version) : 0;
    return name;
}

char *SGdbTileElement::copyName(const CGdbTileElements *elements, int language, char *name, int size, char &type) const
{
    CGnTraceScope trace(&traceCopyName);
    if (!name)
        return 0;
    const char *text = getName(elements, type);
    if (text) {
        if (static_cast<int>(strlen(text)) < size) {
            hbStrcpy(name, text);
        } else {
            GN_ASSERT(&traceCopyName, GnError, 191, s_lengthInRange, (s_lengthOutOfRange));
            strncpy(name, text, size - 1);
            name[size - 1] = 0;
        }
        unaccentName(name, language);
    } else {
        *name = 0;
    }
    return name;
}

int compareNameParts(const char *first, const char *second)
{
    if ((first && second) + 0) {
        int character;
        int otherCharacter;
        do {
            character = static_cast<unsigned char>(*first++);
            if (character == '~')
                character = 0;
            otherCharacter = static_cast<unsigned char>(*second++);
            if (otherCharacter == '~')
                otherCharacter = 0;
        } while ((character == otherCharacter && character) + 0);
        return character - otherCharacter;
    }
    if (second)
        return -1;
    if (first)
        return 1;
    return 0;
}
