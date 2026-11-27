/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.tunerannouncement;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.tunerannouncement.DSITunerAnnouncement;
import org.dsi.ifc.tunerannouncement.DSITunerAnnouncementListener;

public class DSITunerAnnouncementImpl
extends DSIBaseImpl
implements DSITunerAnnouncement {
    public static final short COMPONENTTYPE = 34;

    public DSITunerAnnouncementImpl(DSIManager dSIManager) {
        super((short)34, 0, dSIManager);
    }

    public DSITunerAnnouncementImpl(DSIManager dSIManager, int n) {
        super((short)34, n, dSIManager);
    }

    public DSITunerAnnouncementImpl(DSIManager dSIManager, int n, int n2) {
        super((short)34, n, n2, dSIManager);
    }

    public void setFilter(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)34, this.getInstanceNumber(), (short)3, (short)1000, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void abort(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)34, this.getInstanceNumber(), (short)3, (short)1001, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "1.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSITunerAnnouncement.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSITunerAnnouncementListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSITunerAnnouncementListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

