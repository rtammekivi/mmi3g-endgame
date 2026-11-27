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
import org.dsi.ifc.tmc.DSITmcOnRoute;
import org.dsi.ifc.tmc.DSITmcOnRouteListener;

public class DSITmcOnRouteImpl
extends DSIBaseImpl
implements DSITmcOnRoute {
    public static final short COMPONENTTYPE = 27;

    public DSITmcOnRouteImpl(DSIManager dSIManager) {
        super((short)27, 0, dSIManager);
    }

    public DSITmcOnRouteImpl(DSIManager dSIManager, int n) {
        super((short)27, n, dSIManager);
    }

    public DSITmcOnRouteImpl(DSIManager dSIManager, int n, int n2) {
        super((short)27, n, n2, dSIManager);
    }

    public void getTmcMessage(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)27, this.getInstanceNumber(), (short)3, (short)1000, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "6.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSITmcOnRoute.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSITmcOnRouteListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSITmcOnRouteListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

