/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 */
#include "CHBFunctionPropSingle.h"

struct CArrayWindow {
    unsigned short m_functionId;
    int m_receiver;
};

struct CArrayWindowEntry {
    int m_0;
    CArrayWindow *m_window;
};

class CArrayWindows {
public:
    CArrayWindowEntry &at(int index) __asm__("FUN_08096c14");
    int count() const { return m_count; }

private:
    int m_count;
};

class CArrayWindowSender {
public:
    void sendError(unsigned short functionId, unsigned char code, CHBMessageStream info, int receiver)
        __asm__("FUN_0809803c");

private:
    int m_0[8];
};

class CDynArrayMethod {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void sendResult(long long session);
    virtual void sendError(long long session, unsigned char code, const CHBMessageStream &info);
};

class CDynArrayMethods {
public:
    virtual void vf00();
    virtual void vf04();
    virtual CDynArrayMethod *insertMethod();
    virtual CDynArrayMethod *deleteMethod();
};

class CDynArrayRequest {
public:
    virtual ~CDynArrayRequest();

    int m_isAnswered;
};

class CDynArrayInsertRequests {
public:
    int remove(const long long &session) __asm__("FUN_080a5e84");

private:
    int m_0[8];
};

class CDynArrayDeleteRequests {
public:
    int remove(const long long &session) __asm__("FUN_080a662c");

private:
    int m_0[8];
};

class CChangedRows {
public:
    void clear() __asm__("FUN_080a546c");

private:
    int m_0[16];
};

class CHBFunctionPropMotherArrayMap : public CHBFunctionBase {
public:
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c();
    virtual void vfa0();
    virtual void vfa4();
    virtual void vfa8();
    virtual void vfac();
    virtual int sendWindow(CArrayWindow *window);

    int sendChanges() __asm__("FUN_0923ecf0");

private:
    CDynArrayRequest *findInsert(long long session) __asm__("FUN_080a7ca8");
    CDynArrayRequest *findDelete(long long session) __asm__("FUN_080a7cf0");
    void sendRows() __asm__("FUN_0923e618");

    int m_140[24];
    CDynArrayInsertRequests m_insertRequests;
    CDynArrayDeleteRequests m_deleteRequests;
    int m_isInserting;
    int m_isDeleting;
    long long m_session;
    int m_316[34];
    CChangedRows m_changedRows;
    CArrayWindowSender m_sender;
    CArrayWindows m_windows;
};

extern const CHBTraceInfo traceSendChanges __asm__("d_09d835fc");
extern const char sCHBFunctionPropMotherArrayMapCpp[] __asm__("s_099ef264");
extern const char sDynarrayInsWasAcceptedResultIsSend[] __asm__("s_099ef54c");
extern const char sDynArrayInsWasAborted[] __asm__("s_099ef578");
extern const char sDynarrayDelWasAcceptedResultIsSend[] __asm__("s_099ef594");
extern const char sDynArrayDelWasAborted[] __asm__("s_099ef5c0");

int CHBFunctionPropMotherArrayMap::sendChanges()
{
    CHBTrace trace(&traceSendChanges);
    int result = 0;
    if (m_isInserting && (m_block || (hbAssertFailed(1366, sCHBFunctionPropMotherArrayMapCpp), 0))) {
        CDynArrayMethod *method = reinterpret_cast<CDynArrayMethods *>(m_block)->insertMethod();
        if (!method) {
            hbAssertFailed(1370, sCHBFunctionPropMotherArrayMapCpp);
        } else {
            CDynArrayRequest *request = findInsert(m_session);
            if (request || m_session == 0) {
                if (request && !request->m_isAnswered) {
                    method->sendResult(m_session);
                    trace.info(sDynarrayInsWasAcceptedResultIsSend);
                }
                sendRows();
                if (request) {
                    m_insertRequests.remove(m_session);
                    delete request;
                }
                result = 1;
            } else {
                if (m_errorPending) {
                    method->sendError(m_session, m_pendingErrorCode, m_pendingErrorInfo);
                    m_errorPending = 0;
                } else {
                    method->sendError(m_session, 32, CHBMessageStream());
                }
                trace.info(sDynArrayInsWasAborted);
                result = 1;
            }
        }
        m_isInserting = 0;
    } else if (m_isDeleting && (m_block || (hbAssertFailed(1413, sCHBFunctionPropMotherArrayMapCpp), 0))) {
        CDynArrayMethod *method = reinterpret_cast<CDynArrayMethods *>(m_block)->deleteMethod();
        if (!method) {
            hbAssertFailed(1417, sCHBFunctionPropMotherArrayMapCpp);
        } else {
            CDynArrayRequest *request = findDelete(m_session);
            if (request || m_session == 0) {
                if (request && !request->m_isAnswered) {
                    method->sendResult(m_session);
                    trace.info(sDynarrayDelWasAcceptedResultIsSend);
                }
                sendRows();
                if (request) {
                    m_deleteRequests.remove(m_session);
                    delete request;
                }
                result = 1;
            } else {
                if (m_errorPending) {
                    method->sendError(m_session, m_pendingErrorCode, m_pendingErrorInfo);
                    m_errorPending = 0;
                } else {
                    method->sendError(m_session, 32, CHBMessageStream());
                }
                trace.info(sDynArrayDelWasAborted);
                result = 1;
            }
        }
        m_isDeleting = 0;
    } else if (m_errorPending) {
        if (m_replyPending) {
            for (int i = 0; i < m_windows.count(); i++) {
                CArrayWindow *window = m_windows.at(i).m_window;
                if (window->m_receiver == m_receiver)
                    m_sender.sendError(window->m_functionId, m_pendingErrorCode, m_pendingErrorInfo, m_receiver);
            }
            m_replyPending = 0;
            result = 1;
        }
    } else {
        for (int i = 0; i < m_windows.count(); i++) {
            CArrayWindow *window = m_windows.at(i).m_window;
            if (window)
                result = sendWindow(window);
        }
        m_changedRows.clear();
    }
    return result;
}
