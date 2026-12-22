/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN10CByteArrayC1Ei=0x08c7aa24 _ZN10CByteArrayD1Ev=0x08c7aa60 _ZN23CMUSparePartNumberEventC1Ei=0x089550e4 _ZN23CMUSparePartNumberEventC1EiRK9CHBString=0x089550c8 _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CMUSparePartNumber.h"

extern const CHBTraceInfo traceOpen __asm__("d_09d04e7c");
extern const CHBTraceInfo traceParseLine __asm__("d_09d04e88");
extern const CHBTraceInfo traceParse __asm__("d_09d04e94");
extern const CHBTraceInfo traceRead __asm__("d_09d04ea0");
extern const char sCFileIOFileOpenReturned[] __asm__("s_096e707c");
extern const char sFileCannotBeOpenedReason[] __asm__("s_096e709c");
extern const char sText[] __asm__("s_096e7140");
extern const char sHwNumberSpareNumber[] __asm__("s_096e7144");
extern const char sMntEfsExtendedTnrrefCsv[] __asm__("s_096e7168");
extern const char sStatError[] __asm__("s_096e7188");
extern const char sSizeofBuffer[] __asm__("s_096e7198");
extern const char sReadError[] __asm__("s_096e71ac");
extern const char sText2[] __asm__("s_096e71bc");
extern const char sText3[] __asm__("s_096e71c0");
extern const char sFirstLineWithoutLinefeed[] __asm__("s_096e71c4");
extern const char sLine[] __asm__("s_096e71e4");
extern const char sLastLineWithoutLinefeed[] __asm__("s_096e71f0");
extern const char sFileCannotBeClosedReason[] __asm__("s_096e7210");

extern "C" int open(const char *name, int flags, ...) __asm__("FUN_0804b9a8");
extern "C" int read(int file, void *data, unsigned size) __asm__("FUN_0804af98");
extern "C" int close(int file) __asm__("FUN_0804d12c");
extern "C" int stat(const char *name, struct stat *status) __asm__("FUN_08049264");
extern "C" int *__get_errno_ptr(void) __asm__("FUN_0804acc0");
extern "C" const char *strerror(int error) __asm__("FUN_080491bc");

struct stat {
    int m_0[2];
    int st_size;
    int m_12[15];
};

extern int s_file __asm__("d_09a50418");
extern int s_failed __asm__("d_09a50414");

int CFileIO::open(const char *name, int flags)
{
    CHBTrace trace(&traceOpen);
    int opened = 1;
    s_file = ::open(name, flags);
    trace.info(sCFileIOFileOpenReturned, s_file);
    if (s_file == -1) {
        if (trace.isEnabled(2))
            traceFatal(trace, sFileCannotBeOpenedReason, name, strerror(*__get_errno_ptr()));
        opened = 0;
    }
    return opened;
}

int CMUSparePartNumberFileReader::parseLine(const CHBString &line, const CHBString &number)
{
    CHBTrace trace(&traceParseLine);
    CHBStringIterator separator = line.find(sText, line.begin());
    if (line.end() != separator) {
        if (left(line, separator) == number) {
            trace.info(sHwNumberSpareNumber, left(line, separator).c_str(),
                       line.mid(separator + 1).c_str());
            CMUSparePartNumberEvent(1, line.mid(separator + 1)).send();
            return 1;
        }
    }
    return 0;
}

void CMUSparePartNumberFileReader::parse(const CHBString &hardwareNumber)
{
    CHBTrace trace(&traceParse);
    struct stat status;
    if (::stat(sMntEfsExtendedTnrrefCsv, &status) == -1) {
        if (trace.isEnabled(2))
            traceFatal(trace, sStatError, strerror(*__get_errno_ptr()));
        CMUSparePartNumberEvent(1).send();
        return;
    }
    CByteArray buffer(status.st_size);
    if (trace.isEnabled(64))
        trace.debug(sSizeofBuffer, buffer.size());
    if (::read(s_file, buffer.data(), buffer.size()) == -1) {
        if (trace.isEnabled(2))
            traceFatal(trace, sReadError, strerror(*__get_errno_ptr()));
        CMUSparePartNumberEvent(1).send();
        return;
    }
    buffer.write(sText2, 1, buffer.size());
    CHBString text(buffer.data());
    CHBString number(hardwareNumber);
    toUpper(number);
    toUpper(text);
    CHBStringIterator lineEnd = text.find(sText3, text.begin());
    if (text.end() == lineEnd) {
        trace.info(sFirstLineWithoutLinefeed, text.c_str());
        if (parseLine(text, number))
            return;
    }
    while (text.end() != lineEnd) {
        CHBString line = left(text, lineEnd);
        if (!line.isEmpty()) {
            trace.info(sLine, line.c_str());
            if (parseLine(line, number))
                return;
        }
        text = text.mid(lineEnd + 1);
        lineEnd = text.find(sText3, text.begin());
    }
    if (!text.isEmpty()) {
        trace.info(sLastLineWithoutLinefeed, text.c_str());
        if (parseLine(text, number))
            return;
    }
    CMUSparePartNumberEvent(1).send();
}

void CMUSparePartNumberFileReader::read(const CHBString &number)
{
    CHBTrace trace(&traceRead);
    int opened = file()->open(sMntEfsExtendedTnrrefCsv, 0);
    switch (opened) {
    case 1:
        parse(number);
        break;
    case 0:
        CMUSparePartNumberEvent(0).send();
        return;
    }
    if (::close(s_file) == -1) {
        s_failed = 1;
        if (trace.isEnabled(2))
            traceFatal(trace, sFileCannotBeClosedReason, sMntEfsExtendedTnrrefCsv,
                        strerror(*__get_errno_ptr()));
    }
}
