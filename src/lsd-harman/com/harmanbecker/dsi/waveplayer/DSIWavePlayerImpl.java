/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.waveplayer;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.waveplayer.DSIWavePlayer;
import org.dsi.ifc.waveplayer.DSIWavePlayerListener;

public class DSIWavePlayerImpl
extends DSIBaseImpl
implements DSIWavePlayer {
    public static final short COMPONENTTYPE = 21;

    public DSIWavePlayerImpl(DSIManager dSIManager) {
        super((short)21, 0, dSIManager);
    }

    public DSIWavePlayerImpl(DSIManager dSIManager, int n) {
        super((short)21, n, dSIManager);
    }

    public DSIWavePlayerImpl(DSIManager dSIManager, int n, int n2) {
        super((short)21, n, n2, dSIManager);
    }

    public void setPlayTone(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)21, this.getInstanceNumber(), (short)3, (short)1000, n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void audioTrigger(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)21, this.getInstanceNumber(), (short)3, (short)1001, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void audioTriggerDefaultTone(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)21, this.getInstanceNumber(), (short)3, (short)1002, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "5.2G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIWavePlayer.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIWavePlayerListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIWavePlayerListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

