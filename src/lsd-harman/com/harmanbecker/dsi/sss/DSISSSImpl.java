/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sss;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.sss.DSISSS;
import org.dsi.ifc.sss.DSISSSListener;

public class DSISSSImpl
extends DSIBaseImpl
implements DSISSS {
    public static final short COMPONENTTYPE = 19;

    public DSISSSImpl(DSIManager dSIManager) {
        super((short)19, 0, dSIManager);
    }

    public DSISSSImpl(DSIManager dSIManager, int n) {
        super((short)19, n, dSIManager);
    }

    public DSISSSImpl(DSIManager dSIManager, int n, int n2) {
        super((short)19, n, n2, dSIManager);
    }

    public void gcfCommand(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)19, this.getInstanceNumber(), (short)3, (short)1000, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setLanguage(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)19, this.getInstanceNumber(), (short)3, (short)1001, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "6.2G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSISSS.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSISSSListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSISSSListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

