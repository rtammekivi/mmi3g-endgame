/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CGSNavServerC1Ev=0x08dad2bc _ZN13CGSNavServiceC1Ev=0x08dae978 _ZN14CGSNavDialogueC1EP21CGSNavDialogueContext=0x08db1dec _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CGSNavDialogue.h"

class CGSNavService {
public:
    CGSNavService();
    CGSNavDialogueContext *context() __asm__("FUN_08dada0c");
    CHBString name() __asm__("FUN_08dad9e4");
    void connect(CGSNavDialogue *dialogue) __asm__("FUN_08dada20");

private:
    int m_0[21];
};

class CGSNavServer {
public:
    CGSNavServer();

private:
    CGSNavService m_service;
    CGSNavDialogue m_dialogue;
};

CGSNavServer::CGSNavServer() : m_dialogue(m_service.context())
{
    m_dialogue.reset(m_service.name().c_str());
    m_service.connect(&m_dialogue);
}
