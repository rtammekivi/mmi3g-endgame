/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.amfmtuner;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.amfmtuner.DSIAMFMTuner;
import org.dsi.ifc.amfmtuner.DSIAMFMTunerListener;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;

public class DSIAMFMTunerImpl
extends DSIBaseImpl
implements DSIAMFMTuner {
    public static final short COMPONENTTYPE = 3;
    public static final short ET_STATION = 2;
    public static final short ET_RADIOTEXT = 6;
    public static final short ET_WAVEBANDINFO = 7;
    public static final short ET_ADDITIONALSTATIONINFO = 9;
    public static final short ET_HDPSDINFO = 10;

    public DSIAMFMTunerImpl(DSIManager dSIManager) {
        super((short)3, 0, dSIManager);
    }

    public DSIAMFMTunerImpl(DSIManager dSIManager, int n) {
        super((short)3, n, dSIManager);
    }

    public DSIAMFMTunerImpl(DSIManager dSIManager, int n, int n2) {
        super((short)3, n, n2, dSIManager);
    }

    public void tuneWaveband(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)3, this.getInstanceNumber(), (short)3, (short)1000, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void tuneFrequencySteps(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)3, this.getInstanceNumber(), (short)3, (short)1001, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void selectStation(long l, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)3, this.getInstanceNumber(), (short)3, (short)1002, n2);
        dSIStream.addElement(l);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void seekStation(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)3, this.getInstanceNumber(), (short)3, (short)1003, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void autostore(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)3, this.getInstanceNumber(), (short)3, (short)1004, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchAF(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)3, this.getInstanceNumber(), (short)3, (short)1005, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchREG(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)3, this.getInstanceNumber(), (short)3, (short)1006, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchLinkingDeviceUsage(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)3, this.getInstanceNumber(), (short)3, (short)1007, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void reset(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)3, this.getInstanceNumber(), (short)3, (short)1008, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void selectStationHD(long l, int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)3, this.getInstanceNumber(), (short)3, (short)1009, n3);
        dSIStream.addElement(l);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setModeHD(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)3, this.getInstanceNumber(), (short)3, (short)1010, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "8.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIAMFMTuner.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIAMFMTunerListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIAMFMTunerListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

