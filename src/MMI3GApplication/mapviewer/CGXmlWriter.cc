/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-builtin -Isrc/MMI3GApplication/hb -DCHBSTRING_INLINE_COMPARE_ASSIGN */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 memcpy=0x08049910 memset=0x0804b7cc strlen=0x0804cc08 fprintf=0x0804a7f0 __get_errno_ptr=0x0804acc0 fwrite=0x0804c5e8 fflush=0x0804a02c write=0x0804a72c fopen=0x0804b778 fclose=0x0804b98c fscanf=0x0804976c floor=0x08049558 strcpy=0x08048cd0 strcat=0x0804a8ec sprintf=0x0804bf58 open=0x0804cc5c remove=0x08049c04 _Ctype=0x09a610f0 stderr=0x09a61720 __movstrSI12_i4=0x0804d180 */
typedef struct File FILE;

extern "C" {
extern const short *_Ctype;
extern FILE stderr[];
int *__get_errno_ptr();
void *memset(void *to, int value, unsigned size);
unsigned strlen(const char *text);
char *strcpy(char *to, const char *from);
char *strcat(char *to, const char *from);
int sprintf(char *to, const char *format, ...);
int fprintf(FILE *file, const char *format, ...);
int fscanf(FILE *file, const char *format, ...);
unsigned fwrite(const void *data, unsigned size, unsigned count, FILE *file);
int fflush(FILE *file);
FILE *fopen(const char *name, const char *mode);
int fclose(FILE *file);
int open(const char *name, int flags, ...);
int write(int descriptor, const void *data, unsigned size);
int remove(const char *name);
double floor(double value);
}

#define CGMAPPOSITION_MEMBER_COPY
#include "CGXmlWriter.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceXmlWriter __asm__("d_09d8bb28");
extern const CGXmlViewNames viewNames __asm__("d_09a156a4");
extern const CGXmlScales scales __asm__("d_09a156b0");
extern const char textFormat[] __asm__("s_09a157b8");
extern const char settingsName[] __asm__("s_09a158c0");
extern const char readMode[] __asm__("s_09a158dc");
extern const char listingBegin[] __asm__("s_09a158e0");
extern const char settingsTitle[] __asm__("s_09a158f4");
extern const char wordFormat[] __asm__("s_09a15918");
extern const char listingEnd[] __asm__("s_09a1591c");
extern const char sectionEnd[] __asm__("s_09a15930");
extern const char chapterEnd[] __asm__("s_09a1593c");
extern const char starLine[] __asm__("s_09a15948");
extern const char paragraphEnd[] __asm__("s_09a159d0");
extern const char threeTexts[] __asm__("s_09a159dc");
extern const char paragraphBegin[] __asm__("s_09a159e4");
extern const char paragraphError[] __asm__("s_09a159ec");
extern const char listBegin[] __asm__("s_09a15a38");
extern const char itemBegin[] __asm__("s_09a15a48");
extern const char emphasisEnd[] __asm__("s_09a15a54");
extern const char emphasisBegin[] __asm__("s_09a15a60");
extern const char zoomStepsItem[] __asm__("s_09a15a78");
extern const char itemEnd[] __asm__("s_09a15a8c");
extern const char zoomStepsLine[] __asm__("s_09a15a9c");
extern const char secondsItem[] __asm__("s_09a15aac");
extern const char framesPerSecondItem[] __asm__("s_09a15acc");
extern const char framesPerSecondLine[] __asm__("s_09a15ae8");
extern const char listEnd[] __asm__("s_09a15b04");
extern const char scaleItem[] __asm__("s_09a15b18");
extern const char scaleLine[] __asm__("s_09a15b28");
extern const char timeItem[] __asm__("s_09a15b34");
extern const char timeLine[] __asm__("s_09a15b48");
extern const char zoomLevelItem[] __asm__("s_09a15b5c");
extern const char zoomLevelLine[] __asm__("s_09a15b70");
extern const char drawJobsItem[] __asm__("s_09a15b84");
extern const char durationItem[] __asm__("s_09a15ba0");
extern const char fiveTexts[] __asm__("s_09a15bc0");
extern const char listItemPrintError[] __asm__("s_09a15bcc");
extern const char listItemError[] __asm__("s_09a15c18");
extern const char numberFormat[] __asm__("s_09a15c68");
extern const char slash[] __asm__("s_09a15c70");
extern const char underscore[] __asm__("s_09a15c74");
extern const char xmlSuffix[] __asm__("s_09a15c78");
extern const char textSuffix[] __asm__("s_09a15c80");
extern const char appendMode[] __asm__("s_09a15c88");
extern const char testName[] __asm__("s_09a15c8c");
extern const char binaryMode[] __asm__("s_09a15c94");
extern const char fileNameMessage[] __asm__("s_09a15c98");
extern const char filePointerMessage[] __asm__("s_09a15cac");
extern const char coordinatesText[] __asm__("s_09a156f8");
extern const char tagPrintError[] __asm__("s_09a15720");
extern const char tagError[] __asm__("s_09a1576c");

