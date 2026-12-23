/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN38CEngineeringAccessPresCtrlVersionInfosC1EP26CEngineeringAccessListener=0x0894f9d0 _ZN35CEngineeringAccessPresCtrlAmFmRadioC1EP26CEngineeringAccessListener=0x0894cc18 _ZN30CEngineeringAccessPresCtrlNaviC1EP26CEngineeringAccessListener=0x08946470 _ZN29CEngineeringAccessPresCtrlTmcC1EP26CEngineeringAccessListener=0x0893c938 _ZN32CEngineeringAccessPresCtrlSystemC1EP26CEngineeringAccessListener=0x089428b4 _ZN35CEngineeringAccessPresCtrlRadioUnitC1EP26CEngineeringAccessListener=0x0894bd80 _ZN28CEngineeringAccessPresCtrlTvC1EP26CEngineeringAccessListener=0x08945200 _ZN35CEngineeringAccessPresCtrlTelephonyC1EP26CEngineeringAccessListener=0x0893e36c _ZN29CEngineeringAccessPresCtrlTimC1EP26CEngineeringAccessListener=0x0893d4b8 _ZN32CEngineeringAccessPresCtrlConfigC1EP26CEngineeringAccessListener=0x0893becc _ZN36CEngineeringAccessPresCtrlTraceScopeC1EP26CEngineeringAccessListener=0x0893ad90 _ZN41CEngineeringAccessPresCtrlAudioManagementC1EP26CEngineeringAccessListener=0x0893893c _ZN37CEngineeringAccessPresCtrlAddressbookC1EP26CEngineeringAccessListener=0x089382bc _ZN29CEngineeringAccessPresCtrlSdsC1EP26CEngineeringAccessListener=0x08937f90 _ZN29CEngineeringAccessPresCtrlHddC1EP26CEngineeringAccessListener=0x08931dc0 _ZN22CEngineeringAccessMostC1EP19CSPHPersistenceStub=0x08929fa8 _ZN24CEngineeringAccessCradleC1EP19CSPHPersistenceStub=0x08929a74 _ZN27CEngineeringAccessBluetoothC1EP19CSPHPersistenceStub=0x0892f5f4 _ZN21CEngineeringAccessMmeC1EP19CSPHPersistenceStub=0x0892e248 _ZN21CEngineeringAccessDabC1EP19CSPHPersistenceStub=0x0892bce0 _ZN23CEngineeringAccessSdarsC1EP19CSPHPersistenceStub=0x0892ac38 _ZN21CEngineeringAccessDvdC1EP19CSPHPersistenceStub=0x08926f44 _ZN23CEngineeringAccessVideoC1EP19CSPHPersistenceStub=0x08926344 _ZN21CEngineeringAccessUsbC1EP19CSPHPersistenceStub=0x08924d54 _ZN20CEngineeringAccessSdC1EP19CSPHPersistenceStub=0x08923ba8 _ZN30CEngineeringAccessSerialIfTestC1EP19CSPHPersistenceStub=0x08922f84 _ZN22CEngineeringAccessFscsC1EP19CSPHPersistenceStub=0x08922504 _ZN21CEngineeringAccessHmiC1EP19CSPHPersistenceStub=0x08920a50 _ZN22CEngineeringAccessSwdlC1EP19CSPHPersistenceStub=0x08920230 _ZN35CEngineeringAccessTunerAnnouncementC1EP19CSPHPersistenceStub=0x0891f3e0 */
#include "CEngineeringAccess.h"

void *operator new(unsigned size) throw();

class CEngineeringAccessListener;

class CEngineeringAccessPresCtrlVersionInfos {
public:
    CEngineeringAccessPresCtrlVersionInfos(CEngineeringAccessListener *listener);

    char m_0[244];
};

class CEngineeringAccessPresCtrlAmFmRadio {
public:
    CEngineeringAccessPresCtrlAmFmRadio(CEngineeringAccessListener *listener);

    char m_0[176];
};

class CEngineeringAccessPresCtrlNavi {
public:
    CEngineeringAccessPresCtrlNavi(CEngineeringAccessListener *listener);

    char m_0[216];
};

class CEngineeringAccessPresCtrlTmc {
public:
    CEngineeringAccessPresCtrlTmc(CEngineeringAccessListener *listener);

    char m_0[188];
};

class CEngineeringAccessPresCtrlSystem {
public:
    CEngineeringAccessPresCtrlSystem(CEngineeringAccessListener *listener);

    char m_0[288];
};

class CEngineeringAccessPresCtrlRadioUnit {
public:
    CEngineeringAccessPresCtrlRadioUnit(CEngineeringAccessListener *listener);

    char m_0[144];
};

class CEngineeringAccessPresCtrlTv {
public:
    CEngineeringAccessPresCtrlTv(CEngineeringAccessListener *listener);

    char m_0[120];
};

class CEngineeringAccessPresCtrlTelephony {
public:
    CEngineeringAccessPresCtrlTelephony(CEngineeringAccessListener *listener);

    char m_0[316];
};

class CEngineeringAccessPresCtrlTim {
public:
    CEngineeringAccessPresCtrlTim(CEngineeringAccessListener *listener);

    char m_0[140];
};

class CEngineeringAccessPresCtrlConfig {
public:
    CEngineeringAccessPresCtrlConfig(CEngineeringAccessListener *listener);

    char m_0[120];
};

