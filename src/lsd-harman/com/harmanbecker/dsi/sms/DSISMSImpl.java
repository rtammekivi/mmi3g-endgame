/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sms;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.sms.DSISMS;
import org.dsi.ifc.sms.DSISMSListener;

public class DSISMSImpl
extends DSIBaseImpl
implements DSISMS {
    public static final short COMPONENTTYPE = 25;
    public static final short ET_SMSTORAGE = 3;
    public static final short ET_SMLISTENTRY = 5;
    public static final short ET_SMDATETIME = 6;
    public static final short ET_SMDATA = 7;
    public static final short ET_SMSSETTINGS = 8;
    public static final short ET_SMSTATUSREPORTDATA = 9;

    public DSISMSImpl(DSIManager dSIManager) {
        super((short)25, 0, dSIManager);
    }

    public DSISMSImpl(DSIManager dSIManager, int n) {
        super((short)25, n, dSIManager);
    }

    public DSISMSImpl(DSIManager dSIManager, int n, int n2) {
        super((short)25, n, n2, dSIManager);
    }

    public void readSMDetails(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)25, this.getInstanceNumber(), (short)3, (short)1000, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSMStatusRead(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)25, this.getInstanceNumber(), (short)3, (short)1001, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void sendTextSM(String string, String string2, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)25, this.getInstanceNumber(), (short)3, (short)1002, n2);
        dSIStream.addElement(string);
        dSIStream.addElement(string2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void storeTextSM(String string, String string2, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)25, this.getInstanceNumber(), (short)3, (short)1003, n2);
        dSIStream.addElement(string);
        dSIStream.addElement(string2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void deleteSM(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)25, this.getInstanceNumber(), (short)3, (short)1004, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void deleteAllSM(int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)25, this.getInstanceNumber(), (short)3, (short)1005, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setCenterNumber(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)25, this.getInstanceNumber(), (short)3, (short)1006, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setValidityPeriod(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)25, this.getInstanceNumber(), (short)3, (short)1007, n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setDeliveryReport(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)25, this.getInstanceNumber(), (short)3, (short)1008, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setStoreSMOnSend(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)25, this.getInstanceNumber(), (short)3, (short)1009, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void readStatusReportDetails(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)25, this.getInstanceNumber(), (short)3, (short)1010, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "4.1G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSISMS.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSISMSListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSISMSListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

