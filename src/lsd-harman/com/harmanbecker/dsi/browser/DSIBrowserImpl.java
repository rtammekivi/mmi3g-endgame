/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.browser;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.browser.DSIBrowser;
import org.dsi.ifc.browser.DSIBrowserListener;

public class DSIBrowserImpl
extends DSIBaseImpl
implements DSIBrowser {
    public static final short COMPONENTTYPE = 13;
    public static final short ET_MEDIUM = 2;

    public DSIBrowserImpl(DSIManager dSIManager) {
        super((short)13, 0, dSIManager);
    }

    public DSIBrowserImpl(DSIManager dSIManager, int n) {
        super((short)13, n, dSIManager);
    }

    public DSIBrowserImpl(DSIManager dSIManager, int n, int n2) {
        super((short)13, n, n2, dSIManager);
    }

    public void cancelLoading() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1000, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void followLink() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1001, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getPreference(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1002, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void goBack() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1003, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void goForward() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1004, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void gotoHomeUrl() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1005, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void loadUrl(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1006, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void nextFocus(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1007, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void previousFocus(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1008, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void scroll(int n, long l) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1009, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void reloadUrl() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1010, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setPreference(int n, int n2, String string) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1011, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void startBrowser(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1012, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void stopBrowser() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1013, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void zoom(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1014, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void delHistory() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1015, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void suspendBrowser() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1016, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void resumeBrowser() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1017, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setLanguage(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1018, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setMedium(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)13, this.getInstanceNumber(), (short)3, (short)1019, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "4.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIBrowser.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIBrowserListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIBrowserListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

