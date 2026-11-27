/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.vcardexchange;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.vcardexchange.DSIVCardExchange;
import org.dsi.ifc.vcardexchange.DSIVCardExchangeListener;

public class DSIVCardExchangeImpl
extends DSIBaseImpl
implements DSIVCardExchange {
    public static final short COMPONENTTYPE = 54;

    public DSIVCardExchangeImpl(DSIManager dSIManager) {
        super((short)54, 0, dSIManager);
    }

    public DSIVCardExchangeImpl(DSIManager dSIManager, int n) {
        super((short)54, n, dSIManager);
    }

    public DSIVCardExchangeImpl(DSIManager dSIManager, int n, int n2) {
        super((short)54, n, n2, dSIManager);
    }

    public void startView(int n, long l) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)54, this.getInstanceNumber(), (short)3, (short)1000, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void viewWindow(long l, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)54, this.getInstanceNumber(), (short)3, (short)1001, n2);
        dSIStream.addElement(l);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void startSpeller(int n, long l) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)54, this.getInstanceNumber(), (short)3, (short)1002, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void spellerAddChars(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)54, this.getInstanceNumber(), (short)3, (short)1003, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void spellerRemoveChar() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)54, this.getInstanceNumber(), (short)3, (short)1004, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void importVCard(int n, int n2, long[] lArray) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)54, this.getInstanceNumber(), (short)3, (short)1005, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        if (null == lArray) {
            lArray = new long[]{};
        }
        dSIStream.addElement(lArray);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void abortImport() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)54, this.getInstanceNumber(), (short)3, (short)1006, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void exportVCard(int n, String string, int n2, int n3, long[] lArray) throws DSINonFatalException, DSIFatalException {
        int n4 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)54, this.getInstanceNumber(), (short)3, (short)1007, n4);
        dSIStream.addElement(n);
        dSIStream.addElement(string);
        dSIStream.addElement(n2);
        dSIStream.addElement(n3);
        if (null == lArray) {
            lArray = new long[]{};
        }
        dSIStream.addElement(lArray);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void abortExport() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)54, this.getInstanceNumber(), (short)3, (short)1008, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSortOrder(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)54, this.getInstanceNumber(), (short)3, (short)1009, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "5.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIVCardExchange.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIVCardExchangeListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIVCardExchangeListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

