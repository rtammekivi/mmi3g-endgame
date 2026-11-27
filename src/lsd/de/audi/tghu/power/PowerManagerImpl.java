/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.power;

import de.audi.atip.base.Framework;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.log.LogChannel;
import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.power.PowerEventListener;
import de.audi.atip.power.PowerManager;
import de.audi.atip.power.PowerStatistics;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.power.DisplayControl;
import de.audi.tghu.power.PowerAudioHandler;
import de.audi.tghu.power.PowerNativeConnection;
import de.audi.tghu.power.PowerStatisticsHandler;
import java.util.ArrayList;
import org.dsi.ifc.powermanagement.DSIPowerManagement;

public final class PowerManagerImpl
implements PowerManager,
MessageListener,
TimerListener {
    public static final int POWERSTATE_UNDEFINED = -1;
    public static final int POWERSTATE_ON_SLEEPSCREEN_NO_DISPLAY = 99;
    private static final long DISPLAY_CLOSE_ON_OVERTEMP_TIMEOUT = 10000L;
    private static PowerManagerImpl powerManager;
    private static DiagProxy diagProxy;
    private boolean framewokInitialized = false;
    static final long timeStamp;
    private boolean retypeDisplayButton = false;
    protected ArrayList listeners = new ArrayList();
    LogChannel pwrLogDsi;
    LogChannel pwrLogMain;
    PowerNativeConnection nativePowerHandler;
    DisplayControl nativeDisplayHandler;
    PowerAudioHandler audioHandler;
    private static final boolean isD3;
    private static final boolean isB8Q5;
    private PowerStatisticsHandler statistics;
    private static int currentPowerState;
    private static int extendedPowerState;
    private static boolean displayDeactivatedByButton;
    private static int displayButtonBackupPowerState;
    private boolean climateActive = false;
    private boolean phoneActive = false;
    private boolean q21MessageActive = false;
    private boolean q4Active = false;
    private boolean rearviewActive = false;
    private boolean customerDownloadActive = false;
    private Timer displayCloseTimer;

    private PowerManagerImpl() {
        this.pwrLogMain = Framework.getLogChannel("Fw.Power.Main");
        this.pwrLogDsi = Framework.getLogChannel("Fw.Power.DSI");
        this.audioHandler = new PowerAudioHandler();
        this.nativePowerHandler = PowerNativeConnection.getInstance();
        this.nativeDisplayHandler = new DisplayControl();
        this.statistics = new PowerStatisticsHandler();
    }

    public static PowerManagerImpl getInstance() {
        if (powerManager == null) {
            powerManager = new PowerManagerImpl();
            Framework.getMessageDistributor().addListener(powerManager);
        }
        return powerManager;
    }

    void commitDisplayClose() {
        this.nativePowerHandler.commitDisplayClose();
    }

    private void restartDisplayCloseTimer() {
        if (this.displayCloseTimer == null) {
            this.displayCloseTimer = new Timer("DisplayCloseTimer", 10000L, true, this);
        }
        this.displayCloseTimer.restart();
        this.pwrLogMain.log(1000000, 2032663);
    }

    private void jumpToCustomerDownload() {
        if (Framework.getCustomerUpdateManager().isSwdlActive()) {
            this.pwrLogMain.log(1000000, "Customer Download is still active! Jumping ..");
            Framework.getCustomerUpdateManager().prepareJumpToCustomerUpdate();
            SysApp.getInstance().getModelBank().settingsLangInfoDirectJumpChoice.setValue(0);
            SysApp.getInstance().getModelBank().settingsLangInfoDirectJumpChoice.setValue(1);
        } else if (Framework.getLanguageManager().isSwdlActive()) {
            this.pwrLogMain.log(1000000, "Language Change is still active! Jumping ..");
            SysApp.getInstance().getModelBank().settingsLangInfoDirectJumpChoice.setValue(0);
            SysApp.getInstance().getModelBank().settingsLangInfoDirectJumpChoice.setValue(1);
        }
    }

    private void cancelDisplayCloseTimer() {
        this.pwrLogMain.log(1000000, 2032664);
        if (this.displayCloseTimer != null) {
            this.displayCloseTimer.cancel();
        }
    }

    private void processOn() {
        this.audioHandler.demute();
        if (this.framewokInitialized) {
            Framework.getHMIService().removePopup(2);
            Framework.getHMIService().removePopup(15);
            Framework.getHMIService().removePopup(3);
        }
        if (!displayDeactivatedByButton) {
            this.nativeDisplayHandler.switchDisplayPowerState(0, 1);
            this.nativeDisplayHandler.switchDisplayTurnState(0, true);
        } else {
            this.pwrLogMain.log(1000000, 2032665);
            this.nativeDisplayHandler.switchDisplayPowerState(0, 0);
            displayButtonBackupPowerState = 1;
        }
        if (this.q21MessageActive) {
            this.processOnQ21(106);
        }
    }

    private void processOnNoDisplay() {
        this.audioHandler.demute();
        if (this.framewokInitialized) {
            Framework.getHMIService().removePopup(2);
            Framework.getHMIService().showPopup(15);
        }
        this.nativeDisplayHandler.switchDisplayPowerState(0, 0);
        this.nativeDisplayHandler.switchDisplayTurnState(0, false);
    }

    private void processOnSleepscreen() {
        this.pwrLogMain.log(1000000, "processOnSleepscreen()");
        this.audioHandler.mute();
        if (this.framewokInitialized) {
            Framework.getHMIService().removePopup(2);
            Framework.getHMIService().removePopup(15);
            Framework.getHMIService().showPopup(3);
        }
        if (currentPowerState != 2) {
            if (!displayDeactivatedByButton) {
                this.nativeDisplayHandler.switchDisplayPowerState(0, 1);
                this.nativeDisplayHandler.switchDisplayTurnState(0, true);
            } else {
                this.pwrLogMain.log(1000000, 2032666);
                this.nativeDisplayHandler.switchDisplayPowerState(0, 0);
                displayButtonBackupPowerState = 5;
            }
        } else {
            this.pwrLogMain.log(1000000, 2032667);
        }
    }

    private void processOnQ21(int n) {
        this.pwrLogMain.log(1000000, 2032668, (long)n);
        if (currentPowerState == 1 || currentPowerState == 2) {
            this.audioHandler.demute();
        }
        if (n != 102 && this.framewokInitialized) {
            Framework.getHMIService().removePopup(9);
            Framework.getHMIService().showPopup(9);
            Framework.getHMIService().removePopup(3);
            Framework.getHMIService().removePopup(2);
            Framework.getHMIService().removePopup(15);
        }
        this.nativeDisplayHandler.switchDisplayPowerState(0, 1);
        this.nativeDisplayHandler.switchDisplayTurnState(0, true);
    }

    private void processOnEntOff(int n) {
        this.pwrLogMain.log(1000000, 2032669, (long)n);
        this.audioHandler.mute();
        if (this.customerDownloadActive) {
            this.jumpToCustomerDownload();
        } else if (n != 102 && this.framewokInitialized) {
            Framework.getHMIService().removePopup(3);
            Framework.getHMIService().removePopup(2);
            Framework.getHMIService().removePopup(15);
        }
        this.nativeDisplayHandler.switchDisplayPowerState(0, 1);
        this.nativeDisplayHandler.switchDisplayTurnState(0, true);
        this.processEvent(1);
    }

    private void processOffEntOffButDisplayOn(int n) {
        this.pwrLogMain.log(1000000, 2032670, (long)n);
        this.audioHandler.mute();
        if (this.framewokInitialized) {
            if (n == 102) {
                Framework.getHMIService().showPopup(2);
            } else {
                Framework.getHMIService().removePopup(2);
            }
            Framework.getHMIService().removePopup(3);
        }
        this.nativeDisplayHandler.switchDisplayPowerState(0, 1);
        this.nativeDisplayHandler.switchDisplayTurnState(0, true);
    }

    private void processStandby() {
        this.audioHandler.mute();
        if (extendedPowerState == -1 || extendedPowerState == 106 || extendedPowerState == 110) {
            if (this.framewokInitialized) {
                Framework.getHMIService().removePopup(3);
                Framework.getHMIService().removePopup(15);
                Framework.getHMIService().showPopup(2);
            }
            this.nativeDisplayHandler.switchDisplayPowerState(0, 0);
            this.nativeDisplayHandler.switchDisplayTurnState(0, false);
        } else if (this.customerDownloadActive) {
            this.jumpToCustomerDownload();
        } else if (this.climateActive) {
            Framework.getHMIService().removePopup(3);
            Framework.getHMIService().removePopup(15);
            Framework.getHMIService().showPopup(2);
        } else {
            this.pwrLogMain.log(1000000, 2032671, (long)extendedPowerState);
        }
    }

    private void processStandbyShutdown() {
    }

    private void processExtendedStateDownload(boolean bl, int n) {
        if (currentPowerState == 5 || currentPowerState == 3) {
            if (bl) {
                this.processOnEntOff(108);
            } else {
                if (this.rearviewActive) {
                    extendedPowerState = 100;
                    return;
                }
                if (this.q21MessageActive) {
                    extendedPowerState = 106;
                    return;
                }
                if (this.phoneActive) {
                    extendedPowerState = 104;
                    return;
                }
                if (this.climateActive) {
                    extendedPowerState = 102;
                    if (this.framewokInitialized) {
                        if (currentPowerState == 5) {
                            Framework.getHMIService().showPopup(3);
                        } else {
                            Framework.getHMIService().showPopup(2);
                        }
                    }
                    return;
                }
                extendedPowerState = -1;
                this.setCurrentPowerState(n);
            }
        } else if (currentPowerState == 2) {
            if (bl) {
                this.typeDisplayButton(true);
                this.retypeDisplayButton = true;
                this.processOn();
            } else {
                if (this.rearviewActive) {
                    extendedPowerState = 100;
                    return;
                }
                if (this.q21MessageActive) {
                    extendedPowerState = 106;
                    return;
                }
                if (this.phoneActive) {
                    extendedPowerState = 104;
                    return;
                }
                if (this.climateActive) {
                    extendedPowerState = 102;
                    if (this.framewokInitialized) {
                        if (currentPowerState == 5) {
                            Framework.getHMIService().showPopup(3);
                        } else {
                            Framework.getHMIService().showPopup(2);
                        }
                    }
                    return;
                }
                extendedPowerState = -1;
                if (this.retypeDisplayButton) {
                    this.retypeDisplayButton = false;
                    this.typeDisplayButton(false);
                }
                this.setCurrentPowerState(n);
            }
        } else {
            if (this.rearviewActive) {
                extendedPowerState = 100;
                return;
            }
            if (this.q21MessageActive) {
                extendedPowerState = 106;
                return;
            }
            if (this.phoneActive) {
                extendedPowerState = 104;
                return;
            }
            if (this.climateActive) {
                extendedPowerState = 102;
                return;
            }
            extendedPowerState = -1;
            if (!bl && this.retypeDisplayButton) {
                this.retypeDisplayButton = false;
                this.typeDisplayButton(false);
            }
        }
    }

    private void processExtendedStateCall(boolean bl, int n) {
        if (currentPowerState == 5 || currentPowerState == 3) {
            if (bl) {
                this.processOnEntOff(104);
            } else {
                if (this.rearviewActive) {
                    extendedPowerState = 100;
                    return;
                }
                if (this.q21MessageActive) {
                    extendedPowerState = 106;
                    return;
                }
                if (this.customerDownloadActive) {
                    extendedPowerState = 108;
                    return;
                }
                if (this.climateActive) {
                    extendedPowerState = 102;
                    if (this.framewokInitialized) {
                        if (currentPowerState == 5) {
                            Framework.getHMIService().showPopup(3);
                        } else {
                            Framework.getHMIService().showPopup(2);
                        }
                    }
                    return;
                }
                extendedPowerState = -1;
                this.setCurrentPowerState(n);
            }
        } else if (currentPowerState == 2) {
            if (bl) {
                this.typeDisplayButton(true);
                this.retypeDisplayButton = true;
                this.processOn();
            } else {
                if (this.rearviewActive) {
                    extendedPowerState = 100;
                    return;
                }
                if (this.q21MessageActive) {
                    extendedPowerState = 106;
                    return;
                }
                if (this.customerDownloadActive) {
                    extendedPowerState = 108;
                    return;
                }
                if (this.climateActive) {
                    extendedPowerState = 102;
                    if (this.framewokInitialized) {
                        if (currentPowerState == 5) {
                            Framework.getHMIService().showPopup(3);
                        } else {
                            Framework.getHMIService().showPopup(2);
                        }
                    }
                    return;
                }
                extendedPowerState = -1;
                if (this.retypeDisplayButton) {
                    this.retypeDisplayButton = false;
                    this.typeDisplayButton(false);
                }
                this.setCurrentPowerState(n);
            }
        } else {
            if (this.rearviewActive) {
                extendedPowerState = 100;
                return;
            }
            if (this.q21MessageActive) {
                extendedPowerState = 106;
                return;
            }
            if (this.customerDownloadActive) {
                extendedPowerState = 108;
                return;
            }
            if (this.climateActive) {
                extendedPowerState = 102;
                return;
            }
            extendedPowerState = -1;
            if (!bl && this.retypeDisplayButton) {
                this.retypeDisplayButton = false;
                this.typeDisplayButton(false);
            }
        }
    }

    private void processExtendedStateQ21(boolean bl, int n) {
        if (currentPowerState == 5 || currentPowerState == 1) {
            if (bl) {
                this.processOnQ21(106);
            } else {
                Framework.getHMIService().removePopup(9);
                if (this.rearviewActive) {
                    extendedPowerState = 100;
                    return;
                }
                if (this.customerDownloadActive) {
                    extendedPowerState = 108;
                    return;
                }
                if (this.phoneActive) {
                    extendedPowerState = 104;
                    return;
                }
                if (this.climateActive) {
                    extendedPowerState = 102;
                    if (this.framewokInitialized) {
                        if (currentPowerState == 5) {
                            Framework.getHMIService().showPopup(3);
                        } else {
                            Framework.getHMIService().showPopup(2);
                        }
                    }
                } else {
                    extendedPowerState = -1;
                }
                if (extendedPowerState == -1) {
                    this.setCurrentPowerState(n);
                } else {
                    this.processOnEntOff(extendedPowerState);
                }
            }
        } else if (currentPowerState == 2) {
            if (bl) {
                this.typeDisplayButton(true);
                this.retypeDisplayButton = true;
                this.processOn();
            } else {
                if (this.rearviewActive) {
                    extendedPowerState = 100;
                    return;
                }
                if (this.phoneActive) {
                    extendedPowerState = 104;
                    return;
                }
                if (this.customerDownloadActive) {
                    extendedPowerState = 108;
                    return;
                }
                if (this.climateActive) {
                    extendedPowerState = 102;
                    if (this.framewokInitialized) {
                        if (currentPowerState == 5) {
                            Framework.getHMIService().showPopup(3);
                        } else {
                            Framework.getHMIService().showPopup(2);
                        }
                    }
                } else {
                    extendedPowerState = -1;
                }
                if (this.retypeDisplayButton) {
                    this.retypeDisplayButton = false;
                    this.typeDisplayButton(false);
                }
                this.setCurrentPowerState(n);
            }
        } else {
            if (this.rearviewActive) {
                extendedPowerState = 100;
                return;
            }
            if (this.phoneActive) {
                extendedPowerState = 104;
                return;
            }
            if (this.customerDownloadActive) {
                extendedPowerState = 108;
                return;
            }
            if (this.climateActive) {
                extendedPowerState = 102;
                return;
            }
            extendedPowerState = -1;
            if (!bl && this.retypeDisplayButton) {
                this.retypeDisplayButton = false;
                this.typeDisplayButton(false);
            }
        }
    }

    private void processExtendedStateClimate(boolean bl, int n) {
        if (currentPowerState == 5) {
            if (bl) {
                this.processOnEntOff(102);
            } else {
                if (this.rearviewActive) {
                    extendedPowerState = 100;
                    return;
                }
                if (this.q21MessageActive) {
                    extendedPowerState = 106;
                    return;
                }
                if (this.customerDownloadActive) {
                    extendedPowerState = 108;
                    return;
                }
                if (this.phoneActive) {
                    extendedPowerState = 104;
                    return;
                }
                extendedPowerState = -1;
                this.setCurrentPowerState(n);
            }
        } else if (currentPowerState == 3) {
            if (bl) {
                if (!isD3) {
                    this.processOnEntOff(102);
                }
            } else {
                if (this.rearviewActive) {
                    extendedPowerState = 100;
                    return;
                }
                if (this.q21MessageActive) {
                    extendedPowerState = 106;
                    return;
                }
                if (this.customerDownloadActive) {
                    extendedPowerState = 108;
                    return;
                }
                if (this.phoneActive) {
                    extendedPowerState = 104;
                    return;
                }
                extendedPowerState = -1;
                this.setCurrentPowerState(n);
            }
        } else if (currentPowerState == 2) {
            if (bl) {
                if (!isD3) {
                    this.nativeDisplayHandler.switchDisplayPowerState(0, 1);
                }
            } else {
                if (this.rearviewActive) {
                    extendedPowerState = 100;
                    return;
                }
                if (this.q21MessageActive) {
                    extendedPowerState = 106;
                    return;
                }
                if (this.customerDownloadActive) {
                    extendedPowerState = 108;
                    return;
                }
                if (this.phoneActive) {
                    extendedPowerState = 104;
                    return;
                }
                extendedPowerState = -1;
                this.setCurrentPowerState(n);
            }
        } else if (!bl) {
            if (this.rearviewActive) {
                extendedPowerState = 100;
                return;
            }
            if (this.q21MessageActive) {
                extendedPowerState = 106;
                return;
            }
            if (this.customerDownloadActive) {
                extendedPowerState = 108;
                return;
            }
            if (this.phoneActive) {
                extendedPowerState = 104;
                return;
            }
            extendedPowerState = -1;
        }
    }

    private void processExtendedStateRearview(boolean bl, int n) {
        if (currentPowerState == 5 || currentPowerState == 3) {
            if (bl) {
                this.processOnEntOff(100);
            } else {
                if (this.phoneActive) {
                    extendedPowerState = 104;
                    return;
                }
                if (this.q21MessageActive) {
                    extendedPowerState = 106;
                    return;
                }
                if (this.customerDownloadActive) {
                    extendedPowerState = 108;
                    return;
                }
                if (this.climateActive) {
                    extendedPowerState = 102;
                    if (this.framewokInitialized) {
                        if (currentPowerState == 5) {
                            Framework.getHMIService().showPopup(3);
                        } else {
                            Framework.getHMIService().showPopup(2);
                        }
                    }
                    return;
                }
                extendedPowerState = -1;
                this.setCurrentPowerState(n);
            }
        } else if (currentPowerState == 2) {
            if (bl) {
                this.typeDisplayButton(true);
                this.retypeDisplayButton = true;
                displayDeactivatedByButton = false;
                this.processOn();
            } else {
                if (this.phoneActive) {
                    extendedPowerState = 104;
                    return;
                }
                if (this.q21MessageActive) {
                    extendedPowerState = 106;
                    return;
                }
                if (this.customerDownloadActive) {
                    extendedPowerState = 108;
                    return;
                }
                if (this.climateActive) {
                    extendedPowerState = 102;
                    if (this.framewokInitialized) {
                        if (currentPowerState == 5) {
                            Framework.getHMIService().showPopup(3);
                        } else {
                            Framework.getHMIService().showPopup(2);
                        }
                    }
                    return;
                }
                extendedPowerState = -1;
                if (this.retypeDisplayButton) {
                    this.retypeDisplayButton = false;
                    this.typeDisplayButton(false);
                }
                this.setCurrentPowerState(n);
            }
        } else {
            if (this.phoneActive) {
                extendedPowerState = 104;
                return;
            }
            if (this.q21MessageActive) {
                extendedPowerState = 106;
                return;
            }
            if (this.customerDownloadActive) {
                extendedPowerState = 108;
                return;
            }
            if (this.climateActive) {
                extendedPowerState = 102;
                return;
            }
            extendedPowerState = -1;
            if (!bl && this.retypeDisplayButton) {
                this.retypeDisplayButton = false;
                this.typeDisplayButton(false);
            }
        }
    }

    private void processCritcalTemperature() {
        this.pwrLogDsi.log(1000, 2032672);
        if (this.framewokInitialized) {
            Framework.getHMIService().showPopup(13);
            Framework.getHMIService().removePopup(3);
            Framework.getHMIService().removePopup(2);
            Framework.getHMIService().removePopup(15);
        }
        this.nativeDisplayHandler.switchDisplayPowerState(0, 1);
        this.nativeDisplayHandler.switchDisplayTurnState(0, true);
        this.restartDisplayCloseTimer();
        Framework.getInfotainmentrecorder().logSystemState(11);
    }

    private void processOff() {
        this.audioHandler.mute();
        this.nativeDisplayHandler.switchDisplayPowerState(0, 0);
        this.nativeDisplayHandler.switchDisplayTurnState(0, false);
    }

    public void setCurrentPowerState(int n) {
        this.pwrLogMain.log(1000000, 2032673, (Object)this.getPowerStateNameById(n));
        System.err.println("CPS: " + n);
        switch (n) {
            case 0: {
                currentPowerState = n;
                displayDeactivatedByButton = false;
                this.processOff();
                break;
            }
            case 1: {
                currentPowerState = n;
                displayDeactivatedByButton = false;
                this.processOn();
                break;
            }
            case 2: {
                currentPowerState = n;
                this.processOnNoDisplay();
                break;
            }
            case 5: {
                if (!isB8Q5) {
                    displayDeactivatedByButton = false;
                }
                if (this.q4Active) {
                    this.q4Active = false;
                }
                if (extendedPowerState == 110) {
                    extendedPowerState = -1;
                }
                if (extendedPowerState == -1) {
                    if (isD3) {
                        this.pwrLogMain.log(100000000, 2032674);
                        this.processStandby();
                        currentPowerState = 3;
                        displayButtonBackupPowerState = n;
                        break;
                    }
                    if (currentPowerState == 2 || displayDeactivatedByButton) {
                        this.processStandby();
                        displayButtonBackupPowerState = n;
                        currentPowerState = n;
                        break;
                    }
                    if (isD3) {
                        this.processOffEntOffButDisplayOn(extendedPowerState);
                    } else {
                        this.processOnSleepscreen();
                    }
                    currentPowerState = n;
                    displayButtonBackupPowerState = n;
                    break;
                }
                if (extendedPowerState == 102 || extendedPowerState == 106) {
                    if (isD3) {
                        this.processOffEntOffButDisplayOn(extendedPowerState);
                    } else {
                        this.processOnSleepscreen();
                    }
                    currentPowerState = n;
                    displayButtonBackupPowerState = n;
                    break;
                }
                this.processOnEntOff(extendedPowerState);
                currentPowerState = n;
                displayButtonBackupPowerState = n;
                break;
            }
            case 7: {
                currentPowerState = n;
                this.processCritcalTemperature();
                break;
            }
            case 3: {
                currentPowerState = n;
                displayDeactivatedByButton = false;
                this.processStandby();
                break;
            }
            case 4: {
                currentPowerState = n;
                this.processStandbyShutdown();
                break;
            }
            case 99: {
                currentPowerState = n;
                this.processStandby();
                break;
            }
            default: {
                this.pwrLogDsi.log(100000, 2032675, (Object)this.getPowerStateNameById(currentPowerState));
                this.setCurrentPowerState(1);
                return;
            }
        }
        this.processEvent(currentPowerState);
        this.statistics.setPowerState(currentPowerState);
    }

    public static int getCurrentPowerState() {
        return currentPowerState;
    }

    public void setDeviceInterface(Object object) {
        if (object == null) {
            this.nativePowerHandler.setPwrMgmtDsi(null);
            return;
        }
        this.pwrLogDsi.log(1000000, 2032676, object);
        try {
            this.nativePowerHandler.setPwrMgmtDsi((DSIPowerManagement)object);
        }
        catch (ClassCastException classCastException) {
            this.pwrLogMain.log(10000, 2032677, object);
        }
    }

    public void processEvent(int n) {
        this.pwrLogMain.log(1000000, 2032678, (Object)this.getPowerStateNameById(n));
        PowerEventListener[] powerEventListenerArray = (PowerEventListener[])(Object)this.listeners.toArray(new PowerEventListener[0]);
        try {
            for (int i = 0; i < powerEventListenerArray.length; ++i) {
                powerEventListenerArray[i].processPowerEvent(n);
            }
        }
        catch (Exception exception) {
            this.pwrLogMain.log(10000, 2032679, (Throwable)exception);
        }
    }

    protected void deinit() {
    }

    public String getPowerStateNameById(int n) {
        String string = null;
        switch (n) {
            case 1: {
                string = "POWERSTATE_ON";
                break;
            }
            case 0: {
                string = "POWERSTATE_OFF";
                break;
            }
            case 2: {
                string = "POWERSTATE_ON_NODISPLAY";
                break;
            }
            case 5: {
                string = "POWERSTATE_ON_SLEEPSCREEN";
                break;
            }
            case 3: {
                string = "POWERSTATE_STANDBY";
                break;
            }
            case 6: {
                string = "POWERSTATE_ON_REARVIEW";
                break;
            }
            case 4: {
                string = "POWERSTATE_STANDBY_SHUTDOWN";
                break;
            }
            default: {
                string = "UNKNOWN POWER STATE";
            }
        }
        return string;
    }

    DiagProxy getDiagProxy() {
        if (diagProxy == null) {
            diagProxy = new DiagProxy();
        }
        return diagProxy;
    }

    public void checkInitialPowerStateValidity() {
        this.pwrLogMain.log(1000000, 2032681, this.q21MessageActive);
        if (!this.framewokInitialized) {
            this.framewokInitialized = true;
            switch (currentPowerState) {
                case 5: {
                    this.setCurrentPowerState(currentPowerState);
                    break;
                }
                case 2: {
                    this.setCurrentPowerState(currentPowerState);
                    break;
                }
                default:
            }
        }
    }

    public void setExtendedPowerState(int n) {
        this.pwrLogMain.log(1000000, 2032682, (long)n);
        System.err.println("XPS: " + n);
        if (currentPowerState == 0 || currentPowerState == 7) {
            this.pwrLogMain.log(1000000, "CurrentPowerstate is OFF or Critical Temp, ignoring extended powerstate.");
        } else if (extendedPowerState == 110 && n != 111) {
            this.pwrLogMain.log(1000000, "Q4 - Transport Mode is active, ignoring other extended power states");
            return;
        }
        switch (n) {
            case 104: {
                this.phoneActive = true;
                this.processExtendedStateCall(true, currentPowerState);
                extendedPowerState = n;
                break;
            }
            case 105: {
                if (this.phoneActive) {
                    this.phoneActive = false;
                    this.processExtendedStateCall(false, currentPowerState);
                }
                break;
            }
            case 100: {
                this.rearviewActive = true;
                this.processExtendedStateRearview(true, currentPowerState);
                extendedPowerState = n;
                break;
            }
            case 101: {
                if (this.rearviewActive) {
                    this.rearviewActive = false;
                    this.processExtendedStateRearview(false, currentPowerState);
                }
                break;
            }
            case 102: {
                if (!isD3) {
                    this.climateActive = true;
                    this.processExtendedStateClimate(true, currentPowerState);
                    extendedPowerState = n;
                }
                break;
            }
            case 103: {
                if (this.climateActive) {
                    this.processExtendedStateClimate(false, currentPowerState);
                    this.climateActive = false;
                }
                break;
            }
            case 106: {
                this.q21MessageActive = true;
                this.processExtendedStateQ21(true, currentPowerState);
                extendedPowerState = n;
                break;
            }
            case 107: {
                if (this.q21MessageActive) {
                    this.q21MessageActive = false;
                    this.processExtendedStateQ21(false, currentPowerState);
                }
                break;
            }
            case 108: {
                this.customerDownloadActive = true;
                this.processExtendedStateDownload(true, currentPowerState);
                extendedPowerState = n;
                break;
            }
            case 109: {
                if (this.customerDownloadActive) {
                    this.customerDownloadActive = false;
                    this.processExtendedStateDownload(false, currentPowerState);
                }
                break;
            }
            case 110: {
                this.q4Active = true;
                this.climateActive = false;
                if (extendedPowerState != 108) {
                    extendedPowerState = n;
                    if (this.q21MessageActive) {
                        if (this.framewokInitialized) {
                            Framework.getHMIService().removePopup(9);
                        }
                        this.q21MessageActive = false;
                    }
                    break;
                }
                this.pwrLogMain.log(1000000, "Download is active, ignoring Q4/Q2");
                break;
            }
            case 111: {
                if (this.q4Active) {
                    if (extendedPowerState == 110) {
                        extendedPowerState = -1;
                    }
                    this.q4Active = false;
                }
                break;
            }
            default: {
                extendedPowerState = -1;
            }
        }
    }

    public void addMessageDistributor(MessageDistributor messageDistributor) {
    }

    public void processMessage(int n) {
    }

    public PowerStatistics getPowerStatistics() {
        return this.statistics;
    }

    private void typeDisplayButton(boolean bl) {
        if (bl && displayDeactivatedByButton) {
            this.displayButtonTyped();
        } else if (!bl && !displayDeactivatedByButton) {
            this.displayButtonTyped();
        }
    }

    public void displayButtonTyped() {
        System.err.println("PS: DBT");
        if (isB8Q5 && currentPowerState == 2 && displayButtonBackupPowerState == 5) {
            this.pwrLogMain.log(10000, "System is B5/Q5, currState - NoDisplay, backupState - Sleepscreen");
            return;
        }
        if (currentPowerState == 0 || currentPowerState == 7) {
            this.pwrLogMain.log(10000, "Displaybutton during Powerstate OFF or critical temperature, ignoring");
            return;
        }
        this.retypeDisplayButton = false;
        this.pwrLogMain.log(10000000, 2032683, getPowerStateNameById(currentPowerState));
        if (currentPowerState == 3) {
            displayDeactivatedByButton = false;
        } else {
            displayDeactivatedByButton = displayDeactivatedByButton ? false : true;
        }
        if (extendedPowerState != 106) {
            if (currentPowerState == 2) {
                currentPowerState = displayButtonBackupPowerState;
                setCurrentPowerState(displayButtonBackupPowerState);
            } else if (currentPowerState == 1) {
                displayButtonBackupPowerState = currentPowerState;
                setCurrentPowerState(2);
            } else if (currentPowerState == 99) {
                currentPowerState = 5;
                setCurrentPowerState(currentPowerState);
            } else if (currentPowerState == 5) {
                displayButtonBackupPowerState = currentPowerState;
                processStandby();
                currentPowerState = 99;
            }
        } else {
            this.pwrLogMain.log(1000000, 2032684, this.climateActive, this.phoneActive);
            this.pwrLogMain.log(1000000, 2032685, this.q21MessageActive, this.rearviewActive);
        }
    }

    public void setHMIReady() {
        this.pwrLogMain.log(1000000, 2032686);
        this.checkInitialPowerStateValidity();
        this.audioHandler.enableAudioHandling();
        if (this.q21MessageActive) {
            this.setExtendedPowerState(106);
        }
        if (currentPowerState != 3 && currentPowerState != 5 && currentPowerState != 0 && currentPowerState != -1) {
            this.audioHandler.demute();
        }
        this.nativePowerHandler.setHMIReady();
    }

    public static int getExtendedPowerState() {
        return extendedPowerState;
    }

    public void cancelTimer(Timer timer) {
    }

    public void fireTimer(Timer timer) {
        if (timer.equals(this.displayCloseTimer)) {
            extendedPowerState = -1;
            this.pwrLogMain.log(1000000, 2032687);
            this.processStandby();
        }
    }

    static {
        timeStamp = System.currentTimeMillis();
        isD3 = SysConst.getSysConst(30) == 0;
        isB8Q5 = SysConst.getSysConst(30) == 4 || SysConst.getSysConst(30) == 3;
        currentPowerState = -1;
        extendedPowerState = -1;
        displayDeactivatedByButton = false;
    }

    class DiagProxy
    implements SwDiagnosisGateway {
        private final String[] keys = new String[]{"activePowerState", "activeDisplayPowerState", "activeDisplayTurnState"};
        private final String[] cmds = new String[]{"switchDisplayPower", "turnDisplay", "setPowerState", "displayButtonTyped", "setExtPowerState"};

        DiagProxy() {
        }

        public int getId() {
            return 995;
        }

        public String[] getKeys() {
            return this.keys;
        }

        public String getName() {
            return "Powermanager";
        }

        public Object getValue(String string) {
            if (string.equals("activePowerState")) {
                return PowerManagerImpl.this.getPowerStateNameById(currentPowerState);
            }
            if (string.equals("activeDisplayPowerState")) {
                return "" + PowerManagerImpl.this.nativeDisplayHandler.getDisplayPowerState();
            }
            if (string.equals("activeDisplayTurnState")) {
                return "" + PowerManagerImpl.this.nativeDisplayHandler.getDisplayOpenState();
            }
            return null;
        }

        public String[] getCommands() {
            return this.cmds;
        }

        public int processCommand(String string, Object object) {
            try {
                if (string.equals("switchDisplayPower")) {
                    if (Boolean.valueOf((String)object).booleanValue()) {
                        PowerManagerImpl.this.nativeDisplayHandler.switchDisplayPowerState(0, 1);
                    } else {
                        PowerManagerImpl.this.nativeDisplayHandler.switchDisplayPowerState(0, 0);
                    }
                } else if (string.equals("displayButtonTyped")) {
                    PowerManagerImpl.getInstance().displayButtonTyped();
                } else if (string.equals("turnDisplay")) {
                    if (Boolean.valueOf((String)object).booleanValue()) {
                        PowerManagerImpl.this.nativeDisplayHandler.switchDisplayTurnState(0, true);
                    } else {
                        PowerManagerImpl.this.nativeDisplayHandler.switchDisplayTurnState(0, false);
                    }
                } else if (string.equals("setPowerState")) {
                    PowerManagerImpl.this.setCurrentPowerState(Integer.parseInt((String)object));
                } else if (string.equals("setExtPowerState")) {
                    PowerManagerImpl.this.setExtendedPowerState(Integer.parseInt((String)object));
                } else {
                    return -10;
                }
            }
            catch (Exception exception) {
                PowerManagerImpl.this.pwrLogMain.log(10000, 2032680);
                return -1;
            }
            return 0;
        }
    }
}

