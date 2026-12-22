#ifndef CADDRESSBOOKCOMMAND_H
#define CADDRESSBOOKCOMMAND_H

#include "CHBTrace.h"
#include "CHBDmsSqlClient.h"

#pragma interface

struct CMemberCall {
    int m_function;
    int m_offset;
};

#define memberCall(callback) (*(const CMemberCall *)&(callback))

class CAddressbookCommandHandler {
public:
    virtual void h0();
    virtual void h1();
    virtual int region();
};

class CAddressbookCommand : public CHBDmsSqlClientListener {
public:
    typedef void (CAddressbookCommandHandler::*Response)(int error);

    virtual ~CAddressbookCommand();
    virtual void performCommand();

protected:
    typedef void (*ResponseFunction)(void *handler, int error);

    ResponseFunction responseFunction() const
    {
        return (memberCall(m_response).m_function & 1)
            ? *(ResponseFunction *)(*(int *)((char *)m_handler + memberCall(m_response).m_offset)
                                    + memberCall(m_response).m_function - 1)
            : (ResponseFunction)memberCall(m_response).m_function;
    }
    void *responseTarget() const { return (char *)m_handler + memberCall(m_response).m_offset; }
    void respond(int error)
    {
        ResponseFunction function = responseFunction();
        function(responseTarget(), error);
    }

    CHBDmsSqlClient *m_dms;
    CAddressbookCommandHandler *m_handler;
    Response m_response;
};

class CAddressbookTransactionCommand : public CAddressbookCommand {
public:
    virtual ~CAddressbookTransactionCommand();

protected:
    void commit()
    {
        if (m_transaction != 0) {
            m_transaction->release();
            m_transaction = 0;
        }
    }
    void cancel()
    {
        if (m_transaction != 0) {
            m_transaction->rollback();
            m_transaction->release();
            m_transaction = 0;
        }
    }

    CHBDmsSqlTransaction *m_transaction;
};

class CAddressbookAddress;
class CAddressbookEntry;
class CAddressbookNavi;
class CAddressbookPhone;

int countPhones(const CAddressbookEntry &entry) __asm__("FUN_08883ce8");
unsigned validNavis(const CAddressbookEntry &entry) __asm__("FUN_08883d58");
long long hashcode(const char *data, unsigned size, unsigned long long polynomial) __asm__("FUN_08883dd0");
unsigned long long calcHashcode(const CAddressbookEntry &entry) __asm__("FUN_08883e58");
int navisWithContainer(const CAddressbookEntry &entry) __asm__("FUN_08884208");
void insertAddress(const long long &personId, const CAddressbookAddress &address, const CAddressbookNavi &navi,
                   const int &update, CHBDmsSqlTransaction &transaction) __asm__("FUN_08884498");
void insertPhone(const long long &personId, const CAddressbookPhone &phone, const int &update,
                 CHBDmsSqlTransaction &transaction) __asm__("FUN_08884724");
void insertPerson(const int &type, const CAddressbookEntry &entry, const int &update,
                  CHBDmsSqlTransaction &transaction) __asm__("FUN_08884860");
void normalizeInitial(CHBString &initial) __asm__("FUN_08889210");
void createWindowPerson(CHBDmsSqlTransaction *transaction, int region) __asm__("FUN_08883bc0");
void fillWindowPerson(CHBDmsSqlTransaction *transaction, int region) __asm__("FUN_08883afc");
void rebuildOrder(CHBDmsSqlTransaction *transaction, int region) __asm__("FUN_08883a0c");

#endif
