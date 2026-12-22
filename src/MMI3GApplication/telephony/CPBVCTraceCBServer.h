#ifndef CPBVCTRACECBSERVER_H
#define CPBVCTRACECBSERVER_H

#include "CHBString.h"
#include "CHBTrace.h"
#include "CTelList.h"

class CConsoleCommand;
class CConsoleArg;

class CPBVCTraceCBServer {
public:
    CPBVCTraceCBServer();
    static CPBVCTraceCBServer *getReference() __asm__("FUN_089a2db0");
    static int sendVCard() __asm__("FUN_089a30dc");
    int requestSendVCards(const CTelList<int> &ids, const CHBString &address) __asm__("FUN_089a2ca4");

private:
    char m_0[84];
    static CPBVCTraceCBServer *s_instance __asm__("d_09a50460");
};

void getArgInt(CConsoleCommand *command, CConsoleArg *arg, int *value) __asm__("FUN_0807c07c");
void getArgString(CConsoleCommand *command, CConsoleArg *arg, CHBString *value) __asm__("FUN_0807c09c");

#endif
