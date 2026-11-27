/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.startup;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.startup.DSIStartup;
import org.dsi.ifc.startup.DSIStartupListener;

public class DSIStartupImpl
extends DSIBaseImpl
implements DSIStartup {
    public static final short COMPONENTTYPE = 100;

    public DSIStartupImpl(DSIManager dSIManager) {
        super((short)100, 0, dSIManager);
    }

    public DSIStartupImpl(DSIManager dSIManager, int n) {
        super((short)100, n, dSIManager);
    }

    public DSIStartupImpl(DSIManager dSIManager, int n, int n2) {
        super((short)100, n, n2, dSIManager);
    }

    public void startDomain(int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)100, this.getInstanceNumber(), (short)3, (short)1000, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "1.2G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIStartup.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIStartupListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIStartupListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

