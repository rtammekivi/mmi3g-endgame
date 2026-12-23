/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN13CLwtTextQueryC1EPKciPv=0x08cce034 _ZN19CLwtTextQueryBufferD1Ev=0x0822c41c sprintf=0x0804bf58 */
#include "CISLitDecodeTree.h"
#include "CISLitText.h"
#include "CLwtLitAccess.h"
#include "CLwtTextQuery.h"
#include "lwtText.h"

extern "C" int sprintf(char *text, const char *format, ...);

extern const char typeFormat[] __asm__("s_099227f0");
extern const char queryFormat[] __asm__("s_099227f4");

int readLwtText(CLwtTextQuery *query, int country, int mode, char *text) __asm__("FUN_08cce590");

static inline int isDifferent(int first, int second)
{
    return first != second;
}

void getLwtText(char *text, int size, int schema, int country, int mode, int type)
{
    if (size > 0) {
        char buffer[120];
        if (type > 4096)
            type -= 4096;
        sprintf(buffer, typeFormat, type);
        CLwtTextQuery query(queryFormat, schema, getLwtLitAccess()->getSource());
        if (readLwtText(&query, country, mode, buffer)) {
            char *separator = buffer;
            while (isDifferent(*separator, 0) & isDifferent(*separator, '|'))
                separator++;
            if (*separator == '|' && separator[1]) {
                *separator = 0;
                int length = copyLitText(text, separator + 1, size);
                size -= length;
                if (size > 2) {
                    text += length;
                    *text++ = 9;
                    *text = '#';
                    copyLitText(text + 1, buffer, size - 2);
                }
            }
        }
    }
}
