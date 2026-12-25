/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15SGSNavParameterC1ERK9CHBStringS2_=0x0868a5a8 _ZN15SGSNavParameterD1Ev=0x0868a5d8 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#define CHBSTRING_IMPL
#include "CGSNavFile.h"

extern const char emptyText[] __asm__("s_0984ff04");

void parseParameters(void *target, const CHBString &text, CGSNavParameterList &parameters)
{
    CHBStringIterator it = text.begin();
    CHBString name;
    CHBString value;
    CHBString *current = &name;
    while (it != text.end()) {
        unsigned character = *it;
        switch (character) {
        case ' ':
        case ')':
            break;
        case ';': {
            SGSNavParameter parameter(name, value);
            parameters.append(parameter);
            name = emptyText;
            value = emptyText;
            current = &name;
            break;
        }
        case '(':
        case '=':
            current = &value;
            break;
        default: {
            char part[2];
            part[0] = *it;
            part[1] = 0;
            current->append(CHBString(part));
            break;
        }
        }
        it++;
    }
    if (current == &value) {
        SGSNavParameter parameter(name, value);
        parameters.append(parameter);
        name = emptyText;
        value = emptyText;
    }
}
