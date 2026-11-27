/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.phonoconv;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.phonoconv.DSIPhonoConv;
import org.dsi.ifc.phonoconv.DSIPhonoConvListener;

public class DSIPhonoConvImpl
extends DSIBaseImpl
implements DSIPhonoConv {
    public static final short COMPONENTTYPE = 63;

    public DSIPhonoConvImpl(DSIManager dSIManager) {
        super((short)63, 0, dSIManager);
    }

    public DSIPhonoConvImpl(DSIManager dSIManager, int n) {
        super((short)63, n, dSIManager);
    }

    public DSIPhonoConvImpl(DSIManager dSIManager, int n, int n2) {
        super((short)63, n, n2, dSIManager);
    }

    public void kanjiToPinYin(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)63, this.getInstanceNumber(), (short)3, (short)1000, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "1.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIPhonoConv.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIPhonoConvListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIPhonoConvListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            // empty if block
        }
        return null;
    }
}

