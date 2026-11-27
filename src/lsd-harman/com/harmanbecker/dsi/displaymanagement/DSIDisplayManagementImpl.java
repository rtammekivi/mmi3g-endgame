/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.displaymanagement;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.displaymanagement.DisplayContextImpl;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.displaymanagement.DSIDisplayManagement;
import org.dsi.ifc.displaymanagement.DSIDisplayManagementListener;
import org.dsi.ifc.displaymanagement.DisplayContext;

public class DSIDisplayManagementImpl
extends DSIBaseImpl
implements DSIDisplayManagement {
    public static final short COMPONENTTYPE = 24;
    public static final short ET_DISPLAYCONTEXT = 1;

    public DSIDisplayManagementImpl(DSIManager dSIManager) {
        super((short)24, 0, dSIManager);
    }

    public DSIDisplayManagementImpl(DSIManager dSIManager, int n) {
        super((short)24, n, dSIManager);
    }

    public DSIDisplayManagementImpl(DSIManager dSIManager, int n, int n2) {
        super((short)24, n, n2, dSIManager);
    }

    public void declareContexts(DisplayContext[] displayContextArray) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1000, n);
        if (null == displayContextArray) {
            displayContextArray = new DisplayContext[]{};
        }
        dSIStream.addElement(displayContextArray.length);
        for (int i = 0; i < displayContextArray.length; ++i) {
            DisplayContextImpl displayContextImpl = new DisplayContextImpl(displayContextArray[i]);
            dSIStream.addElement(displayContextImpl);
        }
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchContext(int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1001, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setOpacity(int n, int n2, int n3) throws DSINonFatalException, DSIFatalException {
        int n4 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1002, n4);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(n3);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void fadeToOpacity(int n, int n2, int n3, int n4) throws DSINonFatalException, DSIFatalException {
        int n5 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1003, n5);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(n3);
        dSIStream.addElement(n4);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setPosition(int n, int n2, int n3, int n4) throws DSINonFatalException, DSIFatalException {
        int n5 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1004, n5);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(n3);
        dSIStream.addElement(n4);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getExtents(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1005, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void takeScreenshot(int n, String string) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1006, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void lockDisplay(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1007, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void unlockDisplay(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1008, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchDisplayPower(int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1009, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getDisplayPower(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1010, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setDisplayBrightness(int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1011, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setBrightness(int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1012, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getBrightness(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1013, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setContrast(int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1014, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getContrast(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1015, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setColor(int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1016, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getColor(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1017, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setTint(int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1018, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getTint(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)24, this.getInstanceNumber(), (short)3, (short)1019, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "9.6G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIDisplayManagement.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIDisplayManagementListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIDisplayManagementListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            // empty if block
        }
        return null;
    }
}

