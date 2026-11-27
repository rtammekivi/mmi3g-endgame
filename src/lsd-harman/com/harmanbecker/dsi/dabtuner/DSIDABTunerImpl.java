/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.dabtuner;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.dabtuner.DSIDABTuner;
import org.dsi.ifc.dabtuner.DSIDABTunerListener;

public class DSIDABTunerImpl
extends DSIBaseImpl
implements DSIDABTuner {
    public static final short COMPONENTTYPE = 43;
    public static final short ET_ENSEMBLEINFO = 1;
    public static final short ET_SERVICEINFO = 2;
    public static final short ET_COMPONENTINFO = 3;
    public static final short ET_DATASERVICEINFO = 4;
    public static final short ET_FREQUENCYINFO = 5;
    public static final short ET_RADIOTEXT = 12;
    public static final short ET_AUDIOSTATUS = 13;

    public DSIDABTunerImpl(DSIManager dSIManager) {
        super((short)43, 0, dSIManager);
    }

    public DSIDABTunerImpl(DSIManager dSIManager, int n) {
        super((short)43, n, dSIManager);
    }

    public DSIDABTunerImpl(DSIManager dSIManager, int n, int n2) {
        super((short)43, n, n2, dSIManager);
    }

    public void selectService(int n, long l, int n2, short s, int n3, short s2) throws DSINonFatalException, DSIFatalException {
        int n4 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)43, this.getInstanceNumber(), (short)3, (short)1000, n4);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        dSIStream.addElement(n2);
        dSIStream.addElement(s);
        dSIStream.addElement(n3);
        dSIStream.addElement(s2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void seekService(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)43, this.getInstanceNumber(), (short)3, (short)1001, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void tuneEnsemble(int n, int n2, short s, long l, String string) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)43, this.getInstanceNumber(), (short)3, (short)1002, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(s);
        dSIStream.addElement(l);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void selectDataService(int n, short s, long l, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)43, this.getInstanceNumber(), (short)3, (short)1003, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(s);
        dSIStream.addElement(l);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void abortAnnouncement(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)43, this.getInstanceNumber(), (short)3, (short)1004, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchDRC(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)43, this.getInstanceNumber(), (short)3, (short)1005, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchLinking(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)43, this.getInstanceNumber(), (short)3, (short)1006, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchLinkingDeviceUsage(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)43, this.getInstanceNumber(), (short)3, (short)1007, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchFrequencyTable(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)43, this.getInstanceNumber(), (short)3, (short)1008, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchAnnouncementFilter(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)43, this.getInstanceNumber(), (short)3, (short)1009, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void reset(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)43, this.getInstanceNumber(), (short)3, (short)1010, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "5.3G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIDABTuner.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIDABTunerListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIDABTunerListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

