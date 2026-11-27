/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.common;

import de.audi.atip.interapp.BluetoothService;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.phone.app.TelephoneListener;

public class PhoneBTGateway {
    private static PhoneBTGateway instance = null;
    private LogChannel log;
    private BluetoothService btService;
    private static final String[] dummyBTHSDevices = new String[]{"BTHS 2", "BTHS 1"};
    private boolean useDummyBTHSDevices = false;

    public static PhoneBTGateway getInstance(LogChannel logChannel) {
        if (instance == null) {
            instance = new PhoneBTGateway(logChannel);
        }
        return instance;
    }

    public static PhoneBTGateway getInstance() {
        return instance;
    }

    private PhoneBTGateway(LogChannel logChannel) {
        this.log = logChannel;
    }

    public void stop() {
        instance = null;
    }

    public String[] getBTHSDevices() {
        if (this.useDummyBTHSDevices) {
            this.log.log(10000, 198114);
            return dummyBTHSDevices;
        }
        if (this.btService == null) {
            this.log.log(10000, 198115);
            return null;
        }
        return this.btService.getBthsDevices();
    }

    public void searchForMobiles() {
        if (this.btService == null) {
            this.log.log(10000, 198116);
        } else {
            this.log.log(10000000, 198117);
            this.btService.searchForMobiles();
        }
    }

    public void activateBluetooth() {
        if (this.btService == null) {
            this.log.log(10000, 198118);
        } else {
            this.log.log(10000000, 198119);
            this.btService.activateBluetooth();
        }
    }

    public void abortReconnect() {
        if (this.btService == null) {
            this.log.log(10000, 198120);
        } else {
            this.log.log(10000000, 198121);
            this.btService.abortReconnect();
        }
    }

    public void updateTelMode(int n) {
        if (this.btService == null) {
            this.log.log(10000, 198122);
            return;
        }
        this.log.log(10000000, 198123, (long)n);
        this.btService.updateTelMode(n);
    }

    public void updateNADState(int n) {
        if (this.btService == null) {
            this.log.log(10000, 198124);
            return;
        }
        this.log.log(10000000, 198125, (long)n);
        switch (n) {
            case 0: {
                this.log.log(10000000, 198126);
                if (System.getProperty("deactivateProfileHandling") != null) {
                    this.log.log(10000000, 198127);
                    this.btService.setNADAvailable(true);
                    break;
                }
                this.btService.setNADAvailable(false);
                break;
            }
            default: {
                this.log.log(10000000, 198128);
                this.btService.setNADAvailable(true);
            }
        }
    }

    public void updateActivationState(int n) {
        if (this.btService == null) {
            this.log.log(10000, 198129);
            return;
        }
        this.log.log(10000000, 198130, (long)n);
        switch (n) {
            case 5: {
                this.log.log(10000000, 198131);
                this.btService.setTelSwitchedOn(true);
                break;
            }
            case 1: {
                this.log.log(10000000, 198131);
                this.btService.setTelSwitchedOn(true);
                break;
            }
            case 7: {
                this.log.log(10000000, 198131);
                this.btService.setTelSwitchedOn(true);
                break;
            }
            case 9: {
                this.log.log(10000000, 198131);
                this.btService.setTelSwitchedOn(true);
                break;
            }
            case 0: {
                this.log.log(10000000, 198132);
                break;
            }
            default: {
                this.log.log(10000000, 198133);
                if (System.getProperty("deactivateProfileHandling") != null) {
                    this.log.log(10000000, 198127);
                    this.btService.setTelSwitchedOn(true);
                    break;
                }
                this.btService.setTelSwitchedOn(false);
            }
        }
    }

    public void updateCallStateIdle(boolean bl) {
        if (this.btService == null) {
            this.log.log(10000, 198134);
            return;
        }
        this.log.log(10000000, 198135, (Object)(bl ? "" : " NOT"));
        this.btService.setCallStateIdle(bl);
    }

    public void setBTService(BluetoothService bluetoothService) {
        if (bluetoothService != null) {
            this.btService = bluetoothService;
        }
        this.log.log(10000000, 198136, (Object)this.btService);
        this.updateTelMode(TelephoneListener.getInstance().getTelMode());
        this.updateActivationState(TelephoneListener.getInstance().getActivationState());
        this.updateNADState(TelephoneListener.getInstance().getNADState());
    }

    public void unsetBTService() {
        this.btService = null;
    }

    public void setUseDummyBTHSDevices(boolean bl) {
        this.log.log(10000000, 198137, (Object)(bl ? "dummy" : "real"));
        this.useDummyBTHSDevices = bl;
    }
}

