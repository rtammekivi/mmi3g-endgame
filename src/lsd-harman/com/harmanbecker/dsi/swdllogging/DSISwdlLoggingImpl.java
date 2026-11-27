/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.swdllogging;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.swdllogging.DSISwdlLogging;
import org.dsi.ifc.swdllogging.DSISwdlLoggingListener;

public class DSISwdlLoggingImpl
extends DSIBaseImpl
implements DSISwdlLogging {
    public static final short COMPONENTTYPE = 47;

    public DSISwdlLoggingImpl(DSIManager dSIManager) {
        super((short)47, 0, dSIManager);
    }

    public DSISwdlLoggingImpl(DSIManager dSIManager, int n) {
        super((short)47, n, dSIManager);
    }

    public DSISwdlLoggingImpl(DSIManager dSIManager, int n, int n2) {
        super((short)47, n, n2, dSIManager);
    }

    public void getHistory() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)47, this.getInstanceNumber(), (short)3, (short)1000, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setUpdate(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)47, this.getInstanceNumber(), (short)3, (short)1001, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void selectSubUpdate(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)47, this.getInstanceNumber(), (short)3, (short)1002, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getGeneralInformation() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)47, this.getInstanceNumber(), (short)3, (short)1003, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getUnusualEvents() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)47, this.getInstanceNumber(), (short)3, (short)1004, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getUnusualEvent(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)47, this.getInstanceNumber(), (short)3, (short)1005, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "1.1G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSISwdlLogging.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSISwdlLoggingListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSISwdlLoggingListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            // empty if block
        }
        return null;
    }
}

