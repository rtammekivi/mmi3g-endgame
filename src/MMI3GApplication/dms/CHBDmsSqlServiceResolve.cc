/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN11CHBDmsTableC1Ev=0x0832cbf8 _ZN11CHBDmsTableD1Ev=0x08307218 _ZN15CHBDmsTableListC1Ev=0x08307240 _ZN15CHBDmsTableListD1Ev=0x08307954 _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
/* asmtree-syms: */
#include "CHBDmsSqlServiceImpl.h"

extern const char fileName[] __asm__("s_09486cc4");
extern const char noText[] __asm__("d_09487140");
extern const char unknownStatement[] __asm__("s_09487144");
extern const char checkQueryCatalog[] __asm__("s_09487168");
extern const char unknownStatementFatal[] __asm__("s_0948717c");

void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

int CHBDmsSqlServiceImpl::resolve(const CHBString &query, CHBDmsTableList &tables, CHBDmsStringList &columns)
{
    CHBString text(query);
    int isNested = 0;
    int isReplaced = hasReplacement(text);
    if (query.charAt(0) == '$') {
        if (!m_configuration) {
            text = noText;
            CHBDmsTable table;
            table.m_query = text;
            tables.append(table);
        } else if (!m_configuration->statements()->find(text, tables)) {
            CHBString message;
            message.format(unknownStatement, text.c_str());
            reportError(CHBString(checkQueryCatalog), SQL_NO_TRANSACTION, message);
            hbFatal(3221, fileName, CHBFormatString(unknownStatementFatal, text.c_str()).c_str());
            text = noText;
            CHBDmsTable table;
            table.m_query = text;
            tables.append(table);
        } else {
            if (isReplaced == 1) {
                if (!replaceMarks(tables[0].m_query, columns))
                    return 0;
            }
            isNested = 1;
        }
    } else {
        CHBDmsTable table;
        table.m_query = text;
        tables.append(table);
    }
    while (isNested) {
        isNested = 0;
        for (int i = tables.count() - 1; i >= 0; i--) {
            if (m_configuration) {
                text = tables[i].m_query;
                if (text.charAt(0) == '$') {
                    isReplaced = hasReplacement(text);
                    CHBDmsTableList nested;
                    tables.remove(i, i);
                    if (!m_configuration->statements()->find(text, nested)) {
                        CHBString message;
                        message.format(unknownStatement, text.c_str());
                        reportError(CHBString(checkQueryCatalog), SQL_NO_TRANSACTION, message);
                        hbFatal(3262, fileName, CHBFormatString(unknownStatementFatal, text.c_str()).c_str());
                        text = noText;
                        CHBDmsTable table;
                        table.m_query = text;
                        tables.insert(i, 1, &table);
                    } else {
                        if (isReplaced == 1) {
                            if (!replaceMarks(nested[0].m_query, columns))
                                return 0;
                        }
                        for (int j = 0; j < nested.count(); j++)
                            tables.insert(i + j, 1, &nested[j]);
                        isNested = 1;
                    }
                }
            }
        }
    }
    return 1;
}
