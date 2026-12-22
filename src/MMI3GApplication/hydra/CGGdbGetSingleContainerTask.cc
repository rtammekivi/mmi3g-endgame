/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: memset=0x0804b7cc _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZTV27CGGdbGetSingleContainerTask=0x09810090 */
#include "CGGdbController.h"

extern const CGnTraceContext traceCreate __asm__("d_09810444");
extern const char textTaskNotNull[] __asm__("s_098102b4");
extern const char textCanNotInstantiate[] __asm__("s_098102d4");

bool CGGdbGetSingleContainerTask::create(CGGdbController *controller, SGGdbDatabase *database, int token, int client,
                                         unsigned layer, unsigned long long container,
                                         CGGdbGetSingleContainerTask *&task)
{
    CGnTraceScope trace(&traceCreate);
    task = new CGGdbGetSingleContainerTask(controller, database);
    if (!task) {
        GN_ASSERT(&traceCreate, GnError, 86, textTaskNotNull, (textCanNotInstantiate));
        return false;
    }
    task->m_token = token;
    task->m_client = client;
    task->m_layer = layer;
    task->m_position = container;
    return true;
}
