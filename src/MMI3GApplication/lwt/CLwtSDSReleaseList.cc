/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN13CLwtSDSFileIOC1Ev=0x08f238a4 _ZN13CLwtSDSFileIOD1Ev=0x08f23978 */
#pragma interface

#include "CLwtSDSFileIO.h"
#include "CLwtSDSListRequest.h"
#include "lwtTracing.h"

extern const char fileNotDeleted[] __asm__("s_0991fd84");
extern const char dataInvalid[] __asm__("s_0991fdc8");
extern const char requestMissing[] __asm__("s_0991fe08");
extern const char resultMissing[] __asm__("s_0991fe48");

class CLwtSDSReleaseList : public CLwtJobBase {
public:
    enum { ResultType = 8 };

    virtual int handleRequest(CNavDataQueue *queue) __asm__("FUN_08f165e8");
};

int CLwtSDSReleaseList::handleRequest(CNavDataQueue *queue)
{
    int isHandled = 0;
    SLwtSDSReleaseRequest *request = (SLwtSDSReleaseRequest *)getRequest(queue);
    SLwtSDSReleaseResult *result = (SLwtSDSReleaseResult *)getResultMessage(request, sizeof *result, ResultType);
    if (isSet(request) & isSet(result)) {
        result->m_isDeleted = 0;
        if (request->m_name && *request->m_name) {
            CLwtSDSFileIO file;
            result->m_isDeleted = file.deleteFile(request->m_name);
            if (!result->m_isDeleted)
                lwtTrace(lwtTraceInfo, fileNotDeleted, request->m_name);
            releaseResultMessage(request, sizeof *result);
            isHandled = 1;
        } else {
            lwtTrace(lwtTraceInfo, dataInvalid);
        }
    } else {
        if (!request)
            lwtTrace(lwtTraceInfo, requestMissing);
        if (!result)
            lwtTrace(lwtTraceInfo, resultMissing);
    }
    return isHandled;
}
