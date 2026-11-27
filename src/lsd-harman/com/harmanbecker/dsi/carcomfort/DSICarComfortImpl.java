/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carcomfort;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.carcomfort.DoorLockingComfortImpl;
import com.harmanbecker.dsi.carcomfort.DoorLockingFunctionalityImpl;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carcomfort.DSICarComfort;
import org.dsi.ifc.carcomfort.DSICarComfortListener;
import org.dsi.ifc.carcomfort.DoorLockingComfort;
import org.dsi.ifc.carcomfort.DoorLockingFunctionality;

public class DSICarComfortImpl
extends DSIBaseImpl
implements DSICarComfort {
    public static final short COMPONENTTYPE = 31;
    public static final short ET_SEATMEMORYCAPABILITIES = 1;
    public static final short ET_SEATMEMORY = 2;
    public static final short ET_RDKTIREMASK = 3;
    public static final short ET_RDKCAPABILITIES = 4;
    public static final short ET_RDKCURRENTPRESSURES = 5;
    public static final short ET_RDKTARGETPRESSURES = 6;
    public static final short ET_RDKCURRENTTEMPERATURES = 7;
    public static final short ET_RDKSENSORSTATUS = 8;
    public static final short ET_RDKTIRESTATUS = 9;
    public static final short ET_DOORLOCKINGCAPABILITIES = 10;
    public static final short ET_DOORLOCKINGFUNCTIONALITY = 11;
    public static final short ET_DOORLOCKINGCOMFORT = 12;
    public static final short ET_WIPERCAPABILITIES = 13;

    public DSICarComfortImpl(DSIManager dSIManager) {
        super((short)31, 0, dSIManager);
    }

    public DSICarComfortImpl(DSIManager dSIManager, int n) {
        super((short)31, n, dSIManager);
    }

    public DSICarComfortImpl(DSIManager dSIManager, int n, int n2) {
        super((short)31, n, n2, dSIManager);
    }

    public void setSeatMemorySpecialPosition(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1000, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSeatMemoryCoDriverDisplacement(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1001, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSeatMemoryEasyEntryRearLeft(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1002, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSeatMemoryEasyEntryRearRight(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1003, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSeatMemoryRadioKeyMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1004, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSeatMemoryRadioKeyPos(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1005, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSeatMemoryRadioKeyAuto(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1006, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSeatMemoryFPIAuto(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1007, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setRDKStatus(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1008, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestRDKEducateSensors() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1009, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestRDKSavePressures() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1010, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setDoorLockingTheftWarning(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1011, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setDoorLockingMirrorProtection(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1012, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setDoorLockingHeckLock(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1013, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setDoorLockingAutoLock(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1014, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setDoorLockingFunctionality(DoorLockingFunctionality doorLockingFunctionality) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1015, n);
        if (null == doorLockingFunctionality) {
            throw new DSINonFatalException("failed calling request - parameter 'functionality' is null!");
        }
        DoorLockingFunctionalityImpl doorLockingFunctionalityImpl = new DoorLockingFunctionalityImpl(doorLockingFunctionality);
        dSIStream.addElement(doorLockingFunctionalityImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setDoorLockingHeckrollo(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1016, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setDoorLockingSunRoof(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1017, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setDoorLockingComfort(DoorLockingComfort doorLockingComfort) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1018, n);
        if (null == doorLockingComfort) {
            throw new DSINonFatalException("failed calling request - parameter 'comfort' is null!");
        }
        DoorLockingComfortImpl doorLockingComfortImpl = new DoorLockingComfortImpl(doorLockingComfort);
        dSIStream.addElement(doorLockingComfortImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setWiperServicePosition(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1019, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setWiperWinterPosition(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1020, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setWiperTearsWiping(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1021, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setWiperRearWiping(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1022, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setWiperRainSensor(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1023, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setWiperRainSensorConfig(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)31, this.getInstanceNumber(), (short)3, (short)1024, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "3.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSICarComfort.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSICarComfortListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSICarComfortListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

