/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN14CNavVoiceEntryC1Ev=0x08560a74 _Z10hbListCopyI14CNavVoiceEntryEvPT_PKS1_i=0x08566804 _ZN7CHBListI14CNavVoiceEntryE6insertEiiPKS0_=0x08566864 _Z10hbListCopyI17CNavMessageRecordEvPT_PKS1_i=0x0856a338 _ZN7CHBListI17CNavMessageRecordE7reserveEi=0x08576aa4 _ZN14CSystemFscListC1Ev=0x08099b5c _ZN14CSystemFscListD1Ev=0x080728e0 _ZN16CGMapTrafficAreaC1Ev=0x08d65b54 _ZN16CGMapTrafficAreaD1Ev=0x0811175c */
class CNavPersistenceNotifier {
public:
    void notify(int id) __asm__("FUN_0811e570");

private:
    int m_0[23];
};

class CGMapTrafficArea {
public:
    CGMapTrafficArea();
    ~CGMapTrafficArea();
    CGMapTrafficArea &operator=(const CGMapTrafficArea &other) __asm__("FUN_08d65c50");

    int m_0;
    int m_id;
    int m_8[5];
};

class CTrafficAreaList {
public:
    const int &count() const { return m_count; }
    CGMapTrafficArea &operator[](int index) __asm__("FUN_0856cd44");

private:
    int m_count;
    int m_4[9];
};

class CPMapAppTMCConfig {
public:
    void selectMessage(const int &id) __asm__("FUN_0856cd88");

private:
    int m_0[5];
    CNavPersistenceNotifier m_notifier;
    int m_112[4];
    CTrafficAreaList m_areas;
    CGMapTrafficArea m_selectedArea;
};

void CPMapAppTMCConfig::selectMessage(const int &id)
{
    m_selectedArea = CGMapTrafficArea();
    for (unsigned short i = 0; i < m_areas.count(); i++) {
        if (id == m_areas[i].m_id) {
            m_selectedArea = m_areas[i];
            break;
        }
    }
    m_notifier.notify(0);
}
