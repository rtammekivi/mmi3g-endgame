/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import java.util.EmptyStackException;
import java.util.Stack;

public class BluetoothStatusLineManager {
    static final int NONE = 0;
    static final int BLUETOOTH_ON = 1;
    static final int DISCOVERABILITY_ON = 2;
    static final int BTHS_CONNECTION = 3;
    static final int SIMAP_CONNECTION = 4;
    static final int HFP_CONNECTION = 5;
    static final int ANY_CONNECTION = 6;
    private LogChannel logCh;
    private BluetoothApplication btApp;
    private Stack activeConnectionStack;
    private Stack activeBtDiscoverabilityStack;

    public BluetoothStatusLineManager(LogChannel logChannel, BluetoothApplication bluetoothApplication) {
        this.logCh = logChannel;
        this.btApp = bluetoothApplication;
        this.activeConnectionStack = new Stack();
        this.activeBtDiscoverabilityStack = new Stack();
    }

    public void phoneModeChanged() {
        this.logCh.log(10000000, 721437);
        State state = new State(3);
        if (this.btApp.isSimInBths()) {
            this.logCh.log(10000000, 721438);
            if (this.btApp.getDeviceAddressProfileMap().isConnected(16)) {
                this.logCh.log(10000000, 721439);
                if (!this.activeConnectionStack.contains(state)) {
                    this.logCh.log(10000000, 721440);
                    this.activeConnectionStack.push(state);
                } else {
                    this.logCh.log(10000000, 721441);
                }
            } else {
                this.logCh.log(10000000, 721442);
                this.activeConnectionStack.remove(state);
            }
        } else {
            this.logCh.log(10000000, 721443);
            this.activeConnectionStack.remove(state);
        }
        this.connectionStateChanged();
    }

    public void connectionStateChanged() {
        this.logCh.log(10000000, 721444);
        int[] nArray = new int[]{16, 4, 2};
        boolean bl;
        for (int i = 0; i < nArray.length; ++i) {
            if (nArray[i] == -1) {
                this.logCh.log(10000000, 721445);
                bl = this.btApp.getDeviceAddressProfileMap().isAnyConnectedButNoHandset();
            } else if (nArray[i] == 16) {
                this.logCh.log(10000000, 721446);
                bl = this.btApp.getDeviceAddressProfileMap().isConnected(16) && this.btApp.isSimInBths();
            } else {
                this.logCh.log(10000000, 721447, (long)nArray[i]);
                bl = this.btApp.getDeviceAddressProfileMap().isConnected(nArray[i]);
            }
            State state = null;
            switch (nArray[i]) {
                case 16: {
                    state = new State(3);
                    break;
                }
                case 4: {
                    state = new State(4);
                    break;
                }
                case 2: {
                    state = new State(5);
                    break;
                }
                case -1: {
                    state = new State(6);
                    break;
                }
                default:
            }
            if (bl) {
                this.logCh.log(10000000, 721448, (long)nArray[i]);
                if (!this.activeConnectionStack.contains(state)) {
                    this.activeConnectionStack.push(state);
                    this.logCh.log(10000000, 721449);
                    break;
                }
                this.logCh.log(10000000, 721450);
                break;
            }
            this.logCh.log(10000000, 721451, (long)nArray[i]);
            this.activeConnectionStack.remove(state);
        }
        this.setStatusLineIcon();
    }

    public void bluetoothStateChanged(int n) {
        this.logCh.log(10000000, 721452, (long)n);
        State state = new State(1);
        if (n == 0) {
            this.logCh.log(10000000, 721453);
            this.activeBtDiscoverabilityStack.push(state);
        } else {
            this.logCh.log(10000000, 721454);
            this.activeBtDiscoverabilityStack.remove(state);
        }
        this.setStatusLineIcon();
    }

    public void discoverabilityChanged(int n) {
        this.logCh.log(10000000, 721455);
        State state = new State(2);
        if (n == 4 || n == 5) {
            if (!this.activeBtDiscoverabilityStack.contains(state)) {
                this.logCh.log(10000000, 721456);
                this.activeBtDiscoverabilityStack.push(state);
            } else {
                this.logCh.log(10000000, 721457);
            }
        } else {
            this.logCh.log(10000000, 721458);
            this.activeBtDiscoverabilityStack.remove(state);
        }
        this.setStatusLineIcon();
    }

    private void setStatusLineIcon() {
        if (SysConst.getSysConst(43) == 0) {
            this.logCh.log(10000000, 721459);
            return;
        }
        this.logCh.log(10000000, 721460, (Object)this.activeConnectionStack);
        this.logCh.log(10000000, 721461, (Object)this.activeBtDiscoverabilityStack);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        try {
            State state = (State)this.activeConnectionStack.peek();
            this.logCh.log(10000000, 721462, (long)state.getState());
            settingsModelBank.btStatusLineChoice.setValue(state.getState());
        }
        catch (EmptyStackException emptyStackException) {
            try {
                this.logCh.log(10000000, 721463);
                State state = (State)this.activeBtDiscoverabilityStack.peek();
                if (state.getState() == 1 && this.activeBtDiscoverabilityStack.contains(new State(2))) {
                    this.logCh.log(10000000, 721464);
                    settingsModelBank.btStatusLineChoice.setValue(2);
                } else {
                    this.logCh.log(10000000, 721465, (long)state.getState());
                    settingsModelBank.btStatusLineChoice.setValue(state.getState());
                }
            }
            catch (EmptyStackException emptyStackException2) {
                this.logCh.log(10000000, 721466);
                settingsModelBank.btStatusLineChoice.setValue(0);
            }
        }
    }

    public int getStatusLineIcon() {
        try {
            return ((State)this.activeConnectionStack.peek()).getState();
        }
        catch (EmptyStackException emptyStackException) {
            try {
                return ((State)this.activeBtDiscoverabilityStack.peek()).getState();
            }
            catch (EmptyStackException emptyStackException2) {
                return 0;
            }
        }
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer(100);
        stringBuffer.append("connection stack: ");
        stringBuffer.append(this.activeConnectionStack.toString());
        stringBuffer.append(", bt/discoverability stack: ");
        stringBuffer.append(this.activeBtDiscoverabilityStack.toString());
        return stringBuffer.toString();
    }

    private static class State {
        private int state;

        State(int n) {
            this.state = n;
        }

        int getState() {
            return this.state;
        }

        public boolean equals(Object object) {
            State state = (State)object;
            if (this.state == state.getState()) {
                return true;
            }
            return false;
        }

        public String toString() {
            return "State: " + this.state;
        }
    }
}

