/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.calllists;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.calllists.DSICallLists;
import org.dsi.ifc.calllists.DSICallListsListener;

public class DSICallListsImpl
extends DSIBaseImpl
implements DSICallLists {
    public static final short COMPONENTTYPE = 36;
    public static final short ET_LISTENTRY = 2;

    public DSICallListsImpl(DSIManager dSIManager) {
        super((short)36, 0, dSIManager);
    }

    public DSICallListsImpl(DSIManager dSIManager, int n) {
        super((short)36, n, dSIManager);
    }

    public DSICallListsImpl(DSIManager dSIManager, int n, int n2) {
        super((short)36, n, n2, dSIManager);
    }

    public void resetMissedCallIndicator() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)36, this.getInstanceNumber(), (short)3, (short)1000, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void deleteAll(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)36, this.getInstanceNumber(), (short)3, (short)1001, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void deleteEntry(int n, long l) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)36, this.getInstanceNumber(), (short)3, (short)1002, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void revertCallstacks(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)36, this.getInstanceNumber(), (short)3, (short)1003, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "3.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSICallLists.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSICallListsListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSICallListsListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

