/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.swdlprogress;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.swdlprogress.DSISwdlProgress;
import org.dsi.ifc.swdlprogress.DSISwdlProgressListener;

public class DSISwdlProgressImpl
extends DSIBaseImpl
implements DSISwdlProgress {
    public static final short COMPONENTTYPE = 48;
    public static final short ET_GENERALPROGRESS = 3;
    public static final short ET_DEVICEOVERVIEWPROGRESS = 4;

    public DSISwdlProgressImpl(DSIManager dSIManager) {
        super((short)48, 0, dSIManager);
    }

    public DSISwdlProgressImpl(DSIManager dSIManager, int n) {
        super((short)48, n, dSIManager);
    }

    public DSISwdlProgressImpl(DSIManager dSIManager, int n, int n2) {
        super((short)48, n, n2, dSIManager);
    }

    public void getProgressDetails(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)48, this.getInstanceNumber(), (short)3, (short)1000, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void handleUserSelection(int n, String string, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)48, this.getInstanceNumber(), (short)3, (short)1001, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(string);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "1.2G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSISwdlProgress.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSISwdlProgressListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSISwdlProgressListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

