/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN13CLwtListEntryC1EPKct=0x08f1aaf8 _ZN12CLwtNameListC1Ev=0x08f1f4cc _ZN12CLwtNameListD1Ev=0x08f1f56c _ZN14SLwtNameResultC1Ev=0x08301d88 sprintf=0x0804bf58 memcpy=0x08049910 */
#include "CLwtLitAccess.h"
#include "CLwtNameListRequest.h"
#include "CLwtNameTable.h"
#include "lwtTracing.h"

extern "C" {
int sprintf(char *text, const char *format, ...);
}

extern const char verificationMode[] __asm__("s_099215a4");
extern const char noFormat[] __asm__("d_099215e8");
extern const char tableFormat[] __asm__("s_099215ec");
extern const char noPosition[] __asm__("d_0943586c");

struct SLwtNameListRequest {
    CNavDataQueue *m_queue;
    int m_4;
    unsigned short m_job;
    unsigned short m_handle;
    int m_values[2];
    CLwtColumns m_columns;
    unsigned m_sortFlags;
    unsigned m_flags;
    char m_text[120];
    unsigned m_amount;
    int m_isBackward;
};

CLwtListReply *getListReply(CLwtJobBase *job, void *request, int size) __asm__("FUN_08f0da54");
int hasEntries(const CLwtListReply *reply) __asm__("FUN_08f03372");

static inline int isDifferent(int first, int second)
{
    return first != second;
}

void CLwtNameListRequest::getVerificationMode(const CISLitColumns *columns, int *selectable, int *final)
{
    *selectable = VerifyResult;
    *final = VerifyResult;
    switch ((int)columns->m_type) {
    case 2:
        *selectable = VerifyNever;
        *final = VerifyColumn;
        break;
    case 24:
        if (!columns->m_columns[3].m_text[0] && !columns->m_columns[2].m_text[0]) {
            *selectable = VerifyColumn;
            *final = VerifyNever;
        }
        break;
    case 26:
    case 27:
        *selectable = VerifyColumn;
        *final = VerifyColumn;
        break;
    }
    lwtTrace(lwtTraceInfo, verificationMode, columns->m_type, *selectable, *final);
}

int CLwtNameListRequest::handleRequest(CNavDataQueue *queue)
{
    SLwtNameListRequest *request = (SLwtNameListRequest *)getRequest(queue);
    CLwtListReply *reply = getListReply(this, request, CLwtListReply::getMaximumSize());
    if (reply) {
        reply->init(request->m_job, request->m_handle);
        CLwtNameTable *table = 0;
        if (request->m_flags & 0x70) {
            table = getLwtLitAccess()->getNameTable();
            if (table) {
                char format[64];
                sprintf(format, tableFormat, request->m_flags >> 4 & 1 ? m_nameFormat : noFormat, request->m_flags >> 5 & 1 ? m_cityFormat : noFormat, request->m_flags >> 6 & 1 ? m_stateFormat : noFormat);
                table->setFormat(format);
                table->setSchema(CLwtNameTable::SchemaStreet);
            }
        }
        const char *text = isDifferent(request->m_columns.m_type, 33) & isDifferent(request->m_columns.m_type, 27) ? request->m_text : 0;
        m_details.select(request->m_flags, noPosition);
        CLwtNameList list;
        list.search(&request->m_columns, request->m_amount, request->m_isBackward, table, text);
        int selectable;
        int final;
        getVerificationMode(&request->m_columns, &selectable, &final);
        SLwtNameResult result;
        while (list.getNext(&result)) {
            int isFinal;
            int isSelectable;
            if (selectable == VerifyColumn || final == VerifyColumn) {
                CISLitColumns columns = request->m_columns;
                verify(&columns, result.m_name, &isSelectable, &isFinal);
            }
            if (selectable == VerifyResult)
                isSelectable = result.m_376[0] ^ 1;
            else if (selectable != VerifyColumn)
                isSelectable = !selectable;
            if (final == VerifyResult)
                isFinal = result.m_376[0];
            else if (final != VerifyColumn)
                isFinal = !final;
            if (!writeEntry(reply, &result, isSelectable, isFinal))
                break;
        }
        if (hasEntries(reply)) {
            reply->setHasNext(list.getHasNext());
            reply->setHasPrevious(list.getHasPrevious());
        }
        releaseResultMessage(request, reply->getSize());
    }
    return 1;
}
