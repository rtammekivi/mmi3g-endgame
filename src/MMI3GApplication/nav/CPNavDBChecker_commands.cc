/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN14CNavVoiceEntryC1Ev=0x08560a74 _Z10hbListCopyI14CNavVoiceEntryEvPT_PKS1_i=0x08566804 _ZN7CHBListI14CNavVoiceEntryE6insertEiiPKS0_=0x08566864 _Z10hbListCopyI17CNavMessageRecordEvPT_PKS1_i=0x0856a338 _ZN7CHBListI17CNavMessageRecordE7reserveEi=0x08576aa4 _ZN14CSystemFscListC1Ev=0x08099b5c _ZN14CSystemFscListD1Ev=0x080728e0 _ZN16CGMapTrafficAreaC1Ev=0x08d65b54 _ZN16CGMapTrafficAreaD1Ev=0x0811175c */
struct SDebugCommand;
struct SDebugArgument;

void readArgument(const SDebugCommand *command, const SDebugArgument *argument, int *value) __asm__("FUN_0807c07c");

class CSystemFscList {
public:
    CSystemFscList();
    ~CSystemFscList();
    void append(const int &fsc) __asm__("FUN_0806dfe8");

private:
    int m_0[4];
};

class CSystemFscReceiver {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void onSystemFSCsUpdate(const CSystemFscList &fscs, const int &status);
};

extern const SDebugCommand systemFSCsCommand __asm__("d_09ce0b34");
extern const SDebugArgument systemFSCsFirst __asm__("d_09ce0b24");
extern const SDebugArgument systemFSCsSecond __asm__("d_09ce0b14");
extern const SDebugArgument systemFSCsThird __asm__("d_09ce0b04");
extern const SDebugArgument systemFSCsFourth __asm__("d_09ce0af4");
extern CSystemFscReceiver *systemFscReceiver __asm__("d_09a37a68");

int setSystemFSCs() __asm__("FUN_08581a64");
int setSystemFSCs()
{
    if (systemFscReceiver != 0) {
        CSystemFscList fscs;
        int fsc;
        readArgument(&systemFSCsCommand, &systemFSCsFirst, &fsc);
        if (fsc != 0)
            fscs.append(fsc);
        readArgument(&systemFSCsCommand, &systemFSCsSecond, &fsc);
        if (fsc != 0)
            fscs.append(fsc);
        readArgument(&systemFSCsCommand, &systemFSCsThird, &fsc);
        if (fsc != 0)
            fscs.append(fsc);
        readArgument(&systemFSCsCommand, &systemFSCsFourth, &fsc);
        if (fsc != 0)
            fscs.append(fsc);
        systemFscReceiver->onSystemFSCsUpdate(fscs, 2);
    }
    return 1;
}
