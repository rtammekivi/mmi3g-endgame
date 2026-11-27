/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.bluetooth;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.bluetooth.DSIBluetooth;
import org.dsi.ifc.bluetooth.DSIBluetoothListener;

public class DSIBluetoothImpl
extends DSIBaseImpl
implements DSIBluetooth {
    public static final short COMPONENTTYPE = 18;
    public static final short ET_DISCOVEREDDEVICE = 3;
    public static final short ET_TRANSLATEELEMENT = 5;
    public static final short ET_TRUSTEDDEVICE = 7;
    public static final short ET_PASSKEYSTATESTRUCT = 8;
    public static final short ET_SERVICEREQUESTSTATESTRUCT = 9;
    public static final short ET_REQUESTINCOMINGSERVICE = 10;
    public static final short ET_MASTERROLEREQUESTSTRUCT = 12;

    public DSIBluetoothImpl(DSIManager dSIManager) {
        super((short)18, 0, dSIManager);
    }

    public DSIBluetoothImpl(DSIManager dSIManager, int n) {
        super((short)18, n, dSIManager);
    }

    public DSIBluetoothImpl(DSIManager dSIManager, int n, int n2) {
        super((short)18, n, n2, dSIManager);
    }

    public void setAccessibleMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)18, this.getInstanceNumber(), (short)3, (short)1000, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestConnectService(String string, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)18, this.getInstanceNumber(), (short)3, (short)1001, n2);
        dSIStream.addElement(string);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void abortConnectService(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)18, this.getInstanceNumber(), (short)3, (short)1002, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestDisconnectService(String string, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)18, this.getInstanceNumber(), (short)3, (short)1003, n2);
        dSIStream.addElement(string);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestGetServices(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)18, this.getInstanceNumber(), (short)3, (short)1004, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestInquiry(int n, int n2, int n3) throws DSINonFatalException, DSIFatalException {
        int n4 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)18, this.getInstanceNumber(), (short)3, (short)1005, n4);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(n3);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void abortInquiry() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)18, this.getInstanceNumber(), (short)3, (short)1006, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestPasskeyResponse(String string, String string2, int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)18, this.getInstanceNumber(), (short)3, (short)1007, n3);
        dSIStream.addElement(string);
        dSIStream.addElement(string2);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestRemoveAuthentication(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)18, this.getInstanceNumber(), (short)3, (short)1008, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setUserFriendlyName(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)18, this.getInstanceNumber(), (short)3, (short)1009, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestSwitchBTState(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)18, this.getInstanceNumber(), (short)3, (short)1010, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestReconnectAbort() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)18, this.getInstanceNumber(), (short)3, (short)1011, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestReconnectContinue() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)18, this.getInstanceNumber(), (short)3, (short)1012, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestRestoreFactorySettings() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)18, this.getInstanceNumber(), (short)3, (short)1013, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestAcceptIncomingServiceRequest(String string, int n, boolean bl) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)18, this.getInstanceNumber(), (short)3, (short)1014, n2);
        dSIStream.addElement(string);
        dSIStream.addElement(n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestSetCurrentSDPRecord(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)18, this.getInstanceNumber(), (short)3, (short)1015, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "4.3G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIBluetooth.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIBluetoothListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIBluetoothListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

