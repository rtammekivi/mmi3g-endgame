/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.keypanel;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.keypanel.DSIKeyPanel;
import org.dsi.ifc.keypanel.DSIKeyPanelListener;

public class DSIKeyPanelImpl
extends DSIBaseImpl
implements DSIKeyPanel {
    public static final short COMPONENTTYPE = 8;
    public static final short ET_KEYINFO = 1;
    public static final short ET_ENCODERINFO = 2;

    public DSIKeyPanelImpl(DSIManager dSIManager) {
        super((short)8, 0, dSIManager);
    }

    public DSIKeyPanelImpl(DSIManager dSIManager, int n) {
        super((short)8, n, dSIManager);
    }

    public DSIKeyPanelImpl(DSIManager dSIManager, int n, int n2) {
        super((short)8, n, n2, dSIManager);
    }

    public void setIllumination(int n, int n2, boolean bl) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)8, this.getInstanceNumber(), (short)3, (short)1000, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "2.4G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIKeyPanel.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIKeyPanelListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIKeyPanelListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

