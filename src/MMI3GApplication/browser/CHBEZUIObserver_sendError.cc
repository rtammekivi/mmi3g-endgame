/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CBrowserSerializableC2Ev=0x08f66b88 _ZN20CBrowserSerializableD2Ev=0x08f66bcc _ZN23CBrowserMemoryErrorDataC1ERK17CBrowserErrorInfo=0x083a5410 _ZN23CBrowserMemoryErrorDataD1Ev=0x083a5424 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CBrowserErrorInfo.h"
#include "CHBEZWorkerThread.h"

extern const char s_notDefined[] __asm__("s_094ef648");
extern const char s_sendError[] __asm__("s_094ef904");
extern const char s_fileOpen[] __asm__("s_094ef654");
extern const char s_fileRead[] __asm__("s_094ef664");
extern const char s_dnsInval[] __asm__("s_094ef674");
extern const char s_dnsNoServer[] __asm__("s_094ef684");
extern const char s_dnsTimedOut[] __asm__("s_094ef694");
extern const char s_dnsNotFound[] __asm__("s_094ef6a4");
extern const char s_tcpOpen[] __asm__("s_094ef6b4");
extern const char s_tcpConnect[] __asm__("s_094ef6c0");
extern const char s_tcpRead[] __asm__("s_094ef6d0");
extern const char s_tcpWrite[] __asm__("s_094ef6dc");
extern const char s_sslConnect[] __asm__("s_094ef6ec");
extern const char s_sslHandshake[] __asm__("s_094ef6fc");
extern const char s_sslRead[] __asm__("s_094ef710");
extern const char s_sslWrite[] __asm__("s_094ef71c");
extern const char s_reqTimedout[] __asm__("s_094ef72c");
extern const char s_rspTimedout[] __asm__("s_094ef73c");
extern const char s_cacheNone[] __asm__("s_094ef74c");
extern const char s_cacheExpire[] __asm__("s_094ef75c");
extern const char s_authUnknown[] __asm__("s_094ef76c");
extern const char s_authNoHeader[] __asm__("s_094ef77c");
extern const char s_authFormat[] __asm__("s_094ef790");
extern const char s_authIgnored[] __asm__("s_094ef7a0");
extern const char s_redirectFormat[] __asm__("s_094ef7b0");
extern const char s_redirectCanceled[] __asm__("s_094ef7c4");
extern const char s_redirectIgnored[] __asm__("s_094ef7dc");
extern const char s_reqHeaderSizeOver[] __asm__("s_094ef7f0");
extern const char s_reqBodySizeOver[] __asm__("s_094ef808");
extern const char s_rspHeaderSizeOver[] __asm__("s_094ef81c");
extern const char s_reqTooManyContinue[] __asm__("s_094ef834");
extern const char s_tlsIntolerant[] __asm__("s_094ef84c");
extern const char s_reqMsgHdrSizeOver[] __asm__("s_094ef860");
extern const char s_contentEncoding[] __asm__("s_094ef878");
extern const char s_contentSizeover[] __asm__("s_094ef88c");
extern const char s_contentNoContent[] __asm__("s_094ef8a0");
extern const char s_contentTooManyRedirect[] __asm__("s_094ef8b8");
extern const char s_contentTooManyAuth[] __asm__("s_094ef8d4");
extern const char s_contentBadMimeType[] __asm__("s_094ef8ec");

extern const CHBTraceInfo traceWarning __asm__("d_09cd9a08");

void CHBEZUIObserver::sendError(int window, int error)
{
    CHBTrace trace(&traceWarning);
    CBrowserErrorInfo info(window, 0, s_notDefined);
    switch (error) {
    case -300:
        info.m_error = 1;
        info.m_text = s_fileOpen;
        break;
    case -299:
        info.m_error = 2;
        info.m_text = s_fileRead;
        break;
    case -200:
        info.m_error = 3;
        info.m_text = s_dnsInval;
        break;
    case -199:
        info.m_error = 4;
        info.m_text = s_dnsNoServer;
        break;
    case -198:
        info.m_error = 5;
        info.m_text = s_dnsTimedOut;
        break;
    case -197:
        info.m_error = 6;
        info.m_text = s_dnsNotFound;
        break;
    case -196:
        info.m_error = 7;
        info.m_text = s_tcpOpen;
        break;
    case -195:
        info.m_error = 8;
        info.m_text = s_tcpConnect;
        break;
    case -194:
        info.m_error = 9;
        info.m_text = s_tcpRead;
        break;
    case -193:
        info.m_error = 10;
        info.m_text = s_tcpWrite;
        break;
    case -192:
        info.m_error = 11;
        info.m_text = s_sslConnect;
        break;
    case -191:
        info.m_error = 12;
        info.m_text = s_sslHandshake;
        break;
    case -190:
        info.m_error = 13;
        info.m_text = s_sslRead;
        break;
    case -189:
        info.m_error = 14;
        info.m_text = s_sslWrite;
        break;
    case -188:
        info.m_error = 15;
        info.m_text = s_reqTimedout;
        break;
    case -187:
        info.m_error = 16;
        info.m_text = s_rspTimedout;
        break;
    case -186:
        info.m_error = 17;
        info.m_text = s_cacheNone;
        break;
    case -185:
        info.m_error = 18;
        info.m_text = s_cacheExpire;
        break;
    case -184:
        info.m_error = 19;
        info.m_text = s_authUnknown;
        break;
    case -183:
        info.m_error = 20;
        info.m_text = s_authNoHeader;
        break;
    case -182:
        info.m_error = 21;
        info.m_text = s_authFormat;
        break;
    case -181:
        info.m_error = 22;
        info.m_text = s_authIgnored;
        break;
    case -180:
        info.m_error = 23;
        info.m_text = s_redirectFormat;
        break;
    case -179:
        info.m_error = 24;
        info.m_text = s_redirectCanceled;
        break;
    case -178:
        info.m_error = 25;
        info.m_text = s_redirectIgnored;
        break;
    case -177:
        info.m_error = 26;
        info.m_text = s_reqHeaderSizeOver;
        break;
    case -176:
        info.m_error = 27;
        info.m_text = s_reqBodySizeOver;
        break;
    case -175:
        info.m_error = 28;
        info.m_text = s_rspHeaderSizeOver;
        break;
    case -174:
        info.m_error = 29;
        info.m_text = s_reqTooManyContinue;
        break;
    case -173:
        info.m_error = 30;
        info.m_text = s_tlsIntolerant;
        break;
    case -172:
        info.m_error = 31;
        info.m_text = s_reqMsgHdrSizeOver;
        break;
    case -171:
        info.m_error = 32;
        info.m_text = s_contentEncoding;
        break;
    case -600:
        info.m_error = 33;
        info.m_text = s_contentSizeover;
        break;
    case -599:
        info.m_error = 34;
        info.m_text = s_contentNoContent;
        break;
    case -598:
        info.m_error = 35;
        info.m_text = s_contentTooManyRedirect;
        break;
    case -597:
        info.m_error = 36;
        info.m_text = s_contentTooManyAuth;
        break;
    case -596:
        info.m_error = 37;
        info.m_text = s_contentBadMimeType;
        break;
    }
    trace.info(s_sendError, info.m_text.c_str(), info.m_error, info.m_window);
    postEvent(CBrowserMemoryErrorData(info));
}
