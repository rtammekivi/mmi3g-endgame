/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: strlen=0x0804cc08 */
#include "CNavAttributeList.h"

extern "C" unsigned int strlen(const char *text);

int CNavAttributeTelegram::encode()
{
    begin();
    int isNumber;
    if (m_number > 10 && m_name && !*m_name)
        isNumber = 1;
    else
        isNumber = 0;
    put(0, 5);
    put(isNumber, 2);
    if (isNumber == 1) {
        put(m_number, 16);
    } else {
        const char *name = m_name;
        putText(name, strlen(name));
    }
    putAttributes();
    return finish();
}

void CNavAttributeTelegram::putAttributes()
{
    if (m_attributes.isEmpty())
        return;
    put(0, 3);
    while (!m_attributes.isEmpty()) {
        CNavAttribute attribute = m_attributes.first();
        attribute.compact();
        put(attribute.type(), 6);
        if (attribute.bits() == 64) {
            put(attribute.valueOf(0), 32);
            put(attribute.valueOf(1), 32);
        } else {
            put(attribute.valueOf(0), attribute.bits());
        }
        m_attributes.removeFirst();
    }
}
