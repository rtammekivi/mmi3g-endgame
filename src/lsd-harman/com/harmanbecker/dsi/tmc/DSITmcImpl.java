/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.tmc;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.tmc.DSITmc;
import org.dsi.ifc.tmc.DSITmcListener;

public class DSITmcImpl
extends DSIBaseImpl
implements DSITmc {
    public static final short COMPONENTTYPE = 45;
    public static final short ET_TMCMESSAGEEXT = 1;

    public DSITmcImpl(DSIManager dSIManager) {
        super((short)45, 0, dSIManager);
    }

    public DSITmcImpl(DSIManager dSIManager, int n) {
        super((short)45, n, dSIManager);
    }

    public DSITmcImpl(DSIManager dSIManager, int n, int n2) {
        super((short)45, n, n2, dSIManager);
    }

    public void setTmcWindowOne(long l, int n, int[] nArray) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)45, this.getInstanceNumber(), (short)3, (short)1000, n2);
        dSIStream.addElement(l);
        dSIStream.addElement(n);
        if (null == nArray) {
            nArray = new int[]{};
        }
        dSIStream.addElement(nArray);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setTmcWindowTwo(long l, int n, int[] nArray) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)45, this.getInstanceNumber(), (short)3, (short)1001, n2);
        dSIStream.addElement(l);
        dSIStream.addElement(n);
        if (null == nArray) {
            nArray = new int[]{};
        }
        dSIStream.addElement(nArray);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setTmcWindowThree(long l, int n, int[] nArray) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)45, this.getInstanceNumber(), (short)3, (short)1002, n2);
        dSIStream.addElement(l);
        dSIStream.addElement(n);
        if (null == nArray) {
            nArray = new int[]{};
        }
        dSIStream.addElement(nArray);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void phonemesForTmcMsg(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)45, this.getInstanceNumber(), (short)3, (short)1003, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "9.2G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSITmc.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSITmcListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSITmcListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

