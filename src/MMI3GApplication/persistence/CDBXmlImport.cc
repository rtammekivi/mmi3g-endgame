/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7XMLNodeD1Ev=0x0907e804 _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CDBXmlImport.h"

void hbAssertMessage(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const CHBString rootTag __asm__("d_09d033f4");
extern const CHBString integerTable __asm__("d_09d0340c");
extern const CHBString integerEntry __asm__("d_09d03400");
extern const CHBString stringTable __asm__("d_09d03408");
extern const CHBString stringEntry __asm__("d_09d033fc");
extern const CHBString bufferTable __asm__("d_09d03404");
extern const CHBString bufferEntry __asm__("d_09d033f8");
extern const CHBTraceInfo traceParse __asm__("d_09d03430");
extern const char textInteger[] __asm__("s_096bc868");
extern const char textString[] __asm__("s_096bc884");
extern const char textBuffer[] __asm__("s_096bc8a0");
extern const char textUpdateFailed[] __asm__("s_096bc8bc");
extern const char importSource[] __asm__("s_096bc6a8");
extern const char textNotFound[] __asm__("s_096bc8dc");
extern const char textParseError[] __asm__("s_096bc918");
extern const char textReturnCode[] __asm__("s_096bc958");

void CDBXmlImport::parseXmlAndUpdateDB(const char *file)
{
    CHBTrace trace(&traceParse);
    XMLResults results;
    XMLNode root = XMLNode::parseFile(file, rootTag.c_str(), &results);
    unsigned char result;
    switch (results.error) {
    case 0:
        trace.info(textInteger);
        result = !parseTable(INTEGER_TABLE, integerTable, integerEntry, root);
        trace.info(textString);
        result |= !parseTable(STRING_TABLE, stringTable, stringEntry, root) << 1;
        trace.info(textBuffer);
        result |= !parseTable(BUFFER_TABLE, bufferTable, bufferEntry, root) << 2;
        if (result != 0) {
            CHBFormatString text(textUpdateFailed, result);
            hbAssertMessage(134, importSource, text.c_str());
        }
        break;
    case 10:
        result = 8;
        trace.warning(textNotFound);
        break;
    default:
        result = 16;
        {
            CHBFormatString text(textParseError, file, XMLNode::getError(results.error), results.nLine,
                                 results.nColumn);
            hbAssertMessage(145, importSource, text.c_str());
        }
        trace.error(textParseError, file, XMLNode::getError(results.error), results.nLine, results.nColumn);
        break;
    }
    trace.info(textReturnCode, result);
}
