/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.obexauthentication;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.obexauthentication.DSIObexAuthentication;
import org.dsi.ifc.obexauthentication.DSIObexAuthenticationListener;

public class DSIObexAuthenticationImpl
extends DSIBaseImpl
implements DSIObexAuthentication {
    public static final short COMPONENTTYPE = 62;

    public DSIObexAuthenticationImpl(DSIManager dSIManager) {
        super((short)62, 0, dSIManager);
    }

    public DSIObexAuthenticationImpl(DSIManager dSIManager, int n) {
        super((short)62, n, dSIManager);
    }

    public DSIObexAuthenticationImpl(DSIManager dSIManager, int n, int n2) {
        super((short)62, n, n2, dSIManager);
    }

    public void setAuthenticationInfo(String string, String string2, String string3) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)62, this.getInstanceNumber(), (short)3, (short)1000, n);
        dSIStream.addElement(string);
        dSIStream.addElement(string2);
        dSIStream.addElement(string3);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "1.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIObexAuthentication.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIObexAuthenticationListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIObexAuthenticationListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            // empty if block
        }
        return null;
    }
}

