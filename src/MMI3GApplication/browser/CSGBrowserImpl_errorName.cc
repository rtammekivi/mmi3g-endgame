/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CSGBrowserImpl.h"

extern const char s_eGenericError[] __asm__("s_094e867c");
extern const char s_eErrFileOpen[] __asm__("s_094e868c");
extern const char s_eErrFileRead[] __asm__("s_094e869c");
extern const char s_eErrDNSInval[] __asm__("s_094e86ac");
extern const char s_eErrDNSNoServer[] __asm__("s_094e86bc");
extern const char s_eErrDNSTimedOut[] __asm__("s_094e86cc");
extern const char s_eErrDNSNotFound[] __asm__("s_094e86dc");
extern const char s_eErrTCPOpen[] __asm__("s_094e86ec");
extern const char s_eErrTCPConnect[] __asm__("s_094e86f8");
extern const char s_eErrTCPRead[] __asm__("s_094e8708");
extern const char s_eErrTCPWrite[] __asm__("s_094e8714");
extern const char s_eErrSSLConnect[] __asm__("s_094e8724");
extern const char s_eErrSSLHandshake[] __asm__("s_094e8734");
extern const char s_eErrSSLRead[] __asm__("s_094e8748");
extern const char s_eErrSSLWrite[] __asm__("s_094e8754");
extern const char s_eErrReqTimedout[] __asm__("s_094e8764");
extern const char s_eErrRspTimedout[] __asm__("s_094e8774");
extern const char s_eErrCacheNone[] __asm__("s_094e8784");
extern const char s_eErrCacheExpire[] __asm__("s_094e8794");
extern const char s_eErrAuthUnknown[] __asm__("s_094e87a4");
extern const char s_eErrAuthNoHeader[] __asm__("s_094e87b4");
extern const char s_eErrAuthFormat[] __asm__("s_094e87c8");
extern const char s_eErrAuthIgnored[] __asm__("s_094e87d8");
extern const char s_eErrRedirectFormat[] __asm__("s_094e87e8");
extern const char s_eErrRedirectCanceled[] __asm__("s_094e87fc");
extern const char s_eErrRedirectIgnored[] __asm__("s_094e8814");
extern const char s_eErrReqHeaderSizeOver[] __asm__("s_094e8828");
extern const char s_eErrReqBodySizeOver[] __asm__("s_094e8840");
extern const char s_eErrRspHeaderSizeOver[] __asm__("s_094e8854");
extern const char s_eErrReqTooManyContinue[] __asm__("s_094e886c");
extern const char s_eErrTLSIntolerant[] __asm__("s_094e8884");
extern const char s_eErrReqMsgHdrSizeOver[] __asm__("s_094e8898");
extern const char s_eErrContentEncoding[] __asm__("s_094e88b0");
extern const char s_eErrContentSizeover[] __asm__("s_094e88c4");
extern const char s_eErrContentNoContent[] __asm__("s_094e88d8");
extern const char s_eErrContentTooManyRedirect[] __asm__("s_094e88f0");
extern const char s_eErrContentTooManyAuth[] __asm__("s_094e890c");
extern const char s_eErrContentBadMimeType[] __asm__("s_094e8924");
extern const char s_eErrBrowserNoMemory[] __asm__("s_094e893c");
extern const char s_eErrBrowserNoImageMemory[] __asm__("s_094e8950");

CHBString CSGBrowserImpl::errorName(CBrowserError error)
{
    CHBString name;
    switch (error.m_code) {
    case 0:
        name = CHBString(s_eGenericError);
        break;
    case 1:
        name = CHBString(s_eErrFileOpen);
        break;
    case 2:
        name = CHBString(s_eErrFileRead);
        break;
    case 3:
        name = CHBString(s_eErrDNSInval);
        break;
    case 4:
        name = CHBString(s_eErrDNSNoServer);
        break;
    case 5:
        name = CHBString(s_eErrDNSTimedOut);
        break;
    case 6:
        name = CHBString(s_eErrDNSNotFound);
        break;
    case 7:
        name = CHBString(s_eErrTCPOpen);
        break;
    case 8:
        name = CHBString(s_eErrTCPConnect);
        break;
    case 9:
        name = CHBString(s_eErrTCPRead);
        break;
    case 10:
        name = CHBString(s_eErrTCPWrite);
        break;
    case 11:
        name = CHBString(s_eErrSSLConnect);
        break;
    case 12:
        name = CHBString(s_eErrSSLHandshake);
        break;
    case 13:
        name = CHBString(s_eErrSSLRead);
        break;
    case 14:
        name = CHBString(s_eErrSSLWrite);
        break;
    case 15:
        name = CHBString(s_eErrReqTimedout);
        break;
    case 16:
        name = CHBString(s_eErrRspTimedout);
        break;
    case 17:
        name = CHBString(s_eErrCacheNone);
        break;
    case 18:
        name = CHBString(s_eErrCacheExpire);
        break;
    case 19:
        name = CHBString(s_eErrAuthUnknown);
        break;
    case 20:
        name = CHBString(s_eErrAuthNoHeader);
        break;
    case 21:
        name = CHBString(s_eErrAuthFormat);
        break;
    case 22:
        name = CHBString(s_eErrAuthIgnored);
        break;
    case 23:
        name = CHBString(s_eErrRedirectFormat);
        break;
    case 24:
        name = CHBString(s_eErrRedirectCanceled);
        break;
    case 25:
        name = CHBString(s_eErrRedirectIgnored);
        break;
    case 26:
        name = CHBString(s_eErrReqHeaderSizeOver);
        break;
    case 27:
        name = CHBString(s_eErrReqBodySizeOver);
        break;
    case 28:
        name = CHBString(s_eErrRspHeaderSizeOver);
        break;
    case 29:
        name = CHBString(s_eErrReqTooManyContinue);
        break;
    case 30:
        name = CHBString(s_eErrTLSIntolerant);
        break;
    case 31:
        name = CHBString(s_eErrReqMsgHdrSizeOver);
        break;
    case 32:
        name = CHBString(s_eErrContentEncoding);
        break;
    case 33:
        name = CHBString(s_eErrContentSizeover);
        break;
    case 34:
        name = CHBString(s_eErrContentNoContent);
        break;
    case 35:
        name = CHBString(s_eErrContentTooManyRedirect);
        break;
    case 36:
        name = CHBString(s_eErrContentTooManyAuth);
        break;
    case 37:
        name = CHBString(s_eErrContentBadMimeType);
        break;
    case 38:
        name = CHBString(s_eErrBrowserNoMemory);
        break;
    case 39:
        name = CHBString(s_eErrBrowserNoImageMemory);
        break;
    default:
        name = CHBString(s_unknown);
    }
    return name;
}