inline int isDigit(char c)
{
    return _Ctype[c] & 0x20;
}

const char *CGXmlWriter::viewName() const
{
    CGXmlViewNames names = viewNames;
    return names.m_names[m_viewType];
}

double CGXmlWriter::round(double value, int digits)
{
    CGXmlScales table = scales;
    return floor(value * table.m_scales[digits] + 0.5) / table.m_scales[digits];
}

void CGXmlWriter::setCityName(const char *name)
{
    m_cityName = CHBString(name);
}

void CGXmlWriter::findCity(CGMapPosition position)
{
    CHBString text;
    if (isDigit(*m_cityName.c_str()) || strlen(m_cityName.c_str()) == 0) {
        text.format(coordinatesText, position.x(), position.y());
        setCityName(text.c_str());
        for (int i = 0; i < 8; ++i) {
            if (round(m_cities[i].m_x, 7) == round(position.x(), 7)
                && round(m_cities[i].m_y, 7) == round(position.y(), 7)) {
                setCityName(m_cities[i].m_name);
                break;
            }
        }
    }
}

void CGXmlWriter::write(const char *text)
{
    if (((m_isEnabled == 1) & (text != 0)) != 0 && m_file) {
        switch (m_mode) {
        case 0: {
            int written = fprintf(m_file, text);
            fflush(m_file);
            if (written < 0)
                fprintf(stderr, tagPrintError, *__get_errno_ptr(), written, text);
            break;
        }
        case 1: {
            int written = fwrite(text, 1, strlen(text), m_file);
            fflush(m_file);
            if (strlen(text) != written)
                fprintf(stderr, tagError, *__get_errno_ptr(), written, text);
            break;
        }
        case 2: {
            int written = ::write(m_descriptor, text, strlen(text));
            if (strlen(text) != written)
                fprintf(stderr, tagError, *__get_errno_ptr(), written, text);
            break;
        }
        default: {
            int written = fprintf(m_file, text);
            fflush(m_file);
            if (written < 0)
                fprintf(stderr, tagPrintError, *__get_errno_ptr(), written, text);
            break;
        }
        }
    }
    CHBTrace trace(&traceXmlWriter);
    if (trace.isEnabled(64))
        trace.debug(textFormat, text);
}

void CGXmlWriter::writeDatabaseSettings()
{
    char word[2];
    memset(word, 0, sizeof(word));
    m_settingsFile = fopen(settingsName, readMode);
    if (m_settingsFile) {
        write(listingBegin);
        write(settingsTitle);
        while (fscanf(m_settingsFile, wordFormat, word) != -1) {
            write(word);
            memset(word, 0, sizeof(word));
        }
        write(listingEnd);
    }
}

void CGXmlWriter::end(int isFinished)
{
    if (isFinished == 1) {
        write(sectionEnd);
        writeDatabaseSettings();
        write(chapterEnd);
        CHBTrace trace(&traceXmlWriter);
        if (trace.isEnabled(64))
            trace.debug(starLine);
        if (trace.isEnabled(64))
            trace.debug(starLine);
    }
    if (m_textFile) {
        fflush(m_textFile);
        fclose(m_textFile);
        m_textFile = 0;
    }
    if (m_file) {
        fflush(m_file);
        fclose(m_file);
        m_file = 0;
    }
}

