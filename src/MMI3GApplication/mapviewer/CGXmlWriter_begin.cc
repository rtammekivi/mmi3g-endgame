/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-builtin -Isrc/MMI3GApplication/hb -DCHBSTRING_INLINE_COMPARE_ASSIGN */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 strlen=0x0804cc08 fprintf=0x0804a7f0 fopen=0x0804b778 sprintf=0x0804bf58 open=0x0804cc5c _ZN7CHBListIdEC2Ev=0x08124b04 _ZN7CHBListIdED2Ev=0x08124b30 _ZN7CHBListIdEixEi=0x08d36d88 */
typedef struct File FILE;

extern "C" {
unsigned strlen(const char *text);
int sprintf(char *to, const char *format, ...);
int fprintf(FILE *file, const char *format, ...);
FILE *fopen(const char *name, const char *mode);
int open(const char *name, int flags, ...);
}

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
#include "CGXmlWriter.h"
#include "CHBTrace.h"

extern template struct CHBList<double>;

class CGMapZoomLevels : public CHBList<double> {
public:
    CGMapZoomLevels &operator=(const CGMapZoomLevels &other) __asm__("FUN_08d2c62c");
};

extern const CGMapZoomLevels mapZoomLevels __asm__("d_09d8bb40");
extern const CHBTraceInfo traceXmlWriter __asm__("d_09d8bb28");
extern const char titleBegin[] __asm__("s_09a15860");
extern const char titleEnd[] __asm__("s_09a15868");
extern const char readMode[] __asm__("s_09a158dc");
extern const char sectionEnd[] __asm__("s_09a15930");
extern const char starLine[] __asm__("s_09a15948");
extern const char listBegin[] __asm__("s_09a15a38");
extern const char itemBegin[] __asm__("s_09a15a48");
extern const char emphasisEnd[] __asm__("s_09a15a54");
extern const char emphasisBegin[] __asm__("s_09a15a60");
extern const char itemEnd[] __asm__("s_09a15a8c");
extern const char listEnd[] __asm__("s_09a15b04");
extern const char msgTooManyFiles[] __asm__("s_09a15cd0");
extern const char msgNotWritten[] __asm__("s_09a15d08");
extern const char writeMode[] __asm__("s_09a15d54");
extern const char msgUsingPrint[] __asm__("s_09a15d58");
extern const char msgUsingStream[] __asm__("s_09a15d68");
extern const char msgUsingWrite[] __asm__("s_09a15d78");
extern const char xmlDeclaration[] __asm__("s_09a15d88");
extern const char documentType[] __asm__("s_09a15db0");
extern const char documentTypeUrl[] __asm__("s_09a15df0");
extern const char chapterBegin[] __asm__("s_09a15e2c");
extern const char chapterInfoBegin[] __asm__("s_09a15e38");
extern const char abstractBegin[] __asm__("s_09a15e48");
extern const char abstractText[] __asm__("s_09a15e54");
extern const char fileNameEnd[] __asm__("s_09a15e88");
extern const char fileNameBegin[] __asm__("s_09a15e98");
extern const char fileNameText[] __asm__("s_09a15ea4");
extern const char abstractEnd[] __asm__("s_09a15eb8");
extern const char chapterInfoEnd[] __asm__("s_09a15ec8");
extern const char titleText[] __asm__("s_09a15ed8");
extern const char subtitleBegin[] __asm__("s_09a15eec");
extern const char viewText[] __asm__("s_09a15ef8");
extern const char subtitleEnd[] __asm__("s_09a15f10");
extern const char sectionBegin[] __asm__("s_09a15f20");
extern const char zoomLevelsTitle[] __asm__("s_09a15f2c");
extern const char zoomLevelText[] __asm__("s_09a15f40");
extern const char measurementsTitle[] __asm__("s_09a15f44");
extern const char positionText[] __asm__("s_09a15f54");
extern const char textLine[] __asm__("s_09a15f74");
extern const char xmlNameLine[] __asm__("s_09a15f78");
extern const char chartHint[] __asm__("s_09a15f90");

inline CHBString joined(const CHBString &a, const CHBString &b)
{
    CHBString text(a);
    text += b;
    return text;
}

