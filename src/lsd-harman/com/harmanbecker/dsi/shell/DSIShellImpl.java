/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.shell;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSILog;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.shell.DSIShell;
import org.dsi.ifc.shell.DSIShellListener;

public class DSIShellImpl
extends DSIBaseImpl
implements DSIShell {
    public static final short COMPONENTTYPE = 2000;

    public DSIShellImpl(DSIManager dSIManager) {
        super((short)2000, 0, dSIManager);
    }

    public DSIShellImpl(DSIManager dSIManager, int n) {
        super((short)2000, n, dSIManager);
    }

    public DSIShellImpl(DSIManager dSIManager, int n, int n2) {
        super((short)2000, n, n2, dSIManager);
    }

    public void startComponent(short s, int n, String string) throws DSINonFatalException, DSIFatalException {
        if (DSILog.checkLogLevelInfo(this.getLogLevel())) {
            DSILog.getInstance().INFORMATION("start component ( ct:" + s + " / inst:" + n + " / " + string + " )");
        }
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)2000, this.getInstanceNumber(), (short)3, (short)1000, n2);
        dSIStream.addElement(s);
        dSIStream.addElement(n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void stopComponent(short s, int n) throws DSINonFatalException, DSIFatalException {
        if (DSILog.checkLogLevelInfo(this.getLogLevel())) {
            DSILog.getInstance().INFORMATION("stop component ( ct:" + s + " / inst:" + n + " )");
        }
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)2000, this.getInstanceNumber(), (short)3, (short)1001, n2);
        dSIStream.addElement(s);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "3.0G1.123.4";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIShell.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIShellListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIShellListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            // empty if block
        }
        return null;
    }
}

