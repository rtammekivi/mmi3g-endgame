/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carservice;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carservice.DSICarService;
import org.dsi.ifc.carservice.DSICarServiceListener;

public class DSICarServiceImpl
extends DSIBaseImpl
implements DSICarService {
    public static final short COMPONENTTYPE = 50;
    public static final short ET_SSERVICEINFORMATION = 2;
    public static final short ET_SOILLEVELDATA = 3;
    public static final short ET_SCLAMPSIGNAL = 4;
    public static final short ET_SBRIGHTNESS = 5;
    public static final short ET_SMOTORDATA = 6;
    public static final short ET_SSERVICECAPABILITIES = 7;

    public DSICarServiceImpl(DSIManager dSIManager) {
        super((short)50, 0, dSIManager);
    }

    public DSICarServiceImpl(DSIManager dSIManager, int n) {
        super((short)50, n, dSIManager);
    }

    public DSICarServiceImpl(DSIManager dSIManager, int n, int n2) {
        super((short)50, n, n2, dSIManager);
    }

    public void setTMDisplayState(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)50, this.getInstanceNumber(), (short)3, (short)1000, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "3.2G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSICarService.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSICarServiceListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSICarServiceListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

