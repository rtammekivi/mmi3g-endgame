/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.power;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.power.PowerManagerImpl;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carservice.DSICarService;
import org.dsi.ifc.carservice.DSICarServiceListener;
import org.dsi.ifc.carservice.SBrightness;
import org.dsi.ifc.carservice.SClampSignal;
import org.dsi.ifc.carservice.SOilLevelData;
import org.dsi.ifc.carservice.SServiceCapabilities;
import org.dsi.ifc.displaymanagement.DSIDisplayManagement;
import org.dsi.ifc.displaymanagement.DSIDisplayManagementListener;

public class DisplayControl {
    private DSICarService dsiCarService;
    private DSICarServiceListener carListener;
    private DSIDisplayManagement dsiDisplay;
    private DSIDisplayManagementListener displayListener;
    private LogChannel logDSICar = null;
    private LogChannel logDSIDisplay = null;
    private LogChannel logFwDisplay = null;
    private int displayPowerState = -1;
    private int displayOpenState = 0;
    static boolean requestedTurnState = false;
    static boolean requestedSwitchState = false;
    private boolean displayIsMoving = false;
    private boolean displayReady = true;
    private int displayTurnErrorCount = 0;
    private Timer displayRetryTimer;

    public void setDSICarService(DSICarService dSICarService) {
        this.logDSICar.log(1000000, 2032707, (Object)dSICarService);
        this.dsiCarService = dSICarService;
        if (dSICarService == null) {
            return;
        }
        try {
            this.dsiCarService.setNotification(new short[]{19, 20, 1}, (DSIListener)this.carListener);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logDSICar.log(10000, 2032708, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logDSICar.log(10000, 2032708, (Throwable)dSINonFatalException);
        }
        if (PowerManagerImpl.getCurrentPowerState() == 3 || PowerManagerImpl.getCurrentPowerState() == 2 || PowerManagerImpl.getCurrentPowerState() == 0) {
            this.switchDisplayTurnState(0, false);
        } else if (PowerManagerImpl.getCurrentPowerState() == -1) {
            this.logDSICar.log(1000000, 2032709, (Object)dSICarService);
        } else {
            this.switchDisplayTurnState(0, true);
        }
        this.requestDisplayTurnState(0);
    }

    public void setDSIDisplayManagement(DSIDisplayManagement dSIDisplayManagement) {
        this.logDSIDisplay.log(1000000, 2032710, (Object)dSIDisplayManagement);
        this.dsiDisplay = dSIDisplayManagement;
        if (PowerManagerImpl.getCurrentPowerState() == 3 || PowerManagerImpl.getCurrentPowerState() == 2 || PowerManagerImpl.getCurrentPowerState() == 0) {
            this.switchDisplayPowerState(0, 0);
        } else if (PowerManagerImpl.getCurrentPowerState() == -1) {
            this.logDSIDisplay.log(1000000, 2032709, (Object)dSIDisplayManagement);
        } else {
            this.switchDisplayPowerState(0, 1);
        }
        this.requestDisplayPowerState(0);
    }

    synchronized DSICarServiceListener getDSICarServiceListener() {
        if (this.carListener == null) {
            this.carListener = new CarServiceNativeConnection();
        }
        return this.carListener;
    }

    synchronized DSIDisplayManagementListener getDSIDisplayManagementListener() {
        if (this.displayListener == null) {
            this.displayListener = new DisplayNativeConnection();
        }
        return this.displayListener;
    }

    public void requestDisplayPowerState(int n) {
        if (this.dsiDisplay != null) {
            try {
                this.dsiDisplay.getDisplayPower(n);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logDSIDisplay.log(10000, 2032711, (Throwable)dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.logDSIDisplay.log(10000, 2032711, (Throwable)dSIFatalException);
            }
        } else {
            this.logDSIDisplay.log(100000, 2032712);
        }
    }

    public void requestDisplayTurnState(int n) {
        if (this.dsiCarService != null) {
            try {
                this.logDSICar.log(1000000, 2032713);
                this.dsiCarService.setNotification(new short[]{15}, (DSIListener)this.getDSICarServiceListener());
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logDSICar.log(10000, 2032714, (Throwable)dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.logDSICar.log(10000, 2032714, (Throwable)dSIFatalException);
            }
        } else {
            this.logDSICar.log(100000, 2032715);
        }
    }

    public void requestBEMState() {
        if (this.dsiCarService != null) {
            try {
                this.logDSICar.log(1000000, 2032716);
                this.dsiCarService.setNotification(new short[]{1}, (DSIListener)this.getDSICarServiceListener());
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logDSICar.log(10000, 2032717, (Throwable)dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.logDSICar.log(10000, 2032717, (Throwable)dSIFatalException);
            }
        } else {
            this.logDSICar.log(100000, 2032718);
        }
    }

    public void switchDisplayPowerState(final int n, final int n2) {
        DisplayControl.requestedSwitchState = (n2 == 1);
        if (this.dsiDisplay != null) {
            try {
                this.logDSIDisplay.log(1000000, 2032719, n, n2);
                this.dsiDisplay.switchDisplayPower(n, n2);
            }
            catch (final DSINonFatalException ex) {
                this.logDSIDisplay.log(10000, 2032720, ex);
            }
            catch (final DSIFatalException ex2) {
                this.logDSIDisplay.log(10000, 2032720, ex2);
            }
        }
        else {
            this.logDSIDisplay.log(100000, 2032721);
        }
    }

    public void switchDisplayTurnState(final int n, final boolean b) {
        DisplayControl.requestedTurnState = b;
        if (Framework.getStartupManager().isDownloadActive() && !b) {
            this.logDSIDisplay.log(100000, 2032722);
            return;
        }
        if (this.dsiCarService != null) {
            if (b) {
                if (this.displayIsMoving && this.displayOpenState == 4) {
                    return;
                }
            }
            else if (this.displayIsMoving && this.displayOpenState == 3) {
                return;
            }
            try {
                this.logDSICar.log(1000000, 2032723, b, n);
                this.dsiCarService.setTMDisplayState(b);
                ((CarServiceNativeConnection)this.carListener).restartDisplayRetryTimer();
            }
            catch (final DSINonFatalException ex) {
                this.logDSICar.log(10000, 2032724, ex);
            }
            catch (final DSIFatalException ex2) {
                this.logDSICar.log(10000, 2032724, ex2);
            }
        }
        else {
            this.logDSICar.log(100000, 2032725);
        }
    }

    public int getDisplayOpenState() {
        return this.displayOpenState;
    }

    public int getDisplayPowerState() {
        return this.displayPowerState;
    }

    public void cancelTimer(Timer timer) {
    }

    public void fireTimer(Timer timer) {
    }

    class CarServiceNativeConnection
    implements DSICarServiceListener,
    TimerListener {
        private boolean q21Active = false;
        private boolean q4Active = false;

        CarServiceNativeConnection() {
            DisplayControl.this.logDSICar = Framework.getLogChannel("Fw.Power.Car");
        }

        public void restartDisplayRetryTimer() {
            if (SysConst.getSysConst(30) == 0) {
                if (DisplayControl.this.displayRetryTimer == null) {
                    DisplayControl.this.displayRetryTimer = new Timer(500L, true, this);
                }
                DisplayControl.this.logDSIDisplay.log(10000000, 2032726);
                DisplayControl.this.displayRetryTimer.restart();
            }
        }

        public void cancelTimer(Timer timer) {
        }

        public void fireTimer(Timer timer) {
            if (timer.equals(DisplayControl.this.displayRetryTimer)) {
                if (DisplayControl.this.displayReady) {
                    if (DisplayControl.this.displayTurnErrorCount < 10) {
                        DisplayControl.this.switchDisplayTurnState(0, requestedTurnState);
                        DisplayControl.this.displayTurnErrorCount++;
                    }
                } else {
                    DisplayControl.this.displayRetryTimer.restart();
                    DisplayControl.this.displayTurnErrorCount++;
                }
            }
        }

        private String getDisplayStateAsText(int n) {
            String string = null;
            switch (n) {
                case 0: {
                    string = "DISPLAYMECHSTATE_DISPLAY_IS_CLOSED";
                    break;
                }
                case 1: {
                    string = "DISPLAYMECHSTATE_DISPLAY_IS_OPEN";
                    break;
                }
                case 3: {
                    string = "DISPLAYMECHSTATE_DISPLAY_WILL_BE_CLOSE";
                    break;
                }
                case 4: {
                    string = "DISPLAYMECHSTATE_DISPLAY_WILL_BE_OPEN";
                    break;
                }
                case 2: {
                    string = "DISPLAYMECHSTATE_DISPLAY_IS_NOT_IN_THE_END_POSITION_AND_NO_MOVING";
                    break;
                }
                default: {
                    string = "DISPLAYMECHSTATE_UNKNOWN";
                }
            }
            return string;
        }

        public void asyncException(int n, String string, int n2) {
            if (n2 == 1000) {
                DisplayControl.this.logDSICar.log(10000, 2032727, (Object)string, (long)n);
            }
        }

        public void updateDisplayTurnMechStatus(int n, int n2) {
            if (n2 == 1) {
                DisplayControl.this.logDSICar.log(10000000, 2032728, (Object)this.getDisplayStateAsText(n));
                DisplayControl.this.displayOpenState = n;
                switch (n) {
                    case 0: {
                        if (requestedTurnState) {
                            DisplayControl.this.switchDisplayTurnState(0, true);
                        }
                        DisplayControl.this.displayTurnErrorCount = 0;
                        if (DisplayControl.this.displayRetryTimer != null) {
                            DisplayControl.this.displayRetryTimer.cancel();
                        }
                        PowerManagerImpl.getInstance().commitDisplayClose();
                        break;
                    }
                    case 1: {
                        if (!requestedTurnState) {
                            DisplayControl.this.switchDisplayTurnState(0, false);
                        }
                        DisplayControl.this.displayTurnErrorCount = 0;
                        if (DisplayControl.this.displayRetryTimer != null) {
                            DisplayControl.this.displayRetryTimer.cancel();
                        }
                        break;
                    }
                    case 2: {
                        if (DisplayControl.this.displayTurnErrorCount < 5) {
                            this.restartDisplayRetryTimer();
                            DisplayControl.this.displayTurnErrorCount++;
                            break;
                        }
                        PowerManagerImpl.getInstance().commitDisplayClose();
                        break;
                    }
                    default: {
                        return;
                    }
                }
            }
        }

        public void updateSwitchOffState(final int n, final int n2) {
            if (n2 == 1) {
                DisplayControl.this.logDSICar.log(10000000, 2032729, n);
                switch (n) {
                    case 5: {
                        if (this.q4Active) {
                            this.q4Active = false;
                            PowerManagerImpl.getInstance().setExtendedPowerState(111);
                        }
                        PowerManagerImpl.getInstance().setExtendedPowerState(106);
                        this.q21Active = true;
                        break;
                    }
                    case 2:
                    case 4: {
                        this.q21Active = false;
                        this.q4Active = true;
                        PowerManagerImpl.getInstance().setExtendedPowerState(110);
                        break;
                    }
                    default: {
                        if (this.q21Active) {
                            PowerManagerImpl.getInstance().setExtendedPowerState(107);
                            Framework.getHMIService().removePopup(9);
                            this.q21Active = false;
                        }
                        if (this.q4Active) {
                            PowerManagerImpl.getInstance().setExtendedPowerState(111);
                            this.q4Active = false;
                            break;
                        }
                        break;
                    }
                }
            }
        }

        public void updateAudioParkingSystemActive(boolean bl, int n) {
        }

        public void updateBatteryChargeState(short s, int n) {
        }

        public void updateBrightness(SBrightness sBrightness, int n) {
        }

        public void updateCarVelocityThreshold(boolean bl, int n) {
        }

        public void updateClampSignal(SClampSignal sClampSignal, int n) {
        }

        public void updateFuelWarning(boolean bl, int n) {
        }

        public void updateMotorDataStopFlag(boolean bl, int n) {
        }

        public void updateOilLevelLarge(SOilLevelData sOilLevelData, int n) {
        }

        public void updateOilLevelSmall(int n, int n2) {
        }

        public void updateOilLevelSource(boolean bl, int n) {
        }

        public void updateRevolution(int n, int n2) {
        }

        public void updateServiceCapabilities(SServiceCapabilities sServiceCapabilities, int n) {
        }

        public void updateVIN(short[] sArray, int n) {
        }

        public void updateVelocity(int n, int n2) {
        }

        public void updateTVVelocityThreshold(boolean bl, int n) {
        }

        public void updateExternLightActive(boolean bl, int n) {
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

        public void updateDisplayTurnMechDiagState(boolean bl, int n) {
            if (n == 1) {
                DisplayControl.this.logDSIDisplay.log(10000000, 2032730, bl);
                DisplayControl.this.displayReady = bl;
                if (DisplayControl.this.displayReady) {
                    DisplayControl.this.displayTurnErrorCount = 0;
                    DisplayControl.this.switchDisplayTurnState(0, requestedTurnState);
                }
            }
        }

        public void updateMovingIsActive(boolean bl, int n) {
            if (n == 1) {
                DisplayControl.this.logDSIDisplay.log(1000000, 2032731, bl);
                DisplayControl.this.displayIsMoving = bl;
            }
        }
    }

    class DisplayNativeConnection
    implements DSIDisplayManagementListener {
        DisplayNativeConnection() {
            DisplayControl.this.logDSIDisplay = Framework.getLogChannel("Fw.Power.Display");
            DisplayControl.this.logFwDisplay = Framework.getLogChannel("Fw.Display");
        }

        public void asyncException(int n, String string, int n2) {
            DisplayControl.this.logDSIDisplay.log(10000, 2032732, (Object)string, (long)n, (long)n2);
        }

        public void getDisplayPower(int n, int n2) {
            DisplayControl.this.logDSIDisplay.log(10000000, 2032733, (long)n, (long)n2);
            DisplayControl.this.displayPowerState = n2;
            switch (n2) {
                case 0: {
                    if (requestedSwitchState) {
                        DisplayControl.this.switchDisplayPowerState(0, 1);
                    }
                    break;
                }
                case 1: {
                    if (!requestedSwitchState) {
                        DisplayControl.this.switchDisplayPowerState(0, 0);
                    }
                    break;
                }
                default: {
                    return;
                }
            }
        }

        public void fadeComplete(int n, int n2) {
            DisplayControl.this.logFwDisplay.log(1000000, 2032734, (long)n, (long)n2);
        }

        public void fadeStarted(int n, int n2) {
            DisplayControl.this.logFwDisplay.log(1000000, 2032735, (long)n, (long)n2);
        }

        public void activeContext(int n, int n2) {
        }

        public void getBrightness(int n, int n2) {
        }

        public void getColor(int n, int n2) {
        }

        public void getContrast(int n, int n2) {
        }

        public void getExtents(int n, int n2, int n3) {
        }

        public void getTint(int n, int n2) {
        }
    }
}

