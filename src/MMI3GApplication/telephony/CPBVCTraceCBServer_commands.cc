/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN8CTelListIiEC1Ev=0x08099b5c _ZN8CTelListIiED1Ev=0x080728e0 _ZN8CTelListIiE6appendERKi=0x0806dfe8 _Znwj=0x0807e738 _ZN18CPBVCTraceCBServerC1Ev=0x089a2cf8 */

#include "CPBVCTraceCBServer.h"

extern CConsoleCommand sendVCardCommand __asm__("d_09d07a4c");
extern CConsoleArg addressArg __asm__("d_09d07a3c");
extern CConsoleArg countArg __asm__("d_09d07a2c");
extern CConsoleArg id0Arg __asm__("d_09d07a1c");
extern CConsoleArg id1Arg __asm__("d_09d07a0c");
extern CConsoleArg id2Arg __asm__("d_09d079fc");
extern CConsoleArg id3Arg __asm__("d_09d079ec");
extern CConsoleArg id4Arg __asm__("d_09d079dc");
extern CConsoleArg id5Arg __asm__("d_09d079cc");
extern CConsoleArg id6Arg __asm__("d_09d079bc");
extern CConsoleArg id7Arg __asm__("d_09d079ac");
extern CConsoleArg id8Arg __asm__("d_09d0799c");
extern CConsoleArg id9Arg __asm__("d_09d0798c");
extern const CHBTraceInfo d_09d07aac __asm__("d_09d07aac");
extern const CHBTraceInfo d_09d07ad0 __asm__("d_09d07ad0");

CPBVCTraceCBServer *CPBVCTraceCBServer::getReference()
{
    CHBTrace trace(&d_09d07aac);
    if (!s_instance)
        s_instance = new CPBVCTraceCBServer;
    return s_instance;
}

int CPBVCTraceCBServer::sendVCard()
{
    CHBTrace trace(&d_09d07ad0);
    CHBString address;
    int count = 0;
    int values[10];
    CTelList<int> ids;
    getArgString(&sendVCardCommand, &addressArg, &address);
    getArgInt(&sendVCardCommand, &countArg, &count);
    getArgInt(&sendVCardCommand, &id0Arg, &values[0]);
    getArgInt(&sendVCardCommand, &id1Arg, &values[1]);
    getArgInt(&sendVCardCommand, &id2Arg, &values[2]);
    getArgInt(&sendVCardCommand, &id3Arg, &values[3]);
    getArgInt(&sendVCardCommand, &id4Arg, &values[4]);
    getArgInt(&sendVCardCommand, &id5Arg, &values[5]);
    getArgInt(&sendVCardCommand, &id6Arg, &values[6]);
    getArgInt(&sendVCardCommand, &id7Arg, &values[7]);
    getArgInt(&sendVCardCommand, &id8Arg, &values[8]);
    getArgInt(&sendVCardCommand, &id9Arg, &values[9]);
    for (int i = 0; i < count; i++)
        ids.append(values[i]);
    getReference()->requestSendVCards(ids, address);
    return 0;
}
