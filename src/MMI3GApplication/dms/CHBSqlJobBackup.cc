/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN20CHBSqlJobBackupEventC1EiiRK12CHBSqlResultRK9CHBString=0x08320f6c _ZN20CHBSqlJobBackupEventD1Ev=0x08320ffc _ZTV20CHBSqlJobBackupEvent=0x094887a8 _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#pragma interface

#include "CHBSqlStatement.h"

extern const char msgShutdown[] __asm__("s_09488828");
extern const char msgAborted[] __asm__("s_09488844");
extern const char backupSuffix[] __asm__("s_09488864");
extern const char msgWriteFailed[] __asm__("s_0948886c");
extern const char msgReadFailed[] __asm__("s_09488898");
extern const char msgCopyFailed[] __asm__("s_094888cc");

void *operator new[](unsigned size) throw();
int *errorNumber() __asm__("FUN_0804acc0");
int hbOpen(const char *path, int flags, int mode) __asm__("FUN_08331918");
int hbClose(int file) __asm__("FUN_0833192c");
int hbRead(int file, void *data, int size) __asm__("FUN_083319d0");
int hbWrite(int file, const void *data, int size) __asm__("FUN_08331954");
int hbUnlink(const char *path) __asm__("FUN_08331a1c");
int hbFileSize(const char *path) __asm__("FUN_08331a58");

class CHBSqlJobBackupEvent : public CHBSqlJobEvent {
public:
    CHBSqlJobBackupEvent(int client, int id, const CHBSqlResult &result, const CHBString &message);
    virtual ~CHBSqlJobBackupEvent();
    void send() const __asm__("FUN_08321434");
};

class CHBSqlJobBackup : public CHBSqlJob {
public:
    CHBSqlJobBackup(int client, int id, CHBSqlDatabase *database);
    virtual ~CHBSqlJobBackup();
    virtual int execute() __asm__("FUN_08321100");
    virtual void vf4_WorkerJob();
    virtual void sendResult() __asm__("FUN_08321454");

private:
    bool isAborted() __asm__("FUN_083210b0");

    int m_aborted;
    CHBString m_message;
};

CHBSqlJobBackupEvent::CHBSqlJobBackupEvent(int client, int id, const CHBSqlResult &result, const CHBString &message)
    : CHBSqlJobEvent(client, id, result, message)
{
}

bool CHBSqlJobBackup::isAborted()
{
    if (m_shutdown) {
        m_result.set(SQL_SHUTDOWN);
        m_message = msgShutdown;
    } else if (m_aborted) {
        m_result.set(SQL_ABORTED);
        m_message = msgAborted;
    }
    return m_result.isOk() ? false : true;
}

int CHBSqlJobBackup::execute()
{
    m_result.set(SQL_OK);
    CHBString source = m_database->path();
    CHBString target = m_database->path() + CHBString(backupSuffix);
    if (m_database->isOpen()) {
        int input = hbOpen(source.c_str(), 0, 256);
        if (input != -1) {
            int output = hbOpen(target.c_str(), 769, 128);
            if (output != -1) {
                int size = hbFileSize(source.c_str());
                int copied = 0;
                int block = size;
                if (size > 102400)
                    block = 102400;
                if (block > 0) {
                    char *buffer = new char[block];
                    if (buffer) {
                        while (m_result.isOk()) {
                            int length = hbRead(input, buffer, block);
                            if (length > 0) {
                                if (!isAborted()) {
                                    if (hbWrite(output, buffer, length) != length) {
                                        m_result.set(SQL_IO_ERROR);
                                        m_message.format(msgWriteFailed, *errorNumber());
                                    } else {
                                        copied += length;
                                        if (size > copied)
                                            isAborted();
                                    }
                                }
                            } else if (length < 0) {
                                m_result.set(SQL_IO_ERROR);
                                m_message.format(msgReadFailed, *errorNumber());
                            } else {
                                break;
                            }
                        }
                        delete[] buffer;
                    } else {
                        m_result.set(SQL_IO_ERROR);
                        m_message = msgCopyFailed;
                    }
                }
                hbClose(output);
                if (!m_result.isOk())
                    hbUnlink(target.c_str());
            }
            hbClose(input);
        }
    } else {
        m_result = CHBSqlResult(m_database->errorCode());
        m_message = m_database->errorMessage();
    }
    sendResult();
    return 1;
}

void CHBSqlJobBackup::sendResult()
{
    CHBSqlJobBackupEvent(m_client, m_id, m_result, m_message).send();
}
