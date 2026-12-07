/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mme */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListI13CPlaybackModeEixEi=0x0878541c */
#pragma interface
#include "CHBTrace.h"
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

extern const CHBTraceInfo t08791820 __asm__("d_09cf8d0c");
extern const char m08791820[] __asm__("s_095f8164");
void q08791820(void *o, CHBString *s) __asm__("FUN_087c2ce0");

class C08791820 : public C_095fb50c_0 {
public:
    void setFolderForPlayMode(const unsigned long long &entryID, const long long &folderID, int b, int c,
                              const long long &contentType) __asm__("FUN_08791820");
    char m_pad[0x77c - 0x20];
    int m_playmode[0xb];
};

void C08791820::setFolderForPlayMode(const unsigned long long &entryID, const long long &folderID, int b, int c,
                                     const long long &contentType)
{
    CHBTrace trace(&t08791820);
    trace.info(m08791820, entryID, contentType);
    CHBString query;
    q08791820(*(void **)((char *)m_model + 132), &query);
    m_model->vf16(m_playmode[11]);
    m_tracksessions->setFolderForPlayMode(&m_model->modes()[m_playmode[11]], m_playmode[11], entryID, query);
}
