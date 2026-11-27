/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mostinfo;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.mostinfo.DSIMOSTInfo;
import org.dsi.ifc.mostinfo.DSIMOSTInfoListener;

public class DSIMOSTInfoImpl
extends DSIBaseImpl
implements DSIMOSTInfo {
    public static final short COMPONENTTYPE = 58;
    public static final short ET_DEVICEINFODATA = 1;

    public DSIMOSTInfoImpl(DSIManager dSIManager) {
        super((short)58, 0, dSIManager);
    }

    public DSIMOSTInfoImpl(DSIManager dSIManager, int n) {
        super((short)58, n, dSIManager);
    }

    public DSIMOSTInfoImpl(DSIManager dSIManager, int n, int n2) {
        super((short)58, n, n2, dSIManager);
    }

    public void deviceInfo(short s, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)58, this.getInstanceNumber(), (short)3, (short)1000, n2);
        dSIStream.addElement(s);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void fBlockList(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)58, this.getInstanceNumber(), (short)3, (short)1001, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void groupAddress(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)58, this.getInstanceNumber(), (short)3, (short)1002, n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "3.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIMOSTInfo.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIMOSTInfoListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIMOSTInfoListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

