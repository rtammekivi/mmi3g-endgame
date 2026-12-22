/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CTelListIiEC1Ev=0x08099b5c _ZN22CTelephonyVCardServiceC2Ev=0x091c7c30 _ZN18CSGVCardClientBaseC2EPKc=0x08fddb44 _ZN22CSGBluetoothClientBaseC2EPKc=0x0913334c _ZTV10CVCardCtrl=0x0970a3cc _ZN10CVCardCtrlC1EP17CTelephonyContext=0x0899cb14 */

#include "CVCardCtrl.h"

extern const CHBTraceInfo d_09d075fc __asm__("d_09d075fc");
extern const char s_0970a60c[] __asm__("s_0970a60c");
extern const char s_0970a618[] __asm__("s_0970a618");

CVCardCtrl::CVCardCtrl(CTelephonyContext *context)
    : CSGVCardClientBase(s_0970a60c), CSGBluetoothClientBase(s_0970a618), m_context(context)
{
    CHBTrace trace(&d_09d075fc);
    CSGVCardClientBase::request(0x80000003, true);
    CPBVCTraceCBServer *server = CPBVCTraceCBServer::getInstance();
    if (server)
        server->setState(5, 4);
}
