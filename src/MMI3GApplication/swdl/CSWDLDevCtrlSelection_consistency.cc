/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN14CSwdlInputFileC1Ev=0x086e6200 _ZN14CSwdlInputFileD1Ev=0x086e6554 sscanf=0x0804b4d8 */
#include "CHBTrace.h"
#include "CSWDLDevCtrlSelection.h"
#include "CSwdlFile.h"

extern "C" int sscanf(const char *s, const char *format, ...);

extern const CHBTraceInfo tiSelection __asm__("d_09ce3138");
extern const char versionFilePath[] __asm__("s_095a7428");
extern const char sectionPrefix[] __asm__("s_095a744c");
extern const char modulesPrefix[] __asm__("s_095a7454");
extern const char nameEnd[] __asm__("s_095a7398");
extern const char valueStart[] __asm__("s_095a60b0");
extern const char numberFormat[] __asm__("s_095a5d00");

static inline int hasErrors(int errors)
{
    if (errors)
        return 1;
    return 0;
}

void CSWDLDevCtrlSelection::checkConsistency(int &isConsistent, unsigned short &errors)
{
    CHBTrace trace(&tiSelection);
    errors = 0;
    CSwdlString section;
    CSwdlInputFile input;
    if (input.open(versionFilePath, 1, 1)) {
        CSwdlString line;
        int inModules = 0;
        int position = -1;
        CSwdlString name;
        CSwdlString value;
        if (hasErrors(errors)) {
        }
        unsigned number = 0;
        int end = -1;
        while (input.readLine(line)) {
            if (!inModules) {
                if ((line.contains(sectionPrefix, 0) && (position = line.indexOf(valueStart, 0)) != -1) != 0) {
                    section = line.mid(position);
                    section = section.trimmed();
                } else if (line.contains(modulesPrefix, 0)) {
                    inModules = 1;
                }
            } else {
                if (((position = line.indexOf(nameEnd, 0)) != -1 && (end = line.indexOf(valueStart, 0)) != -1) != 0) {
                    name = line.mid(0, position);
                    name = name.trimmed();
                    value = line.mid(end + 1);
                    value = value.trimmed();
                    sscanf(value.c_str(), numberFormat, &number);
                    if (!isExpectedVersion(name, number))
                        errors |= 2;
                }
            }
        }
    }
    compareVersions(errors);
    isConsistent = errors == 0;
}
