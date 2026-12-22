/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN20CDatabaseInformationC1Ev=0x08085636 _ZN20CDatabaseInformationD1Ev=0x0808588c */
#include "CPNavUpdateCtrl.h"

int openFile(const char *path, const char *mode) __asm__("FUN_0804b778");
int closeFile(int file) __asm__("FUN_0804b98c");
void splitAt(CHBString &text, CHBString &token, const char *separator) __asm__("FUN_0857ef68");

extern const CHBTraceInfo traceWorker __asm__("d_09ce0e08");
extern const CHBString firstMediumPath __asm__("d_09ce0c0c");
extern const CHBString secondMediumPath __asm__("d_09ce0c08");
extern const CHBString thirdMediumPath __asm__("d_09ce0c04");
extern const CHBString fourthMediumPath __asm__("d_09ce0c00");
extern const CHBString diagnosisFile __asm__("d_09ce0c48");
extern int isAnswerSuppressed __asm__("d_09a37a7c");
extern const char sSlash[] __asm__("d_0956fca8");
extern const char sRb[] __asm__("d_0956f360");
extern const char sComment[] __asm__("d_0956fba4");
extern const char sAssignment[] __asm__("d_09570518");
extern const char sQuote[] __asm__("d_09570528");
extern const char sPartNumber[] __asm__("s_0957051c");
extern const char sApplicationSoftwareVersionNumber[] __asm__("s_0957052c");
extern const char sSystemName[] __asm__("s_09570550");
extern const char sInformationFormat[] __asm__("s_0957055c");
extern const char sInvalidMedium[] __asm__("s_09570434");
extern const char sDiagnosisFileNotFound[] __asm__("s_0957047c");
extern const char sDiagnosisFileFound[] __asm__("s_095704cc");
extern const char sReturns[] __asm__("s_09570568");
extern const char sDebugAnswer[] __asm__("s_095705a4");

void CPNavUpdateCtrl::requestGetDatabaseInformation(const int &medium)
{
    CHBTrace trace(&traceWorker);
    CDatabaseInformation bytes;
    CHBString path;
    CHBString file;
    CHBString information;
    switch (medium) {
    case 1:
        path = firstMediumPath;
        break;
    case 2:
        path = secondMediumPath;
        break;
    case 3:
        path = thirdMediumPath;
        break;
    case 4:
        path = fourthMediumPath;
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(sInvalidMedium, medium);
    }
    if (path.length() != 0) {
        file = path + CHBString(sSlash) + diagnosisFile;
        int stream = openFile(file.c_str(), sRb);
        if (stream == 0) {
            if (trace.isEnabled(64))
                trace.debug(sDiagnosisFileNotFound, file.c_str());
        } else {
            if (trace.isEnabled(64))
                trace.debug(sDiagnosisFileFound, file.c_str());
            {
                CHBString partNumber;
                CHBString softwareVersion;
                CHBString systemName;
                char line[260];
                while (readLine(stream, line, 256)) {
                    CHBString token;
                    CHBString text(line);
                    splitAt(text, token, sComment);
                    text = token;
                    splitAt(text, token, sAssignment);
                    token.trim();
                    if (token == CHBString(sPartNumber))
                        splitAt(text, partNumber, sQuote);
                    else if (token == CHBString(sApplicationSoftwareVersionNumber))
                        splitAt(text, softwareVersion, sQuote);
                    else if (token == CHBString(sSystemName))
                        splitAt(text, systemName, sQuote);
                }
                information.format(sInformationFormat, partNumber.c_str(), softwareVersion.c_str(), systemName.c_str());
                for (unsigned i = 0; i < information.length(); i++)
                    bytes.append(information.at(i));
            }
            if (stream)
                closeFile(stream);
        }
    }
    if (trace.isEnabled(64))
        trace.debug(sReturns, information.c_str());
    if (isAnswerSuppressed) {
        if (trace.isEnabled(64))
            trace.debug(sDebugAnswer);
        isAnswerSuppressed = 0;
    } else {
        m_listener->diagnosis()->responseGetDatabaseInformation(medium, bytes);
    }
}
