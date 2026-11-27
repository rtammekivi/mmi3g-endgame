/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.timtuner;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.timtuner.TIMTimerImpl;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.timtuner.DSITIMTuner;
import org.dsi.ifc.timtuner.DSITIMTunerListener;
import org.dsi.ifc.timtuner.TIMTimer;

public class DSITIMTunerImpl
extends DSIBaseImpl
implements DSITIMTuner {
    public static final short COMPONENTTYPE = 22;
    public static final short ET_TIMMESSAGE = 2;
    public static final short ET_TIMTIMER = 4;
    public static final short ET_TIMSTATUS = 6;
    public static final short ET_TIMMEMOUSAGE = 7;
    public static final short ET_TIMRECORDINGSETTINGS = 8;

    public DSITIMTunerImpl(DSIManager dSIManager) {
        super((short)22, 0, dSIManager);
    }

    public DSITIMTunerImpl(DSIManager dSIManager, int n) {
        super((short)22, n, dSIManager);
    }

    public DSITIMTunerImpl(DSIManager dSIManager, int n, int n2) {
        super((short)22, n, n2, dSIManager);
    }

    public void playback(int n, short s) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)22, this.getInstanceNumber(), (short)3, (short)1000, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setTimer(TIMTimer tIMTimer) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)22, this.getInstanceNumber(), (short)3, (short)1001, n);
        if (null == tIMTimer) {
            throw new DSINonFatalException("failed calling request - parameter 'timer' is null!");
        }
        TIMTimerImpl tIMTimerImpl = new TIMTimerImpl(tIMTimer);
        dSIStream.addElement(tIMTimerImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void reset(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)22, this.getInstanceNumber(), (short)3, (short)1002, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "2.3G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSITIMTuner.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSITIMTunerListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSITIMTunerListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

