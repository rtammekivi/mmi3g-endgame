/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGTelDevPhone.h"

extern const CHBTraceInfo traceTelDevPhone __asm__("d_09cddca4");
extern const char msgUssd[] __asm__("s_09530324");
extern const char msgUssdMore[] __asm__("s_09530348");
extern const char msgUssdDone[] __asm__("s_095303a4");
extern const char msgUssdNone[] __asm__("s_095303f8");
extern const char errUssd[] __asm__("s_09530458");
extern const char strEmpty[] __asm__("s_095302ec");

void CSGTelDevPhone::Evnt_PhoneEvUssd(const CHBString &data, const int &b, const int &c, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgUssd);
    if (gcf == 0) {
        int *base = (int *)((char *)this + 0x23c);
        if (base[13] != 0) {
            CHBString *text = (CHBString *)((char *)this + 0x274);
            text->append(data);
            if (c == 6) {
                trace.info(msgUssdMore);
            } else {
                trace.info(msgUssdDone);
                (*(CbFnS3 *)(*(char **)callbacks() + 0x15c))(callbacks(), text, &b, &c);
                base[13] = gcf;
                *text = strEmpty;
            }
        } else {
            trace.info(msgUssdNone);
            (*(CbFnS3 *)(*(char **)callbacks() + 0x15c))(callbacks(), &data, &b, &c);
        }
    } else {
        trace.error(errUssd);
    }
}
