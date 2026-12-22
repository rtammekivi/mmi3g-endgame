/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7XMLNodeD1Ev=0x0907e804 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN19XMLParserBase64ToolC1Ev=0x08902120 _ZN19XMLParserBase64ToolD1Ev=0x0907f4c4 _ZN19CSPHPersistenceDataC1Ev=0x0835cd10 _ZN19CSPHPersistenceDataD1Ev=0x0835cd58 atoi=0x0804c9d8 atoll=0x0804ccb0 __udivdi3_i4=0x0804c428 */
#include "CDBXmlImport.h"

extern "C" int atoi(const char *text);
extern "C" long long atoll(const char *text);
unsigned long long hbClockTime(unsigned long long *time) __asm__("FUN_080807f0");
unsigned long long hbElapsed(unsigned long long start) __asm__("FUN_08096730");
void hbErrorLog(int a, int level, const char *fmt, ...) __asm__("FUN_08082e60");

extern const CHBString keyTag __asm__("d_09d033e8");
extern const CHBString nameSpaceTag __asm__("d_09d033e0");
extern const CHBString valueTag __asm__("d_09d033e4");
extern const CHBString actionAttribute __asm__("d_09d033ec");
extern const CHBString actionUpdate __asm__("d_09d033f0");
extern const CHBTraceInfo traceParseTable __asm__("d_09d03424");
extern const char textAction[] __asm__("s_096bc774");
extern const char textDecodeFailed[] __asm__("s_096bc788");
extern const char textDecoded[] __asm__("s_096bc7bc");
extern const char textOk[] __asm__("s_096bc7d0");
extern const char textFailed[] __asm__("s_096bc7d8");
extern const char textEntry[] __asm__("s_096bc7e4");
extern const char textEntryLog[] __asm__("s_096bc80c");
extern const char textSummary[] __asm__("s_096bc840");

bool CDBXmlImport::parseTable(int type, const CHBString &table, const CHBString &entry, const XMLNode &root)
{
    bool ok = true;
    CHBTrace trace(&traceParseTable);
    int count = 0;
    const char *keyText;
    const char *nameSpaceText = 0;
    const char *valueText = 0;
    XMLNode tableNode = root.getChildNode(table.c_str());
    int total = tableNode.nChildNode(entry.c_str());
    unsigned long long start = hbClockTime(0);
    for (int i = 0; i < total; i++) {
        const XMLNode &node = tableNode.getChildNode(entry.c_str(), i);
        CHBString action(node.getAttribute(actionAttribute.c_str()));
        if (trace.isEnabled(64))
            trace.debug(textAction, action.c_str());
        if (!action.isNull() && action == CHBString(actionUpdate.c_str())) {
            ok = (keyText = node.getChildNode(keyTag.c_str()).getText()) != 0;
            ok = ok && (nameSpaceText = node.getChildNode(nameSpaceTag.c_str()).getText()) != 0;
            ok = ok && (valueText = node.getChildNode(valueTag.c_str()).getText()) != 0;
            if (ok) {
                count++;
                switch (type) {
                case INTEGER_TABLE: {
                    int nameSpace;
                    long long key = atoll(keyText);
                    nameSpace = atoi(nameSpaceText);
                    bool written = false;
                    if (m_database->writeInt(nameSpace, key, atoi(valueText)))
                        written = true;
                    ok = written;
                    break;
                }
                case STRING_TABLE: {
                    int nameSpace;
                    long long key = atoll(keyText);
                    nameSpace = atoi(nameSpaceText);
                    bool written = false;
                    CHBString text(valueText);
                    if (m_database->writeString(nameSpace, key, text))
                        written = true;
                    ok = written;
                    break;
                }
                case BUFFER_TABLE: {
                    XMLParserBase64Tool decoder;
                    CSPHPersistenceData data;
                    int length;
                    int error;
                    unsigned char *bytes = decoder.decode(valueText, &length, &error);
                    if (bytes == 0) {
                        trace.error(textDecodeFailed, error);
                        ok = false;
                    } else {
                        trace.info(textDecoded, bytes);
                        data.insert(0, length, bytes);
                        bool written = false;
                        int nameSpace;
                        long long key = atoll(keyText);
                        nameSpace = atoi(nameSpaceText);
                        if (m_database->writeBuffer(nameSpace, key, data))
                            written = true;
                        ok = written;
                    }
                    break;
                }
                default:
                    ok = false;
                    break;
                }
                if (trace.isEnabled(64))
                    trace.debug(textEntry, tableName(type).c_str(), ok ? textOk : textFailed, nameSpaceText,
                                keyText);
                hbErrorLog(0, 5, textEntryLog, tableName(type).c_str(), ok ? textOk : textFailed, nameSpaceText,
                           keyText);
            }
        }
    }
    if (trace.isEnabled(64))
        trace.debug(textSummary, hbElapsed(start) / 1000000, count, tableName(type).c_str());
    return ok;
}
