/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.interapp.BluetoothService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import de.audi.tghu.settings.app.bluetooth.BluetoothHelper;
import de.audi.tghu.settings.app.bluetooth.commands.SwitchBtStateCommand;

public class BluetoothServiceImpl
implements BluetoothService {
    private LogChannel logger;
    private BluetoothApplication btApp;
    private boolean isNadAvailable = false;
    private boolean isTelSwitchedOn = true;
    private boolean simInserted = false;
    int cachedState1 = -1;
    int cachedState2 = -1;
    int cachedState3 = -1;
    int cachedState4 = -1;
    int cachedState5 = -1;
    int cachedState6 = -1;
    boolean callStateIdle = true;

    public BluetoothServiceImpl(BluetoothApplication bluetoothApplication, LogChannel logChannel) {
        this.logger = logChannel;
        this.btApp = bluetoothApplication;
        this.readNADFlag();
    }

    public void searchForMobiles() {
        this.logger.log(10000000, 721596);
        if (this.btApp.getBtState() == 0) {
            this.logger.log(10000000, 721597);
            SettingsModelBank settingsModelBank = ModelAccess.getModels();
            settingsModelBank.btSwitchEntyStateChoice.setValue(4);
            this.btApp.getInquiryManager().createSearchCmcdList(1);
        } else {
            this.logger.log(10000000, 721598);
        }
    }

    public void abortReconnect() {
        this.logger.log(10000000, 721599);
        this.btApp.abortReconnect();
    }

    public void activateBluetooth() {
        this.logger.log(10000000, 721600);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        ModelAccess.setBtSearchStateChoiceToWaiting();
        settingsModelBank.btDisableCancelInquiryChoice.setValue(1);
        SwitchBtStateCommand.createSwitchBtCmd(this.btApp, this.logger, 2);
        settingsModelBank.btSwitchEntyStateChoice.setValue(4);
        this.btApp.getInquiryManager().createSearchCmcdList(1);
    }

    public String[] getBthsDevices() {
        return this.btApp.getBthsDevices();
    }

    public void updateTelMode(int n) {
        this.logger.log(10000000, 721601, (long)n);
        switch (n) {
            case 0: 
            case 1: {
                this.logger.log(10000000, 721602, (long)n);
                this.setSimInserted(true);
                break;
            }
            default: {
                this.logger.log(10000000, 721603, (long)n);
                this.setSimInserted(false);
            }
        }
        if (n == 1) {
            this.logger.log(10000000, 721604);
            this.btApp.setSimInBths(true);
        } else {
            this.logger.log(10000000, 721605);
            this.btApp.setSimInBths(false);
        }
    }

    public void setSimInserted(boolean bl) {
        this.logger.log(10000000, 721606, bl);
        if (this.simInserted == bl) {
            this.logger.log(10000000, 721607);
        } else {
            this.logger.log(10000000, 721608, this.simInserted, bl);
            this.simInserted = bl;
            this.disableEnableBtProfiles();
        }
    }

    public void setNADAvailable(boolean bl) {
        this.logger.log(10000000, 721609, bl);
        this.isNadAvailable = bl;
        this.readNADFlag();
        this.disableEnableBtProfiles();
    }

    private void readNADFlag() {
        if (SysConst.getSysConst(56) == SysConst.getSysConst(1)) {
            this.logger.log(10000000, 721610);
            this.isNadAvailable = true;
        } else {
            this.logger.log(10000000, 721611);
            this.isNadAvailable = false;
        }
    }

    public void setCallStateIdle(boolean bl) {
        this.logger.log(10000000, 721612, bl);
        if (this.callStateIdle == bl) {
            this.logger.log(10000000, "[BluetoothServiceImpl#setCallStateIdle] No state change, do nothing.");
        } else {
            this.callStateIdle = bl;
            int n = this.getBitMask();
            if (bl) {
                if (this.isNadAvailable && BluetoothHelper.isHfpActivated() && !this.simInserted) {
                    this.logger.log(10000000, "[BluetoothServiceImpl#setCallStateIdle] Called, call state is idle, HFP and SIMAP available, SIM not inserted, enable SIMAP, HFP.");
                    this.btApp.getItemManager().enableProfilesForHmi(new int[]{4, 2});
                } else if (!this.isNadAvailable && BluetoothHelper.isHfpActivated() && !this.simInserted) {
                    this.logger.log(10000000, "[BluetoothServiceImpl#setCallStateIdle] Called, call state is idle, HFP available, SIM not inserted, enable HFP.");
                    this.btApp.getItemManager().enableProfilesForHmi(new int[]{2});
                } else {
                    this.logger.log(10000000, "[BluetoothServiceImpl#setCallStateIdle] Called, call state is idle, but do nothing.");
                }
            } else {
                this.logger.log(10000000, "[BluetoothServiceImpl#setCallStateIdle] Called, call state is NOT idle, disable SIMAP, HFP.");
                this.btApp.getItemManager().disableProfilesForHmiWithoutDisconnecting(new int[]{4, 2});
            }
        }
    }

    public void setTelSwitchedOn(boolean bl) {
        this.logger.log(10000000, 721615, bl);
        this.isTelSwitchedOn = bl;
        this.disableEnableBtProfiles();
    }

    private void disableEnableBtProfiles() {
        int n = this.getBitMask();
        this.checkSimapHeadsetHandsetProfile(n & 7);
        this.checkHfpOneProfile(n & 7);
        this.checkEnableDisablePhoneAccessoryMenuItemsInSearchMenu(n & 7);
        this.checkSimInserted(n & 0xF);
        this.checkEnableDisablePhoneMenuItemsInSearchMenu(n & 7, n & 8);
    }

    private int getBitMask() {
        int n = 0;
        if (this.isNadAvailable) {
            this.logger.log(10000000, 721616);
            n |= 1;
        }
        if (this.isTelSwitchedOn) {
            this.logger.log(10000000, 721617);
            n |= 2;
        }
        if (BluetoothHelper.isHfpActivated()) {
            this.logger.log(10000000, 721618);
            n |= 4;
        }
        if (this.simInserted) {
            this.logger.log(10000000, 721619);
            n |= 8;
        }
        this.logger.log(10000000, 721620, (Object)Integer.toBinaryString(n));
        return n;
    }

    private void checkSimInserted(int n) {
        this.logger.log(10000000, 721621, (long)n);
        int n2 = n & 8;
        if (n2 == this.cachedState4) {
            this.logger.log(10000000, 721622);
            return;
        }
        this.cachedState4 = n2;
        if (n == 15) {
            this.logger.log(10000000, 721623);
            this.btApp.getItemManager().disableProfilesForHmi(new int[]{4, 2});
        } else if (n == 14) {
            this.logger.log(10000000, 721624);
            this.btApp.getItemManager().disableProfilesForHmi(new int[]{2});
        } else if (n == 7) {
            this.logger.log(10000000, 721625);
            this.btApp.getItemManager().enableProfilesForHmi(new int[]{4, 2});
        } else if (n == 6) {
            this.logger.log(10000000, 721626);
            this.btApp.getItemManager().enableProfilesForHmi(new int[]{2});
        }
    }

    private void checkSimapHeadsetHandsetProfile(int n) {
        if (n == this.cachedState1) {
            this.logger.log(10000000, 721627);
            return;
        }
        this.cachedState1 = n;
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        if (n == 7) {
            this.logger.log(10000000, "[BluetoothServiceImpl#checkSimapHeadsetHandsetProfile] NAD available, phone switched on in HMI, HFP activated -> enable SIMAP, Headset in HMI.");
            this.btApp.getItemManager().enableProfilesForHmi(new int[]{4, 8});
        } else {
            this.logger.log(10000000, "[BluetoothServiceImpl#checkSimapHeadsetHandsetProfile] Either NAD is NOT available, phone NOT switched on or HFP NOT activated -> disable SIMAP, Headset in HMI.");
            this.btApp.getItemManager().disableProfilesForHmi(new int[]{4, 8});
        }
    }

    private void checkHfpOneProfile(int n) {
        if (n == this.cachedState2) {
            this.logger.log(10000000, 721627);
            return;
        }
        this.cachedState2 = n;
        if ((n & 6) >= 6) {
            this.logger.log(10000000, 721632);
            this.btApp.getItemManager().enableProfilesForHmi(new int[]{2});
        } else {
            this.logger.log(10000000, 721634);
            this.btApp.getItemManager().disableProfilesForHmi(new int[]{2});
        }
    }

    private void checkEnableDisablePhoneAccessoryMenuItemsInSearchMenu(int n) {
        if (n == this.cachedState3) {
            this.logger.log(10000000, 721627);
            return;
        }
        this.cachedState3 = n;
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        if (n == 7) {
            this.logger.log(10000000, 721636);
            settingsModelBank.btDisableSearchPhoneAccessoryChoice.setValue(0);
        } else {
            this.logger.log(10000000, 721637);
            settingsModelBank.btDisableSearchPhoneAccessoryChoice.setValue(1);
        }
    }

    private void checkEnableDisablePhoneMenuItemsInSearchMenu(int n, int n2) {
        if (n == this.cachedState5 && n2 == this.cachedState6) {
            this.logger.log(10000000, 721627);
            return;
        }
        this.cachedState5 = n;
        this.cachedState6 = n2;
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        int n3 = 0;
        if (n >= 6) {
            this.logger.log(10000000, 721638);
            n3 |= 1;
        } else {
            this.logger.log(10000000, 721639);
        }
        if (n2 == 8) {
            this.logger.log(10000000, 721640);
        } else {
            this.logger.log(10000000, 721641);
            n3 |= 2;
        }
        if (n3 == 3) {
            this.logger.log(10000000, 721642, (long)n3);
            settingsModelBank.btDisableSearchMobileChoice.setValue(0);
        } else {
            this.logger.log(10000000, 721643, (long)n3);
            settingsModelBank.btDisableSearchMobileChoice.setValue(1);
        }
    }
}

