/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

extern const char nameGenericError[] __asm__("s_0965439c");
extern const char nameErrFileOpen[] __asm__("s_096543ac");
extern const char nameErrFileRead[] __asm__("s_096543bc");
extern const char nameErrDNSInval[] __asm__("s_096543cc");
extern const char nameErrDNSNoServer[] __asm__("s_096543dc");
extern const char nameErrDNSTimedOut[] __asm__("s_096543ec");
extern const char nameErrDNSNotFound[] __asm__("s_096543fc");
extern const char nameErrTCPOpen[] __asm__("s_0965440c");
extern const char nameErrTCPConnect[] __asm__("s_09654418");
extern const char nameErrTCPRead[] __asm__("s_09654428");
extern const char nameErrTCPWrite[] __asm__("s_09654434");
extern const char nameErrSSLConnect[] __asm__("s_09654444");
extern const char nameErrSSLHandshake[] __asm__("s_09654454");
extern const char nameErrSSLRead[] __asm__("s_09654468");
extern const char nameErrSSLWrite[] __asm__("s_09654474");
extern const char nameErrReqTimedout[] __asm__("s_09654484");
extern const char nameErrRspTimedout[] __asm__("s_09654494");
extern const char nameErrCacheNone[] __asm__("s_096544a4");
extern const char nameErrCacheExpire[] __asm__("s_096544b4");
extern const char nameErrAuthUnknown[] __asm__("s_096544c4");
extern const char nameErrAuthNoHeader[] __asm__("s_096544d4");
extern const char nameErrAuthFormat[] __asm__("s_096544e8");
extern const char nameErrAuthIgnored[] __asm__("s_096544f8");
extern const char nameErrRedirectFormat[] __asm__("s_09654508");
extern const char nameErrRedirectCanceled[] __asm__("s_0965451c");
extern const char nameErrRedirectIgnored[] __asm__("s_09654534");
extern const char nameErrReqHeaderSizeOver[] __asm__("s_09654548");
extern const char nameErrReqBodySizeOver[] __asm__("s_09654560");
extern const char nameErrRspHeaderSizeOver[] __asm__("s_09654574");
extern const char nameErrReqTooManyContinue[] __asm__("s_0965458c");
extern const char nameErrTLSIntolerant[] __asm__("s_096545a4");
extern const char nameErrReqMsgHdrSizeOver[] __asm__("s_096545b8");
extern const char nameErrContentEncoding[] __asm__("s_096545d0");

enum EBrowserError {
    eGenericError,
    eErrFileOpen,
    eErrFileRead,
    eErrDNSInval,
    eErrDNSNoServer,
    eErrDNSTimedOut,
    eErrDNSNotFound,
    eErrTCPOpen,
    eErrTCPConnect,
    eErrTCPRead,
    eErrTCPWrite,
    eErrSSLConnect,
    eErrSSLHandshake,
    eErrSSLRead,
    eErrSSLWrite,
    eErrReqTimedout,
    eErrRspTimedout,
    eErrCacheNone,
    eErrCacheExpire,
    eErrAuthUnknown,
    eErrAuthNoHeader,
    eErrAuthFormat,
    eErrAuthIgnored,
    eErrRedirectFormat,
    eErrRedirectCanceled,
    eErrRedirectIgnored,
    eErrReqHeaderSizeOver,
    eErrReqBodySizeOver,
    eErrRspHeaderSizeOver,
    eErrReqTooManyContinue,
    eErrTLSIntolerant,
    eErrReqMsgHdrSizeOver,
    eErrContentEncoding,
};

class CBrowserPresCtrl {
public:
    CHBString errorName(unsigned error) __asm__("FUN_08817620");
};

CHBString CBrowserPresCtrl::errorName(unsigned error)
{
    CHBString name;
    switch (error) {
    case eGenericError:
        name = CHBString(nameGenericError);
        break;
    case eErrFileOpen:
        name = CHBString(nameErrFileOpen);
        break;
    case eErrFileRead:
        name = CHBString(nameErrFileRead);
        break;
    case eErrDNSInval:
        name = CHBString(nameErrDNSInval);
        break;
    case eErrDNSNoServer:
        name = CHBString(nameErrDNSNoServer);
        break;
    case eErrDNSTimedOut:
        name = CHBString(nameErrDNSTimedOut);
        break;
    case eErrDNSNotFound:
        name = CHBString(nameErrDNSNotFound);
        break;
    case eErrTCPOpen:
        name = CHBString(nameErrTCPOpen);
        break;
    case eErrTCPConnect:
        name = CHBString(nameErrTCPConnect);
        break;
    case eErrTCPRead:
        name = CHBString(nameErrTCPRead);
        break;
    case eErrTCPWrite:
        name = CHBString(nameErrTCPWrite);
        break;
    case eErrSSLConnect:
        name = CHBString(nameErrSSLConnect);
        break;
    case eErrSSLHandshake:
        name = CHBString(nameErrSSLHandshake);
        break;
    case eErrSSLRead:
        name = CHBString(nameErrSSLRead);
        break;
    case eErrSSLWrite:
        name = CHBString(nameErrSSLWrite);
        break;
    case eErrReqTimedout:
        name = CHBString(nameErrReqTimedout);
        break;
    case eErrRspTimedout:
        name = CHBString(nameErrRspTimedout);
        break;
    case eErrCacheNone:
        name = CHBString(nameErrCacheNone);
        break;
    case eErrCacheExpire:
        name = CHBString(nameErrCacheExpire);
        break;
    case eErrAuthUnknown:
        name = CHBString(nameErrAuthUnknown);
        break;
    case eErrAuthNoHeader:
        name = CHBString(nameErrAuthNoHeader);
        break;
    case eErrAuthFormat:
        name = CHBString(nameErrAuthFormat);
        break;
    case eErrAuthIgnored:
        name = CHBString(nameErrAuthIgnored);
        break;
    case eErrRedirectFormat:
        name = CHBString(nameErrRedirectFormat);
        break;
    case eErrRedirectCanceled:
        name = CHBString(nameErrRedirectCanceled);
        break;
    case eErrRedirectIgnored:
        name = CHBString(nameErrRedirectIgnored);
        break;
    case eErrReqHeaderSizeOver:
        name = CHBString(nameErrReqHeaderSizeOver);
        break;
    case eErrReqBodySizeOver:
        name = CHBString(nameErrReqBodySizeOver);
        break;
    case eErrRspHeaderSizeOver:
        name = CHBString(nameErrRspHeaderSizeOver);
        break;
    case eErrReqTooManyContinue:
        name = CHBString(nameErrReqTooManyContinue);
        break;
    case eErrTLSIntolerant:
        name = CHBString(nameErrTLSIntolerant);
        break;
    case eErrReqMsgHdrSizeOver:
        name = CHBString(nameErrReqMsgHdrSizeOver);
        break;
    case eErrContentEncoding:
        name = CHBString(nameErrContentEncoding);
        break;
    }
    return name;
}
