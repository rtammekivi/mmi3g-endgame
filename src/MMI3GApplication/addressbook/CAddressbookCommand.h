#ifndef CADDRESSBOOKCOMMAND_H
#define CADDRESSBOOKCOMMAND_H

#include "CHBTrace.h"
#include "CHBDmsSqlClient.h"

#pragma interface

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
    void respond(int error) { (m_handler->*m_response)(error); }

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

void rebuildOrder(CHBDmsSqlTransaction *transaction, int region) __asm__("FUN_08883a0c");

#endif