class CEngineeringAccessPresCtrlTraceScope {
public:
    CEngineeringAccessPresCtrlTraceScope(CEngineeringAccessListener *listener);

    char m_0[128];
};

class CEngineeringAccessPresCtrlAudioManagement {
public:
    CEngineeringAccessPresCtrlAudioManagement(CEngineeringAccessListener *listener);

    char m_0[236];
};

class CEngineeringAccessPresCtrlAddressbook {
public:
    CEngineeringAccessPresCtrlAddressbook(CEngineeringAccessListener *listener);

    char m_0[120];
};

class CEngineeringAccessPresCtrlSds {
public:
    CEngineeringAccessPresCtrlSds(CEngineeringAccessListener *listener);

    char m_0[204];
};

class CEngineeringAccessPresCtrlHdd {
public:
    CEngineeringAccessPresCtrlHdd(CEngineeringAccessListener *listener);

    char m_0[360];
};

class CEngineeringAccessSwdl {
public:
    CEngineeringAccessSwdl(CSPHPersistenceStub *stub);

    char m_0[128];
};

CEngineeringAccess *CEngineeringAccessPresCtrl::access(const int id)
{
    if ((unsigned)id > 32)
        return 0;
    if (m_access[id] == 0) {
        switch (id) {
        case 0:
            m_access[id] = (CEngineeringAccess *)new CEngineeringAccessPresCtrlVersionInfos((CEngineeringAccessListener *)m_stub);
            break;
        case 1:
            m_access[id] = (CEngineeringAccess *)new CEngineeringAccessPresCtrlAmFmRadio((CEngineeringAccessListener *)m_stub);
            break;
        case 3:
            m_access[id] = (CEngineeringAccess *)new CEngineeringAccessPresCtrlNavi((CEngineeringAccessListener *)m_stub);
            break;
        case 8:
            m_access[id] = (CEngineeringAccess *)new CEngineeringAccessPresCtrlTmc((CEngineeringAccessListener *)m_stub);
            break;
        case 5:
            m_access[id] = (CEngineeringAccess *)new CEngineeringAccessPresCtrlSystem((CEngineeringAccessListener *)m_stub);
            break;
        case 19:
            m_access[id] = new CEngineeringAccessMost(m_stub);
            break;
        case 21:
            m_access[id] = new CEngineeringAccessCradle(m_stub);
            break;
        case 2:
            m_access[id] = (CEngineeringAccess *)new CEngineeringAccessPresCtrlRadioUnit((CEngineeringAccessListener *)m_stub);
            break;
        case 4:
            m_access[id] = (CEngineeringAccess *)new CEngineeringAccessPresCtrlTv((CEngineeringAccessListener *)m_stub);
            break;
        case 6:
            m_access[id] = (CEngineeringAccess *)new CEngineeringAccessPresCtrlTelephony((CEngineeringAccessListener *)m_stub);
            break;
        case 7:
            m_access[id] = (CEngineeringAccess *)new CEngineeringAccessPresCtrlTim((CEngineeringAccessListener *)m_stub);
            break;
        case 9:
            m_access[id] = (CEngineeringAccess *)new CEngineeringAccessPresCtrlConfig((CEngineeringAccessListener *)m_stub);
            break;
        case 10:
            m_access[id] = (CEngineeringAccess *)new CEngineeringAccessPresCtrlTraceScope((CEngineeringAccessListener *)m_stub);
            break;
        case 11:
            m_access[id] = (CEngineeringAccess *)new CEngineeringAccessPresCtrlAudioManagement((CEngineeringAccessListener *)m_stub);
            break;
        case 12:
            m_access[id] = (CEngineeringAccess *)new CEngineeringAccessPresCtrlAddressbook((CEngineeringAccessListener *)m_stub);
            break;
        case 13:
            m_access[id] = (CEngineeringAccess *)new CEngineeringAccessPresCtrlSds((CEngineeringAccessListener *)m_stub);
            break;
        case 14:
            m_access[id] = (CEngineeringAccess *)new CEngineeringAccessPresCtrlHdd((CEngineeringAccessListener *)m_stub);
            break;
        case 15:
            m_access[id] = new CEngineeringAccessBluetooth(m_stub);
            break;
        case 16:
            m_access[id] = new CEngineeringAccessMme(m_stub);
            break;
        case 17:
            m_access[id] = new CEngineeringAccessDab(m_stub);
            break;
        case 18:
            m_access[id] = new CEngineeringAccessSdars(m_stub);
            break;
        case 22:
            m_access[id] = new CEngineeringAccessDvd(m_stub);
            break;
        case 23:
            m_access[id] = new CEngineeringAccessVideo(m_stub);
            break;
        case 24:
            m_access[id] = new CEngineeringAccessUsb(m_stub);
            break;
        case 25:
            m_access[id] = new CEngineeringAccessSd(m_stub);
            break;
        case 26:
            m_access[id] = new CEngineeringAccessSerialIfTest(m_stub);
            break;
        case 28:
            m_access[id] = new CEngineeringAccessFscs(m_stub);
            break;
        case 29:
            m_access[id] = new CEngineeringAccessHmi(m_stub);
            break;
        case 30:
            m_access[id] = (CEngineeringAccess *)new CEngineeringAccessSwdl(m_stub);
            break;
        case 31:
            m_access[id] = new CEngineeringAccessTunerAnnouncement(m_stub);
            break;
        default:
            return 0;
        }
    }
    return m_access[id];
}
