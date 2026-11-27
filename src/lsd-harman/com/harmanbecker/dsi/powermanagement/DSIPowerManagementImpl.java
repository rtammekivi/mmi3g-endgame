/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.powermanagement;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.powermanagement.DSIPowerManagement;
import org.dsi.ifc.powermanagement.DSIPowerManagementListener;

public class DSIPowerManagementImpl
extends DSIBaseImpl
implements DSIPowerManagement {
    public static final short COMPONENTTYPE = 9;

    public DSIPowerManagementImpl(DSIManager dSIManager) {
        super((short)9, 0, dSIManager);
    }

    public DSIPowerManagementImpl(DSIManager dSIManager, int n) {
        super((short)9, n, dSIManager);
    }

    public DSIPowerManagementImpl(DSIManager dSIManager, int n, int n2) {
        super((short)9, n, n2, dSIManager);
    }

    public void setHMIReady() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)9, this.getInstanceNumber(), (short)3, (short)1000, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void RebootSystem() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)9, this.getInstanceNumber(), (short)3, (short)1001, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void DisplayReady() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)9, this.getInstanceNumber(), (short)3, (short)1002, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "3.4G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIPowerManagement.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIPowerManagementListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIPowerManagementListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

