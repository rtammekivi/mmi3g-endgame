/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "libcImports.h"

struct CDSIQueueElement;
CDSIQueueElement *nextOf(CDSIQueueElement *element) __asm__("FUN_086fc3e6");
void setNext(CDSIQueueElement *element, CDSIQueueElement *next) __asm__("FUN_086fc3d6");
int checkFailed(int level, int line) __asm__("FUN_08c7b6ec");

struct CDSIQueue {
    void append(CDSIQueueElement *element) __asm__("FUN_086fc5f8");
    int m_count;
    CDSIQueueElement *m_head;
    CDSIQueueElement *m_tail;
};

void CDSIQueue::append(CDSIQueueElement *element)
{
    if (!element && !checkFailed(1, 190))
        return;
    if (m_count == 0) {
        m_head = element;
        m_tail = element;
    } else {
        setNext(m_tail, element);
        m_tail = element;
    }
    m_count++;
    if (!nextOf(m_tail))
        nextOf(m_tail);
    else
        checkFailed(1, 207);
    setNext(m_tail, (CDSIQueueElement *)-1);
}
