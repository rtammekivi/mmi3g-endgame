/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.ClampStateListener;
import de.audi.atip.sysapp.SpeedThresholdListener;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;

public class BluetoothAccessibleHandler
implements SpeedThresholdListener,
TimerListener,
ClampStateListener {
    private int accessibleTime;
    private boolean clampSState = false;
    private LogChannel logger;
    private boolean exceedsUpperThreshold = false;
    private BluetoothApplication btApp;
    private Timer timer;
    private int clampStateCounter = 0;

    public BluetoothAccessibleHandler(LogChannel logChannel, int n, BluetoothApplication bluetoothApplication) {
        this.logger = logChannel;
        this.btApp = bluetoothApplication;
        this.accessibleTime = n;
        this.timer = new Timer(this.accessibleTime, true, this);
        float f = SysApp.getInstance().getCurrentSpeed();
    }

    public void register() {
        this.logger.log(10000000, 721467, this.clampSState);
        SysApp.getInstance().registerClampStateListener(this);
        SysApp.getInstance().registerCallback(this, 1);
    }

    public boolean isSClampOn() {
        return this.clampSState;
    }

    public synchronized void updateClampSState(boolean bl) {
        this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] Entered.");
        if (this.clampSState == bl) {
            this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] Clamp S state did not change, do nothing and leave. Current value: %1, new value: %2", this.clampSState, bl);
            return;
        }
        this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] Clamp S state changed. Current value: %1,  new value: %2", this.clampSState, bl);
        ++this.clampStateCounter;
        this.clampSState = bl;
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        int n = settingsModelBank.btDiscoverabilityChoice.getValue();
        int n2 = this.btApp.getBtState();
        if (this.clampSState && this.clampStateCounter > 1) {
            this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] Clamp S state is switched on during uptime");
            if (n == 2) {
                this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] Selected accessible mode in HMI is AUTO.");
                if (this.btApp.getBtState() == 0 && settingsModelBank.speedLimitChoice.getValue() == 0) {
                    this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] BT is ON and speed is below threshold -> set accessible mode ON.");
                    this.timer.cancel();
                    this.timer.restart();
                    this.btApp.setAccessibleMode(5);
                } else {
                    this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] BT is not ON or speed is upper threshold -> set accessible mode OFF.");
                    this.timer.cancel();
                    this.btApp.setAccessibleMode(3);
                }
            } else if (n == 1) {
                this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] Selected accessible mode in HMI is ON.");
                if (this.btApp.getBtState() == 0) {
                    this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] BT is ON -> set accessible mode ON.");
                    this.timer.cancel();
                    this.btApp.setAccessibleMode(4);
                } else {
                    this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] BT is OFF -> set accessible mode OFF.");
                    this.timer.cancel();
                    this.btApp.setAccessibleMode(3);
                }
            } else {
                this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] Selected accessible mode in HMI is OFF -> set accessible mode OFF.");
                this.timer.cancel();
                this.btApp.setAccessibleMode(3);
            }
        } else if (this.clampSState && this.clampStateCounter == 1) {
            this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] Clamp S state is switched on during startup");
            if (n2 == -1) {
                this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] BT state is undefined, do nothing");
            } else if (n == 2 && n2 == 0 && settingsModelBank.speedLimitChoice.getValue() == 0) {
                this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] BT state ON, discoverability mode in HMI is AUTO and below threshold -> set accessible mode ON");
                this.timer.cancel();
                this.timer.restart();
                this.btApp.setAccessibleMode(5);
            } else if (n == 1 && n2 == 0) {
                this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] BT state ON, discoverability mode in HMI is ON -> set accessible mode ON");
                this.btApp.setAccessibleMode(4);
            } else {
                this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] BT state: %1, discoverability mode in HMI: %2 -> set accessible mode OFF", (long)n2, (long)n);
                this.btApp.setAccessibleMode(3);
            }
        } else if (!this.clampSState) {
            this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] Clamp S state is switched OFF during uptime");
            if (n == 2) {
                this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] Discoverability mode in HMI is AUTO -> set accessible mode OFF.");
                this.timer.cancel();
                this.btApp.setAccessibleMode(3);
            } else {
                this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] Discoverability mode in HMI is ON or OFF -> set accessible mode OFF.");
                this.btApp.setAccessibleMode(3);
            }
        } else {
            this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] This clamp S state should not happen -> do nothing.");
        }
        if (this.clampSState) {
            this.logger.log(10000000, 721476);
            this.btApp.clampSStateChanged(1);
        } else {
            this.logger.log(10000000, 721477);
            this.btApp.clampSStateChanged(0);
        }
        this.logger.log(10000000, "[BluetoothAccessibleHandler#updateClampSState] Left.");
    }

    public void updateClamp15State(boolean bl) {
    }

    public void updateClampXState(boolean bl) {
    }

    void btStateChanged() {
        this.logger.log(10000000, "[BluetoothAccessibleHandler#btStateChanged] BT state changed, check conditions for discoverability.");
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.accessibleModeSelectedInHMI(settingsModelBank.btDiscoverabilityChoice.getValue());
    }

    synchronized void accessibleModeSelectedInHMI(int n) {
        this.logger.log(10000000, 721478, (long)n);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        settingsModelBank.btDiscoverabilityChoice.setValue(n);
        this.btApp.getStorage().saveDiscoverabilityMode(n);
        if (n == 2) {
            this.logger.log(10000000, "[BluetoothAccessibleHandler#accessibleModeSelectedInHMI] AUTO is set in HMI.");
            if (this.clampSState && this.btApp.getBtState() == 0 && settingsModelBank.speedLimitChoice.getValue() == 0) {
                this.logger.log(10000000, "[BluetoothAccessibleHandler#accessibleModeSelectedInHMI] AUTO is set in HMI, clamp state and BT state are ON, speed below threshold, set accessible mode to ON.");
                this.timer.cancel();
                this.timer.restart();
                this.btApp.setAccessibleMode(5);
            } else {
                this.logger.log(10000000, "[BluetoothAccessibleHandler#accessibleModeSelectedInHMI] Clamp S state is OFF or BT is OFF or speed exceeds threshold, AUTO is set in HMI, set accessible mode to OFF.");
                this.timer.cancel();
                this.btApp.setAccessibleMode(3);
            }
        } else if (n == 1) {
            this.logger.log(10000000, "[BluetoothAccessibleHandler#accessibleModeSelectedInHMI] ON is set in HMI.");
            this.timer.cancel();
            if (this.btApp.getBtState() == 0 && this.clampSState) {
                this.logger.log(10000000, "[BluetoothAccessibleHandler#accessibleModeSelectedInHMI] ON is set in HMI, clamp S state is ON, BT is ON, set accessible mode to ON.");
                this.btApp.setAccessibleMode(4);
            } else {
                this.logger.log(10000000, "[BluetoothAccessibleHandler#accessibleModeSelectedInHMI] ON is set in HMI, BT is OFF or clamp S state is OFF, set accessible mode to OFF.");
                this.btApp.setAccessibleMode(3);
            }
        } else if (n == 0) {
            this.logger.log(10000000, "[BluetoothAccessibleHandler#accessibleModeSelectedInHMI] OFF is set in HMI, set accessible mode to OFF.");
            this.timer.cancel();
            this.btApp.setAccessibleMode(3);
        } else {
            this.logger.log(10000, "[BluetoothAccessibleHandler#accessibleModeSelectedInHMI] Unknown value selected in HMI.");
        }
        this.logger.log(10000000, "[BluetoothAccessibleHandler#accessibleModeSelectedInHMI] Left.");
    }

    void updateAccessibleMode(int n) {
        this.logger.log(10000000, 721485, (long)n);
    }

    public synchronized void exceedsUpperThreshold() {
        this.logger.log(10000000, 721491);
        this.exceedsUpperThreshold = true;
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        if (settingsModelBank.btDiscoverabilityChoice.getValue() == 2) {
            this.logger.log(10000000, 721492);
            this.btApp.setAccessibleMode(3);
            this.timer.cancel();
        }
        if (this.btApp.getStorage().isSpeedThresholdReactionEnabled()) {
            settingsModelBank.speedLimitChoice.setValue(1);
        }
        this.logger.log(10000000, "[BluetoothAccessibleHandler#exceedsUpperThreshold] Left.");
    }

    public void belowLowerThreshold() {
        this.logger.log(10000000, 721493);
        this.exceedsUpperThreshold = false;
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        settingsModelBank.speedLimitChoice.setValue(0);
    }

    public synchronized void fireTimer(Timer timer) {
        this.logger.log(10000000, 721494);
        this.btApp.setAccessibleMode(3);
        this.logger.log(10000000, "[BluetoothAccessibleHandler#fireTimer] Left.");
    }

    public void cancelTimer(Timer timer) {
        this.logger.log(10000000, 721495);
    }
}

