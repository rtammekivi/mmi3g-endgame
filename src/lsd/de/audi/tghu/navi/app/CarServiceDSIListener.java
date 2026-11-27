/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.tghu.navi.app.poi.PetrolStationService;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carservice.DSICarService;
import org.dsi.ifc.carservice.DSICarServiceListener;
import org.dsi.ifc.carservice.SBrightness;
import org.dsi.ifc.carservice.SClampSignal;
import org.dsi.ifc.carservice.SOilLevelData;
import org.dsi.ifc.carservice.SServiceCapabilities;

final class CarServiceDSIListener
implements DSICarServiceListener {
    private static LogChannel sLogChannel;
    private static LogChannel sDSILogChannel;
    private DSICarService mDSI;

    CarServiceDSIListener() {
        sLogChannel = Navigation.getLogChannel();
        sDSILogChannel = Navigation.getDSILogChannel();
        sLogChannel.log(10000000, 262175);
    }

    void setDSI(DSICarService dSICarService) {
        sLogChannel.log(10000000, 262176);
        if (this.mDSI != null) {
            try {
                sDSILogChannel.log(10000000, 262177);
                this.mDSI.clearNotification(this);
            }
            catch (DSIFatalException dSIFatalException) {
                sLogChannel.log(1000, 262178);
            }
            catch (DSINonFatalException dSINonFatalException) {
                sLogChannel.log(10000, 262179);
            }
        }
        this.mDSI = dSICarService;
        if (this.mDSI != null) {
            this.init();
        }
    }

    private void init() {
        sLogChannel.log(10000000, 262180);
        try {
            sDSILogChannel.log(10000000, 262181);
            this.mDSI.setNotification(new short[]{9, 18}, (DSIListener)this);
        }
        catch (DSIFatalException dSIFatalException) {
            sLogChannel.log(1000, 262182);
        }
        catch (DSINonFatalException dSINonFatalException) {
            sLogChannel.log(10000, 262183);
        }
    }

    public void asyncException(int n, String string, int n2) {
        sDSILogChannel.log(100000, 262184, (Object)string, (long)n2);
    }

    public void updateExternLightActive(boolean bl, int n) {
        sDSILogChannel.log(1000000, 262185, bl, (long)n);
        if (n == 1) {
            MapInterface.GetInstance().externLightActive(bl);
        }
    }

    public void updateFuelWarning(boolean bl, int n) {
        sDSILogChannel.log(1000000, 262186, bl, (long)n);
        if (n == 1) {
            PetrolStationService.getInstance().updateFuelWarning(bl);
        }
    }

    public void updateSwitchOffState(int n, int n2) {
    }

    public void updateBatteryChargeState(short s, int n) {
    }

    public void updateVIN(short[] sArray, int n) {
    }

    public void updateOilLevelLarge(SOilLevelData sOilLevelData, int n) {
    }

    public void updateOilLevelSmall(int n, int n2) {
    }

    public void updateOilLevelSource(boolean bl, int n) {
    }

    public void updateClampSignal(SClampSignal sClampSignal, int n) {
    }

    public void updateBrightness(SBrightness sBrightness, int n) {
    }

    public void updateMotorDataStopFlag(boolean bl, int n) {
    }

    public void updateVelocity(int n, int n2) {
    }

    public void updateRevolution(int n, int n2) {
    }

    public void updateAudioParkingSystemActive(boolean bl, int n) {
    }

    public void updateServiceCapabilities(SServiceCapabilities sServiceCapabilities, int n) {
    }

    public void updateDisplayTurnMechStatus(int n, int n2) {
    }

    public void updateTVVelocityThreshold(boolean bl, int n) {
    }

    public void updateCarVelocityThreshold(boolean bl, int n) {
    }

    public void updateDisplayTurnMechDiagState(boolean bl, int n) {
    }

    public void updateMovingIsActive(boolean bl, int n) {
    }

    public void updateHDDVelocityThreshold(boolean bl, int n) {
    }

    public void updateBrowserSlidesShowVelocityThreshold(boolean bl, int n) {
    }

    public void updateBrowserBordBookShowVelocityThreshold(boolean bl, int n) {
    }

    public void updateBrowserTravelAgentVelocityThreshold(boolean bl, int n) {
    }

    public void updateBrowseWebVelocityThreshold(boolean bl, int n) {
    }
}

