/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.datadisplay;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.datadisplay.DSIDataDisplay;
import org.dsi.ifc.datadisplay.DSIDataDisplayListener;

public class DSIDataDisplayImpl
extends DSIBaseImpl
implements DSIDataDisplay {
    public static final short COMPONENTTYPE = 20;
    public static final short ET_CVERSION = 2;
    public static final short ET_CFRAMESTATUS = 4;

    public DSIDataDisplayImpl(DSIManager dSIManager) {
        super((short)20, 0, dSIManager);
    }

    public DSIDataDisplayImpl(DSIManager dSIManager, int n) {
        super((short)20, n, dSIManager);
    }

    public DSIDataDisplayImpl(DSIManager dSIManager, int n, int n2) {
        super((short)20, n, n2, dSIManager);
    }

    public void showFrame(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)20, this.getInstanceNumber(), (short)3, (short)1000, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void hideFrame(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)20, this.getInstanceNumber(), (short)3, (short)1001, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setStyle(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)20, this.getInstanceNumber(), (short)3, (short)1002, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setManeuver(short[] sArray) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)20, this.getInstanceNumber(), (short)3, (short)1003, n);
        if (null == sArray) {
            sArray = new short[]{};
        }
        dSIStream.addElement(sArray);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setDistanceBar(byte by) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)20, this.getInstanceNumber(), (short)3, (short)1004, n);
        dSIStream.addElement(by);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setStreetName(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)20, this.getInstanceNumber(), (short)3, (short)1005, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setDistanceToManeuver(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)20, this.getInstanceNumber(), (short)3, (short)1006, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setEstimatedTimeOfArrive(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)20, this.getInstanceNumber(), (short)3, (short)1007, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setDistanceToDestination(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)20, this.getInstanceNumber(), (short)3, (short)1008, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setStateLine(String string, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)20, this.getInstanceNumber(), (short)3, (short)1009, n2);
        dSIStream.addElement(string);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setTitleLine(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)20, this.getInstanceNumber(), (short)3, (short)1010, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setTextInList(String string, int n, boolean bl) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)20, this.getInstanceNumber(), (short)3, (short)1011, n2);
        dSIStream.addElement(string);
        dSIStream.addElement(n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setCursor(int n, boolean bl, boolean bl2, boolean bl3) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)20, this.getInstanceNumber(), (short)3, (short)1012, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(bl);
        dSIStream.addElement(bl2);
        dSIStream.addElement(bl3);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setPhoneFieldStrength(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)20, this.getInstanceNumber(), (short)3, (short)1013, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "5.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIDataDisplay.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIDataDisplayListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIDataDisplayListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

