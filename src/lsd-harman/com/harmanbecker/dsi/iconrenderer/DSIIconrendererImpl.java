/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.iconrenderer;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.iconrenderer.DSIIconrenderer;
import org.dsi.ifc.iconrenderer.DSIIconrendererListener;

public class DSIIconrendererImpl
extends DSIBaseImpl
implements DSIIconrenderer {
    public static final short COMPONENTTYPE = 57;
    public static final short ET_TEXTRENDERINGINFO = 1;

    public DSIIconrendererImpl(DSIManager dSIManager) {
        super((short)57, 0, dSIManager);
    }

    public DSIIconrendererImpl(DSIManager dSIManager, int n) {
        super((short)57, n, dSIManager);
    }

    public DSIIconrendererImpl(DSIManager dSIManager, int n, int n2) {
        super((short)57, n, n2, dSIManager);
    }

    public void resourceIdForTMCEventIcon(int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)57, this.getInstanceNumber(), (short)3, (short)1000, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void resourceIdForPOIIcon(int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)57, this.getInstanceNumber(), (short)3, (short)1001, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void renderingInformationForRoadIcon(int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)57, this.getInstanceNumber(), (short)3, (short)1002, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "1.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIIconrenderer.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIIconrendererListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIIconrendererListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            // empty if block
        }
        return null;
    }
}

