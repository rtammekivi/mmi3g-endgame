/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.car.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.metrics.Volume;
import de.audi.tghu.car.app.CarMenus;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carservice.DSICarServiceListener;
import org.dsi.ifc.carservice.SBrightness;
import org.dsi.ifc.carservice.SClampSignal;
import org.dsi.ifc.carservice.SOilLevelData;
import org.dsi.ifc.carservice.SServiceCapabilities;

public class ServiceProcessor
implements ChoiceListener,
RangeListener,
DSICarServiceListener,
DSIAudioManagementListener {
    private static final boolean DEBUG = false;
    static boolean SIMULATION = true;
    CarMenus carMenus;
    short[] attributes = new short[]{13, 2, 8, 7, 9, 4, 5, 6, 3, 10, 11, 12, 14, 17, 16};
    short[] audioAttributes = new short[0];
    private boolean oilSystemActive = true;
    private int oilLevelAvailability = 0;
    private SOilLevelData lastSOilLevelData;
    private static String[][] oilRefill = new String[][]{{"0 l", "0 qt"}, {"0,125 l", "1/8 qt"}, {"0,25 l", "1/4 qt"}, {"0,375 l", "3/8 qt"}, {"0,5 l", "1/2 qt"}, {"0,625 l", "5/8 qt"}, {"0,75 l", "3/4 qt"}, {"0,875 l", "7/8 qt"}, {"1 l", "1 qt"}, {"1,125 l", "1 1/8 qt"}, {"1,25 l", "1 1/4 qt"}, {"1,375 l", "1 3/8 qt"}, {"1,5 l", "1 1/2 qt"}, {"1,625 l", "1 5/8 qt"}, {"1,75 l", "1 3/4 qt"}, {"1,875 l", "1 7/8 qt"}, {"2 l", "2 qt"}, {"2,125 l", "2 1/8 qt"}, {"2,25 l", "2 1/4 qt"}, {"2,375 l", "2 3/8 qt"}, {"2,5 l", "2 1/2 qt"}, {"2,625 l", "2 5/8 qt"}, {"2,75 l", "2 3/4 qt"}, {"2,875 l", "2 7/8 qt"}, {"3 l", "3 qt"}, {"3,125 l", "3 1/8 qt"}, {"3,25 l", "3 1/4 qt"}, {"3,375 l", "3 3/8 qt"}, {"3,5 l", "3 1/2 qt"}, {"3,625 l", "3 5/8 qt"}, {"3,75 l", "3 3/4 qt"}, {"3,875 l", "3 7/8 qt"}};
    private static int[] availableConstants = new int[]{0, 1, 2};
    private SServiceCapabilities lastSServiceCapabilities = new SServiceCapabilities(1, 1, 1, 1, 1);

    public ServiceProcessor(CarMenus carMenus) {
        this.carMenus = carMenus;
        this.createServiceListener();
        carMenus.modelBank.batteryStateRange.setLimits(0, 100, 1);
        carMenus.modelBank.carSystemOillevelAvailableStatusChoice.setValue(0);
        carMenus.modelBank.carSystemOillevelStatusChoice.setStatus(1);
        Framework.getSysApp().getModelBank().carSystemProtectChoice.setValue(0);
    }

    void createServiceListener() {
        if (this.carMenus.dsiCarService != null) {
            try {
                this.carMenus.lcDSIServices.log(1000000, 393855, (Object)this.attributes);
                this.carMenus.dsiCarService.setNotification(this.attributes, (DSIListener)this);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.carMenus.logChannel.log(10000000, 393218);
                dSINonFatalException.printStackTrace();
            }
            catch (DSIFatalException dSIFatalException) {
                this.carMenus.logChannel.log(10000000, 393219);
                dSIFatalException.printStackTrace();
            }
        }
    }

    void createAudioManagementListener() {
        if (this.carMenus.dsiAudioManagement != null) {
            try {
                this.carMenus.lcDSIServices.log(1000000, 393856, (Object)this.audioAttributes);
                this.carMenus.dsiAudioManagement.setNotification(this.audioAttributes, (DSIListener)this);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.carMenus.logChannel.log(10000000, 393218);
                dSINonFatalException.printStackTrace();
            }
            catch (DSIFatalException dSIFatalException) {
                this.carMenus.logChannel.log(10000000, 393219);
                dSIFatalException.printStackTrace();
            }
        }
    }

    public void unitsChanged() {
        if (this.lastSOilLevelData != null && this.lastSOilLevelData.isMinWarnActive()) {
            this.carMenus.modelBank.carSytemOillevelMinExtAmountLabel.setText(this.getRefillText(this.lastSOilLevelData.getOilRefill()));
            this.carMenus.modelBank.carSystemOilLevelExtendedChoice.setValue(3);
        }
    }

    public void itemSelected(int n, int n2, int n3) {
    }

    public void keyTyped(int n) {
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void decrement(int n, int n2) {
    }

    public void increment(int n, int n2) {
    }

    public void asyncException(int n, String string, int n2) {
    }

    public void updateSwitchOffState(int n, int n2) {
        this.carMenus.lcDSIServices.log(1000000, 393857, (long)n);
    }

    public void updateBatteryChargeState(short s, int n) {
        this.carMenus.lcDSIServices.log(1000000, 393858, (long)s);
        if (n != 1) {
            this.carMenus.lcDSIServices.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.batteryStateRange.setValue(s);
    }

    public void updateVIN(short[] sArray, int n) {
        this.carMenus.lcDSIServices.log(1000000, 393859, (Object)sArray);
        if (n != 1) {
            this.carMenus.lcDSIServices.log(1000000, 393301);
            return;
        }
        char[] cArray = new char[sArray.length];
        for (int i = 0; i < cArray.length; ++i) {
            cArray[i] = (char)sArray[i];
        }
        String string = new String(cArray);
        this.carMenus.lcDSIServices.log(1000000, 393860, (Object)string);
        Framework.getSysApp().getModelBank().vehicleIdLabel.setText(string);
        Framework.getSysApp().getModelBank().carSystemProtectChoice.setValue(1);
    }

    private boolean allZero(SOilLevelData sOilLevelData) {
        return sOilLevelData.getOilRefill() == 0 && sOilLevelData.getOilLevel() == 0 && !sOilLevelData.isOilSystemActive() && !sOilLevelData.isNotUnderHotRunningConditions() && !sOilLevelData.isCongestionWarningActive() && !sOilLevelData.isIndicationActive() && !sOilLevelData.isMinWarnActive() && !sOilLevelData.isSensorErrorActive() && !sOilLevelData.isTiltActive() && !sOilLevelData.isUnderFillWarninActive() && !sOilLevelData.isOilLevelNotAvailable() && !sOilLevelData.isOilOk() && !sOilLevelData.isRunningMotorActive() && !sOilLevelData.isMotorAltActive() && !sOilLevelData.isCheckOilActive();
    }

    public void updateOilLevelLarge(SOilLevelData sOilLevelData, int n) {
        this.carMenus.lcDSIServices.log(1000000, 393861, (Object)sOilLevelData);
        if (n != 1) {
            this.carMenus.lcDSIServices.log(1000000, 393301);
            return;
        }
        this.lastSOilLevelData = sOilLevelData;
        if (sOilLevelData.isSensorErrorActive() || sOilLevelData.isOilLevelNotAvailable() || this.allZero(sOilLevelData)) {
            this.carMenus.modelBank.carSystemOilLevelExtendedChoice.setValue(1);
        } else if (sOilLevelData.isCongestionWarningActive()) {
            this.carMenus.modelBank.carSystemOilLevelExtendedChoice.setValue(2);
        } else if (sOilLevelData.isMinWarnActive()) {
            this.carMenus.modelBank.carSytemOillevelMinExtAmountLabel.setText(this.getRefillText(sOilLevelData.getOilRefill()));
            this.carMenus.modelBank.carSystemOilLevelExtendedChoice.setValue(3);
        } else if (sOilLevelData.isUnderFillWarninActive()) {
            this.carMenus.modelBank.carSystemOilLevelExtendedChoice.setValue(4);
        } else if (sOilLevelData.isRunningMotorActive()) {
            this.carMenus.modelBank.carSystemOilLevelExtendedChoice.setValue(5);
        } else if (sOilLevelData.isTiltActive()) {
            this.carMenus.modelBank.carSystemOillevelFillStateChoice.setValue((int)((double)sOilLevelData.getOilLevel() / 12.5));
            this.carMenus.modelBank.carSystemOilLevelExtendedChoice.setValue(6);
            this.carMenus.modelBank.carSystemOillevelAvailableStatusChoice.setValue(6);
        } else if (sOilLevelData.isNotUnderHotRunningConditions()) {
            this.carMenus.modelBank.carSystemOillevelFillStateChoice.setValue((int)((double)sOilLevelData.getOilLevel() / 12.5));
            this.carMenus.modelBank.carSystemOilLevelExtendedChoice.setValue(6);
            this.carMenus.modelBank.carSystemOillevelAvailableStatusChoice.setValue(7);
        } else if (sOilLevelData.getOilLevel() <= 38) {
            this.carMenus.modelBank.carSystemOillevelFillStateChoice.setValue((int)((double)sOilLevelData.getOilLevel() / 12.5));
            this.carMenus.modelBank.carSystemOilLevelExtendedChoice.setValue(0);
            this.carMenus.modelBank.carSystemOillevelAvailableStatusChoice.setValue(8);
        } else {
            this.carMenus.modelBank.carSystemOillevelFillStateChoice.setValue((int)((double)sOilLevelData.getOilLevel() / 12.5));
            this.carMenus.modelBank.carSystemOilLevelExtendedChoice.setValue(6);
            this.carMenus.modelBank.carSystemOillevelAvailableStatusChoice.setValue(9);
        }
        this.oilSystemActive = sOilLevelData.isOilSystemActive();
        this.setCarSystemMainEntryAvailableOilChoice();
    }

    private String getRefillText(int n) {
        switch (Volume.getSystemUnit()) {
            case 1: {
                return oilRefill[n][0];
            }
            case 2: {
                return oilRefill[n][1];
            }
            case 3: {
                return oilRefill[n][0];
            }
        }
        return "<ERROR>";
    }

    public void updateOilLevelSmall(int n, int n2) {
        this.carMenus.lcDSIServices.log(1000000, 393862, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIServices.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemOilLevelExtendedChoice.setValue(0);
        int n3 = -1;
        switch (n) {
            case 3: {
                n3 = 0;
                break;
            }
            case 4: {
                n3 = 1;
                break;
            }
            case 5: {
                n3 = 2;
                break;
            }
            case 6: {
                n3 = 3;
                break;
            }
            case 7: {
                n3 = 4;
                break;
            }
            case 8: {
                n3 = 5;
                break;
            }
            case 9: {
                n3 = 6;
                break;
            }
            case 10: {
                n3 = 7;
                break;
            }
            case 11: {
                n3 = 8;
                break;
            }
            case 2: {
                this.carMenus.modelBank.carSystemOillevelFillStateChoice.setValue(0);
                this.carMenus.modelBank.carSystemOillevelAvailableStatusChoice.setValue(1);
                this.carMenus.modelBank.carSystemOillevelStatusChoice.setStatus(1);
                this.carMenus.modelBank.carSystemOillevelStatusChoice.setValue(1);
                break;
            }
            case 12: {
                this.carMenus.modelBank.carSystemOillevelFillStateChoice.setValue(8);
                this.carMenus.modelBank.carSystemOillevelAvailableStatusChoice.setValue(5);
                this.carMenus.modelBank.carSystemOillevelStatusChoice.setStatus(1);
                this.carMenus.modelBank.carSystemOillevelStatusChoice.setValue(1);
                break;
            }
            case 1: {
                this.carMenus.modelBank.carSystemOillevelStatusChoice.setStatus(0);
                this.carMenus.modelBank.carSystemOillevelStatusChoice.setValue(1);
                break;
            }
            case 13: {
                this.carMenus.modelBank.carSystemOillevelStatusChoice.setStatus(1);
                this.carMenus.modelBank.carSystemOillevelStatusChoice.setValue(-1);
                break;
            }
            default:
        }
        if (n3 != -1) {
            this.carMenus.modelBank.carSystemOillevelFillStateChoice.setValue(n3);
            if (n3 > 3 && n3 < 8) {
                this.carMenus.modelBank.carSystemOillevelAvailableStatusChoice.setValue(3);
            } else if (n3 == 8) {
                this.carMenus.modelBank.carSystemOillevelAvailableStatusChoice.setValue(2);
            } else {
                this.carMenus.modelBank.carSystemOillevelAvailableStatusChoice.setValue(4);
            }
            this.carMenus.modelBank.carSystemOillevelStatusChoice.setStatus(1);
            this.carMenus.modelBank.carSystemOillevelStatusChoice.setValue(1);
        }
    }

    public void updateOilLevelSource(boolean bl, int n) {
        this.carMenus.lcDSIServices.log(1000000, 393863, bl);
    }

    public void updateClampSignal(SClampSignal sClampSignal, int n) {
        this.carMenus.lcDSIServices.log(1000000, 393864, (Object)sClampSignal);
    }

    public void updateBrightness(SBrightness sBrightness, int n) {
        this.carMenus.lcDSIServices.log(1000000, 393865, (Object)sBrightness);
    }

    public void updateFuelWarning(boolean bl, int n) {
        this.carMenus.lcDSIServices.log(1000000, 393866, bl);
    }

    public void updateMotorDataStopFlag(boolean bl, int n) {
        this.carMenus.lcDSIServices.log(1000000, 393867, bl);
        if (n != 1) {
            this.carMenus.lcDSIServices.log(1000000, 393301);
            return;
        }
        this.carMenus.setVehicleRunningFlag(!bl);
    }

    public void updateVelocity(int n, int n2) {
        this.carMenus.lcDSIServices.log(1000000, 393868, (long)n);
    }

    public void updateRevolution(int n, int n2) {
        this.carMenus.lcDSIServices.log(1000000, 393869, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIServices.log(1000000, 393301);
            return;
        }
        this.carMenus.setMotorRunningFlag(n == 0 ? false : true);
    }

    public void updateAudioParkingSystemActive(boolean bl, int n) {
        if (n != 1) {
            return;
        }
        this.carMenus.lcDSIServices.log(1000000, 393870, bl);
        try {
            if (this.carMenus.dsiAudioManagement != null) {
                if (bl) {
                    this.carMenus.dsiAudioManagement.requestConnection(4);
                } else {
                    this.carMenus.dsiAudioManagement.releaseConnection(4);
                }
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393871, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393871, (Throwable)dSINonFatalException);
        }
    }

    public void updateServiceCapabilities(SServiceCapabilities sServiceCapabilities, int n) {
        this.carMenus.lcDSIServices.log(1000000, 393872, (Object)sServiceCapabilities);
        if (n != 1) {
            this.carMenus.lcDSIServices.log(1000000, 393301);
            return;
        }
        this.lastSServiceCapabilities = sServiceCapabilities;
        this.updateServiceMenuEntryStates();
    }

    private void updateServiceMenuEntryStates() {
        if (this.lastSServiceCapabilities == null) {
            return;
        }
        CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableBatterieChoice, new int[]{this.lastSServiceCapabilities.getBatteryChargeState()}, availableConstants, this.carMenus.carViewOptionBattery);
        this.oilLevelAvailability = this.lastSServiceCapabilities.getOilLevel();
        this.setCarSystemMainEntryAvailableOilChoice();
        CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableProtectChoice, new int[]{this.lastSServiceCapabilities.getVIN()}, availableConstants, this.carMenus.carViewOptionVIN);
    }

    private void setCarSystemMainEntryAvailableOilChoice() {
        if (this.oilLevelAvailability != 0) {
            if (this.oilSystemActive) {
                CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableOilChoice, new int[]{this.oilLevelAvailability}, availableConstants, this.carMenus.carViewOptionOilLevel);
            } else {
                CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableOilChoice, new int[]{1}, availableConstants, this.carMenus.carViewOptionOilLevel);
            }
        } else {
            CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableOilChoice, new int[]{0}, availableConstants, this.carMenus.carViewOptionOilLevel);
        }
    }

    public void updateDisplayTurnMechStatus(int n, int n2) {
        this.carMenus.lcDSIServices.log(1000000, 393873, (long)n);
    }

    public void updateTVVelocityThreshold(boolean bl, int n) {
        this.carMenus.lcDSIServices.log(1000000, 393874, bl);
    }

    public void updateCarVelocityThreshold(boolean bl, int n) {
        this.carMenus.lcDSIServices.log(1000000, 393875, bl);
        this.carMenus.aboveVelocityThreshhold = bl;
        if (this.carMenus.fctFlagV) {
            if (bl) {
                this.carMenus.modelBank.carSystemAccessSpeedChoice.setValue(1);
            } else {
                this.carMenus.modelBank.carSystemAccessSpeedChoice.setValue(0);
            }
        }
        this.carMenus.modelBank.carMovingChoice.setValue(bl ? 1 : 0);
    }

    public void updateExternLightActive(boolean bl, int n) {
    }

    public void updateDisplayTurnMechDiagState(boolean bl, int n) {
    }

    public void updateMovingIsActive(boolean bl, int n) {
    }

    public void updateAMAvailable(boolean bl, int n) {
    }

    public void stopConnection(int n) {
        if (n == 4) {
            this.carMenus.lcDSIServices.log(1000000, 393876, (long)n);
            this.callStopAudioDone(n);
        }
    }

    public void pauseConnection(int n) {
        if (n == 4) {
            this.carMenus.lcDSIServices.log(1000000, 393877, (long)n);
            this.callStopAudioDone(n);
        }
    }

    public void startConnection(int n) {
        if (n == 4) {
            this.carMenus.lcDSIServices.log(1000000, 393878, (long)n);
            try {
                this.carMenus.dsiAudioManagement.fadeToConnection(n);
            }
            catch (Exception exception) {
                this.carMenus.lcDSIServices.log(10000, 393879);
            }
        }
    }

    public void errorConnection(int n, int n2) {
        if (n == 4) {
            this.carMenus.lcDSIServices.log(1000000, 393880, (long)n);
            this.callStopAudioDone(n);
        }
    }

    public void fadedIn(int n) {
    }

    public void responseActiveConnection(int n, int n2) {
    }

    public void responseActiveEntertainmentConnection(int n, int n2) {
    }

    public void updateBrowseWebVelocityThreshold(boolean bl, int n) {
    }

    public void updateBrowserBordBookShowVelocityThreshold(boolean bl, int n) {
    }

    public void updateBrowserSlidesShowVelocityThreshold(boolean bl, int n) {
    }

    public void updateBrowserTravelAgentVelocityThreshold(boolean bl, int n) {
    }

    public void updateHDDVelocityThreshold(boolean bl, int n) {
    }

    private void callStopAudioDone(int n) {
        try {
            this.carMenus.lcDSIServices.log(1000000, 393881, (long)n);
            this.carMenus.dsiAudioManagement.stopAudioDone(n);
        }
        catch (Exception exception) {
            this.carMenus.lcDSIServices.log(1000000, 393882, (long)n, (Throwable)exception);
        }
    }

    void updateMenuEntryStates() {
        this.carMenus.logChannel.log(1000000, 393883);
        this.updateServiceMenuEntryStates();
    }
}