void CGXmlWriter::writeParagraph(const char *text)
{
    CHBString line;
    if (((m_isEnabled == 1) & (text != 0)) != 0 && m_file) {
        line.format(threeTexts, paragraphBegin, text, paragraphEnd);
        switch (m_mode) {
        case 0: {
            int written = fprintf(m_file, line.c_str());
            if (written < 0)
                fprintf(stderr, paragraphError, *__get_errno_ptr(), written, line.c_str());
            fflush(m_file);
            break;
        }
        case 1: {
            int written = fwrite(line.c_str(), 1, line.size() + 1, m_file);
            if (line.size() + 1 != written)
                fprintf(stderr, paragraphError, *__get_errno_ptr(), written, line.c_str());
            fflush(m_file);
            break;
        }
        case 2: {
            int written = ::write(m_descriptor, line.c_str(), line.size() + 1);
            if (line.size() + 1 != written)
                fprintf(stderr, paragraphError, *__get_errno_ptr(), written, line.c_str());
            break;
        }
        default: {
            int written = fprintf(m_file, line.c_str());
            if (written < 0)
                fprintf(stderr, paragraphError, *__get_errno_ptr(), written, line.c_str());
            fflush(m_file);
            break;
        }
        }
    }
    CHBTrace trace(&traceXmlWriter);
    if (trace.isEnabled(64))
        trace.debug(threeTexts, paragraphBegin, text, paragraphEnd);
}

void CGXmlWriter::writeZoomSummary(int steps, float seconds, float framesPerSecond)
{
    CHBString text;
    write(listBegin);
    write(itemBegin);
    text.format(zoomStepsItem, emphasisBegin, steps, emphasisEnd);
    writeParagraph(text.c_str());
    write(itemEnd);
    text.format(zoomStepsLine, steps);
    writeText(text.c_str());
    write(itemBegin);
    text.format(secondsItem, emphasisBegin, seconds, emphasisEnd);
    writeParagraph(text.c_str());
    write(itemEnd);
    write(itemBegin);
    text.format(framesPerSecondItem, emphasisBegin, framesPerSecond, emphasisEnd);
    writeParagraph(text.c_str());
    write(itemEnd);
    text.format(framesPerSecondLine, framesPerSecond);
    writeText(text.c_str());
    write(listEnd);
}

void CGXmlWriter::writeScale(float scale, float milliseconds)
{
    CHBString text;
    write(listBegin);
    write(itemBegin);
    text.format(scaleItem, emphasisBegin, scale, emphasisEnd);
    writeParagraph(text.c_str());
    write(itemEnd);
    text.format(scaleLine, scale);
    writeText(text.c_str());
    write(itemBegin);
    text.format(timeItem, emphasisBegin, milliseconds, emphasisEnd);
    writeParagraph(text.c_str());
    write(itemEnd);
    text.format(timeLine, milliseconds);
    writeText(text.c_str());
    write(listEnd);
}

void CGXmlWriter::writeFrames(int zoomLevel, unsigned drawJobs, float seconds, float framesPerSecond)
{
    CHBString text;
    write(listBegin);
    write(itemBegin);
    text.format(zoomLevelItem, emphasisBegin, zoomLevel, emphasisEnd);
    writeParagraph(text.c_str());
    text.format(zoomLevelLine, zoomLevel);
    writeText(text.c_str());
    write(itemEnd);
    write(itemBegin);
    text.format(drawJobsItem, emphasisBegin, drawJobs, emphasisEnd);
    writeParagraph(text.c_str());
    write(itemEnd);
    write(itemBegin);
    text.format(durationItem, emphasisBegin, seconds, emphasisEnd);
    writeParagraph(text.c_str());
    write(itemEnd);
    write(itemBegin);
    text.format(framesPerSecondItem, emphasisBegin, framesPerSecond, emphasisEnd);
    writeParagraph(text.c_str());
    text.format(framesPerSecondLine, framesPerSecond);
    writeText(text.c_str());
    write(itemEnd);
    write(listEnd);
}

