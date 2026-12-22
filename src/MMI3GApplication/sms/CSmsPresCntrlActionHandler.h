#ifndef CSMSPRESCNTRLACTIONHANDLER_H
#define CSMSPRESCNTRLACTIONHANDLER_H

#include "CSmsPresentationController.h"

class CSmsPresCntrlActionHandler {
public:
    void prepareDevice() __asm__("FUN_08969d64");
    void disconnectDevice() __asm__("FUN_08969c84");
    void namesReceived(const CStringList &names) __asm__("FUN_0896984c");

private:
    void *m_vtable;
    int m_4;
    CSmsPresentationController *m_controller;
};

#endif
