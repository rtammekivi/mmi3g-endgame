/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffPresCtrl.h"

extern const CHBTraceInfo tiParkingSystem __asm__("d_09d01c98");
extern const char sRvcMode[] __asm__("s_096a76ec");
extern const char sShowPopup[] __asm__("s_096a774c");
extern const char sActivateRvc[] __asm__("s_096a7778");
extern const char sSvcMode[] __asm__("s_096a77b4");
extern const char sActivateSvc[] __asm__("s_096a7810");
extern const char sCancelPopup[] __asm__("s_096a784c");
extern const char sCancelPopupSvc[] __asm__("s_096a78a0");

struct CAttributeNotifier {
    char pad[208];
    int rvcMode;
    int svcMode;
    char pad2[276 - 216];
    int m_state;
    const int &getRvcMode() const { return rvcMode; }
    const int &getSvcMode() const { return svcMode; }
    const int &getState() const { return m_state; }
    void showRvcPopup(const int *mode, int a) __asm__("FUN_0915e600");
    void activateRvc(const int *mode) __asm__("FUN_0915e4e0");
    void showSvcPopup(const int *mode, int a) __asm__("FUN_0915e550");
    void activateSvc(const int *mode) __asm__("FUN_0915e590");
};

void processParkingSystemEvent(COnOffPresCtrl *self, const SOnOffEvent *e) __asm__("FUN_088d8ab8");
void processParkingSystemEvent(COnOffPresCtrl *self, const SOnOffEvent *e)
{
    CHBTrace t(&tiParkingSystem);
    unsigned id = e->id;
    int rvc = self->notifier->getRvcMode();
    int state = self->notifier->getState();
    int svc = self->notifier->getSvcMode();
    switch (id) {
    case 0xc000000d:
        t.info(sRvcMode, rvc);
        if (state == 2 && (rvc == 2 || rvc == 3)) {
            t.info(sShowPopup);
            if (svc == 1)
                self->notifier->showRvcPopup(&svc, 0);
            self->notifier->activateRvc(&rvc);
            t.info(sActivateRvc);
            self->fsm.activateRearCam();
        }
        break;
    case 0xc000000e:
        t.info(sSvcMode, svc);
        if (state == 2 && svc == 1) {
            t.info(sShowPopup);
            if (rvc == 2 || rvc == 3)
                self->notifier->showSvcPopup(&rvc, 0);
            self->notifier->activateSvc(&svc);
            t.info(sActivateSvc);
            self->fsm.activateRearCam();
        }
        break;
    case 0x80000000:
        if (state == 2 && (rvc == 2 || rvc == 3)) {
            t.info(sCancelPopup);
            self->notifier->showSvcPopup(&rvc, 0);
            if (svc != 1)
                self->fsm.cancelRearCam();
        }
        break;
    case 0x80000002:
        if (state == 2 && svc == 1) {
            t.info(sCancelPopupSvc);
            self->notifier->showRvcPopup(&svc, 0);
            if (!(rvc == 2 || rvc == 3))
                self->fsm.cancelRearCam();
        }
        break;
    }
}
