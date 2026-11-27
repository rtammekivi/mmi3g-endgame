/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.tts;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.tts.DSITTS;
import org.dsi.ifc.tts.DSITTSListener;

public class DSITTSImpl
extends DSIBaseImpl
implements DSITTS {
    public static final short COMPONENTTYPE = 26;
    public static final short ET_TTSINFO = 3;

    public DSITTSImpl(DSIManager dSIManager) {
        super((short)26, 0, dSIManager);
    }

    public DSITTSImpl(DSIManager dSIManager, int n) {
        super((short)26, n, dSIManager);
    }

    public DSITTSImpl(DSIManager dSIManager, int n, int n2) {
        super((short)26, n, n2, dSIManager);
    }

    public void setRole(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)26, this.getInstanceNumber(), (short)3, (short)1000, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestAudioTrigger(short s, int n, int n2, String string, short s2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)26, this.getInstanceNumber(), (short)3, (short)1001, n3);
        dSIStream.addElement(s);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(string);
        dSIStream.addElement(s2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setLanguage(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)26, this.getInstanceNumber(), (short)3, (short)1002, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setVoice(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)26, this.getInstanceNumber(), (short)3, (short)1003, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setVolume(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)26, this.getInstanceNumber(), (short)3, (short)1004, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSpeed(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)26, this.getInstanceNumber(), (short)3, (short)1005, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setPitch(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)26, this.getInstanceNumber(), (short)3, (short)1006, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "4.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSITTS.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSITTSListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSITTSListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