int CGXmlWriter::begin(const char *test, const char *title, const char *position)
{
    int isOk = 1;
    int isSearching = 1;
    m_number = 0;
    CHBString text;
    CGMapZoomLevels zoomLevels;
    CHBTrace trace(&traceXmlWriter);
    if (trace.isEnabled(64))
        trace.debug(starLine);
    if (trace.isEnabled(64))
        trace.debug(starLine);
    zoomLevels = mapZoomLevels;
    if (m_isEnabled == 1) {
        do {
            makeFileNames(test, m_xmlName, m_textName);
            switch (m_mode) {
            case 0:
                m_file = fopen(m_xmlName, readMode);
                break;
            case 1:
                m_file = fopen(m_xmlName, readMode);
                break;
            case 2:
                m_descriptor = open(m_xmlName, 0);
                break;
            default:
                m_file = fopen(m_xmlName, readMode);
                break;
            }
            if (m_number > 255) {
                m_isEnabled = 0;
                isOk = 0;
                trace.error(msgTooManyFiles, m_xmlName);
                trace.error(msgNotWritten);
                break;
            }
            switch (m_mode) {
            case 0:
                if (!m_file) {
                    m_file = fopen(m_xmlName, writeMode);
                    m_textFile = fopen(m_textName, writeMode);
                    trace.error(msgUsingPrint);
                    isSearching = 0;
                } else {
                    ++m_number;
                }
                break;
            case 1:
                if (!m_file) {
                    m_file = fopen(m_xmlName, writeMode);
                    m_textFile = fopen(m_textName, writeMode);
                    trace.error(msgUsingStream);
                    isSearching = 0;
                } else {
                    ++m_number;
                }
                break;
            case 2:
                if (m_descriptor < 0) {
                    m_descriptor = open(m_xmlName, 0x101);
                    m_textFile = fopen(m_textName, writeMode);
                    trace.error(msgUsingWrite);
                    isSearching = 0;
                } else {
                    ++m_number;
                }
                break;
            default:
                if (!m_file) {
                    m_file = fopen(m_xmlName, writeMode);
                    m_textFile = fopen(m_textName, writeMode);
                    trace.error(msgUsingPrint);
                    isSearching = 0;
                } else {
                    ++m_number;
                }
                break;
            }
        } while (isSearching == 1);
    }
    write(xmlDeclaration);
    write(documentType);
    write(documentTypeUrl);
    write(chapterBegin);
    write(chapterInfoBegin);
    write(abstractBegin);
    text.format(abstractText, title);
    if (strlen(m_xmlName) != 0) {
        char name[256];
        sprintf(name, fileNameText, fileNameBegin, m_xmlName, fileNameEnd);
        text = joined(text, name);
        writeParagraph(text.c_str());
    }
    write(abstractEnd);
    write(chapterInfoEnd);
    write(titleBegin);
    text.format(titleText, title);
    write(text.c_str());
    write(titleEnd);
    write(subtitleBegin);
    text.format(viewText, viewName());
    write(text.c_str());
    write(subtitleEnd);
    write(sectionBegin);
    write(titleBegin);
    write(zoomLevelsTitle);
    write(titleEnd);
    write(listBegin);
    for (int i = 0; i < zoomLevels.count(); ++i) {
        write(itemBegin);
        text.format(zoomLevelText, (int)zoomLevels[i]);
        writeParagraph(text.c_str());
        write(itemEnd);
    }
    write(listEnd);
    write(sectionEnd);
    write(sectionBegin);
    write(titleBegin);
    write(measurementsTitle);
    write(titleEnd);
    write(listBegin);
    write(itemBegin);
    text.format(positionText, emphasisBegin, position, emphasisEnd);
    writeParagraph(text.c_str());
    write(itemEnd);
    write(listEnd);
    if (strlen(m_textName) != 0) {
        text.format(textLine, m_textName);
        writeText(text.c_str());
        text.format(xmlNameLine, m_xmlName);
        writeText(text.c_str());
        text = CHBString(chartHint);
        writeText(text.c_str());
    }
    return isOk;
}
