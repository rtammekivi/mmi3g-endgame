/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sdarstuner;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.sdarstuner.DSISDARSTuner;
import org.dsi.ifc.sdarstuner.DSISDARSTunerListener;

public class DSISDARSTunerImpl
extends DSIBaseImpl
implements DSISDARSTuner {
    public static final short COMPONENTTYPE = 44;
    public static final short ET_STATIONINFO = 1;
    public static final short ET_CATEGORYINFO = 3;
    public static final short ET_RADIOTEXT = 5;
    public static final short ET_SERVICESTATUS = 6;
    public static final short ET_SERVICESTATUS2 = 7;
    public static final short ET_SERVICESTATUS3 = 8;
    public static final short ET_SIGNALQUALITY = 9;

    public DSISDARSTunerImpl(DSIManager dSIManager) {
        super((short)44, 0, dSIManager);
    }

    public DSISDARSTunerImpl(DSIManager dSIManager, int n) {
        super((short)44, n, dSIManager);
    }

    public DSISDARSTunerImpl(DSIManager dSIManager, int n, int n2) {
        super((short)44, n, n2, dSIManager);
    }

    public void selectStation(int n, short s) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)44, this.getInstanceNumber(), (short)3, (short)1000, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void reset(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)44, this.getInstanceNumber(), (short)3, (short)1001, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "2.2G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSISDARSTuner.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSISDARSTunerListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSISDARSTunerListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

