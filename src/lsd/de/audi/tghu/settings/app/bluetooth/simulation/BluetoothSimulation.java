/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth.simulation;

import java.util.Timer;
import java.util.TimerTask;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.bluetooth.DSIBluetooth;
import org.dsi.ifc.bluetooth.DSIBluetoothListener;

public class BluetoothSimulation
implements DSIBluetooth {
    private DSIBluetoothListener listener;

    public BluetoothSimulation(DSIBluetoothListener dSIBluetoothListener) {
        this.listener = dSIBluetoothListener;
    }

    public void setAccessibleMode(int n) throws DSINonFatalException, DSIFatalException {
    }

    public void requestConnectService(String string, int n, String string2, String string3) throws DSINonFatalException, DSIFatalException {
    }

    public void abortConnectService(String string) throws DSINonFatalException, DSIFatalException {
    }

    public void requestDisconnectService(String string, int n) throws DSINonFatalException, DSIFatalException {
        Timer timer = new Timer();
        timer.schedule((TimerTask)new DisconnectServiceTask(), 50L);
    }

    public void requestGetServices(String string) throws DSINonFatalException, DSIFatalException {
    }

    public void abortGetServices() throws DSINonFatalException, DSIFatalException {
    }

    public void requestInquiry(int n, int n2, int n3) throws DSINonFatalException, DSIFatalException {
    }

    public void abortInquiry() throws DSINonFatalException, DSIFatalException {
    }

    public void requestPasskeyResponse(String string, String string2, int n, int n2) throws DSINonFatalException, DSIFatalException {
    }

    public void requestRemoveAuthentication(String string) throws DSINonFatalException, DSIFatalException {
    }

    public void setUserFriendlyName(String string) throws DSINonFatalException, DSIFatalException {
    }

    public void requestServiceResponse(String string, int n, String string2, String string3, int n2) throws DSINonFatalException, DSIFatalException {
    }

    public void abortServiceResponse(String string) throws DSINonFatalException, DSIFatalException {
    }

    public void requestSwitchBTState(int n) throws DSINonFatalException, DSIFatalException {
    }

    public String getServiceAdapterVersion() {
        return null;
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
    }

    public void setNotification(short s, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
    }

    public void clearNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
    }

    public void clearNotification(short s, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
    }

    public void clearNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
    }

    public String getName() {
        return null;
    }

    public void requestReconnectAbort(long l) throws DSINonFatalException, DSIFatalException {
    }

    public void requestReconnectContinue(long l) throws DSINonFatalException, DSIFatalException {
    }

    public void requestRestoreFactorySettings() throws DSINonFatalException, DSIFatalException {
    }

    public void requestAcceptIncomingServiceRequest(String string, int n, boolean bl) throws DSINonFatalException, DSIFatalException {
    }

    public void requestConnectService(String string, int n) throws DSINonFatalException, DSIFatalException {
    }

    public void requestReconnectAbort() throws DSINonFatalException, DSIFatalException {
    }

    public void requestReconnectContinue() throws DSINonFatalException, DSIFatalException {
    }

    public void requestSetCurrentSDPRecord(long l) throws DSINonFatalException, DSIFatalException {
        Timer timer = new Timer();
        timer.schedule((TimerTask)new SdpRecordTask(), 50L);
    }

    class SdpRecordTask
    extends TimerTask {
        public SdpRecordTask() {
        }

        public void run() {
            BluetoothSimulation.this.listener.responseSetCurrentSDPRecord(0);
        }
    }

    class DisconnectServiceTask
    extends TimerTask {
        public DisconnectServiceTask() {
        }

        public void run() {
            BluetoothSimulation.this.listener.responseDisconnectService("foo", 1, 0);
        }
    }
}