void CGXmlWriter::writeListItem(const char *text)
{
    CHBString line;
    if (((m_isEnabled == 1) & (text != 0)) != 0 && m_file) {
        line.format(fiveTexts, itemBegin, paragraphBegin, text, paragraphEnd, itemEnd);
        switch (m_mode) {
        case 0: {
            int written = fprintf(m_file, line.c_str());
            if (written < 0)
                fprintf(stderr, listItemPrintError, *__get_errno_ptr(), written, line.c_str());
            fflush(m_file);
            break;
        }
        case 1: {
            int written = fwrite(line.c_str(), 4, line.size() + 1, m_file);
            if (line.size() + 1 != written)
                fprintf(stderr, listItemError, *__get_errno_ptr(), written, line.c_str());
            fflush(m_file);
            break;
        }
        case 2: {
            int written = ::write(m_descriptor, line.c_str(), line.size() + 1);
            if (line.size() + 1 != written)
                fprintf(stderr, listItemError, *__get_errno_ptr(), written, line.c_str());
            break;
        }
        default: {
            int written = fprintf(m_file, line.c_str());
            if (written < 0)
                fprintf(stderr, listItemPrintError, *__get_errno_ptr(), written, line.c_str());
            fflush(m_file);
            break;
        }
        }
    }
    CHBTrace trace(&traceXmlWriter);
    if (trace.isEnabled(64))
        trace.debug(textFormat, text);
}

void CGXmlWriter::setEnabled(int isEnabled, const CHBString &directory)
{
    m_isEnabled = isEnabled;
    if (isEnabled == 1)
        m_directory = directory;
}

int CGXmlWriter::makeFileNames(const char *test, char *xmlName, char *textName) const
{
    int isValid = 1;
    char number[8];
    sprintf(number, numberFormat, m_number);
    if (((xmlName != 0) & (textName != 0)) != 0) {
        if (test && m_directory.c_str()) {
            strcpy(xmlName, m_directory.c_str());
            strcat(xmlName, slash);
            strcpy(textName, m_directory.c_str());
            strcat(textName, slash);
            strcat(xmlName, test);
            strcat(xmlName, underscore);
            strcat(xmlName, number);
            strcat(xmlName, xmlSuffix);
            strcat(textName, test);
            strcat(textName, underscore);
            strcat(textName, number);
            strcat(textName, textSuffix);
        } else {
            isValid = 0;
        }
    }
    return isValid;
}

int CGXmlWriter::reopen(const char *test)
{
    int isOpen = 1;
    if (m_isEnabled == 1) {
        makeFileNames(test, m_xmlName, m_textName);
        switch (m_mode) {
        case 0:
            m_file = fopen(m_xmlName, appendMode);
            if (!m_file)
                isOpen = 0;
            break;
        case 1:
            m_file = fopen(m_xmlName, appendMode);
            if (!m_file)
                isOpen = 0;
            break;
        case 2:
            m_descriptor = open(m_xmlName, 9);
            if (m_descriptor < 0)
                isOpen = 0;
            break;
        default:
            if (!m_file)
                isOpen = 0;
            break;
        }
        m_textFile = fopen(m_textName, appendMode);
        if (!m_textFile)
            isOpen = 0;
    }
    return isOpen;
}

int CGXmlWriter::isDirectoryWritable(const char *directory)
{
    int isWritable = 0;
    m_directory = CHBString(directory);
    makeFileNames(testName, m_xmlName, m_textName);
    m_file = fopen(m_xmlName, binaryMode);
    CHBTrace trace(&traceXmlWriter);
    trace.error(fileNameMessage, m_xmlName);
    trace.error(filePointerMessage, m_file);
    if (m_file) {
        isWritable = 1;
        remove(m_xmlName);
    }
    return isWritable;
}
