/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
#include "COnOffDevCtrl.h"

void onOffDtor(COnOffDevCtrl *self) __asm__("FUN_085ffc34");

void onOffDtor(COnOffDevCtrl *self)
{
    char *p = (char *)self;
    char *sink = p + 20;
    char *f8 = p + 0xf8;
    char *b108 = p + 0x108;
    *(char **)p = vtOnOff;
    *(char **)sink = vtOnOffSink;
    *(char **)f8 = vtOnOffF8;
    *(char **)b108 = vtOnOff108;
    if (!hbCancelThread(self->m_ipcThread))
        hbAssertFailed(157, sOnOffFile);
    self->m_ipcThread = 0x7fff;
    self->m_timer.stop();
    hbFileDtor(&self->m_ipc);
    hbTimerDtor(&self->m_timer);
    onOff108Dtor(b108);
    onOffF8Dtor(f8);
    onOffSinkDtor(sink);
    onOffBaseDtor(p);
}
