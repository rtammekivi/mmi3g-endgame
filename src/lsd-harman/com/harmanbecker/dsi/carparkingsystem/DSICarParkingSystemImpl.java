/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carparkingsystem;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carparkingsystem.DSICarParkingSystem;
import org.dsi.ifc.carparkingsystem.DSICarParkingSystemListener;

public class DSICarParkingSystemImpl
extends DSIBaseImpl
implements DSICarParkingSystem {
    public static final short COMPONENTTYPE = 32;
    public static final short ET_PARKINGSYSTEMCAPABILITIES = 1;
    public static final short ET_DISTANCEVALUESFRONT = 2;
    public static final short ET_DISTANCEVALUESREAR = 3;
    public static final short ET_RVCINFO = 4;

    public DSICarParkingSystemImpl(DSIManager dSIManager) {
        super((short)32, 0, dSIManager);
    }

    public DSICarParkingSystemImpl(DSIManager dSIManager, int n) {
        super((short)32, n, dSIManager);
    }

    public DSICarParkingSystemImpl(DSIManager dSIManager, int n, int n2) {
        super((short)32, n, n2, dSIManager);
    }

    public void setAPSDefaultParkingMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)32, this.getInstanceNumber(), (short)3, (short)1000, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setAPSMute(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)32, this.getInstanceNumber(), (short)3, (short)1001, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setAPSFrequenceFront(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)32, this.getInstanceNumber(), (short)3, (short)1002, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setAPSFrequenceRear(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)32, this.getInstanceNumber(), (short)3, (short)1003, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setAPSVolumeFront(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)32, this.getInstanceNumber(), (short)3, (short)1004, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setAPSVolumeRear(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)32, this.getInstanceNumber(), (short)3, (short)1005, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setRVCParkingMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)32, this.getInstanceNumber(), (short)3, (short)1006, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setHMIStateIsReady(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)32, this.getInstanceNumber(), (short)3, (short)1007, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void showPopup(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)32, this.getInstanceNumber(), (short)3, (short)1008, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void queuePopup(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)32, this.getInstanceNumber(), (short)3, (short)1009, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void cancelPopupNew(int n, boolean bl) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)32, this.getInstanceNumber(), (short)3, (short)1010, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void showPopupSvc(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)32, this.getInstanceNumber(), (short)3, (short)1011, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void queuePopupSvc(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)32, this.getInstanceNumber(), (short)3, (short)1012, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void cancelPopupNewSvc(int n, boolean bl) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)32, this.getInstanceNumber(), (short)3, (short)1013, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "2.4G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSICarParkingSystem.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSICarParkingSystemListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSICarParkingSystemListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

