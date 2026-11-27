/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.profilemanager;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.profilemanager.DSIProfileManager;
import org.dsi.ifc.profilemanager.DSIProfileManagerListener;

public class DSIProfileManagerImpl
extends DSIBaseImpl
implements DSIProfileManager {
    public static final short COMPONENTTYPE = 42;
    public static final short ET_PROFILEINFO = 2;
    public static final short ET_PROFILESIZE = 6;

    public DSIProfileManagerImpl(DSIManager dSIManager) {
        super((short)42, 0, dSIManager);
    }

    public DSIProfileManagerImpl(DSIManager dSIManager, int n) {
        super((short)42, n, dSIManager);
    }

    public DSIProfileManagerImpl(DSIManager dSIManager, int n, int n2) {
        super((short)42, n, n2, dSIManager);
    }

    public void downloadToProfile(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)42, this.getInstanceNumber(), (short)3, (short)1000, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void restartDownload() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)42, this.getInstanceNumber(), (short)3, (short)1001, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void selectActiveProfile(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)42, this.getInstanceNumber(), (short)3, (short)1002, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setPIN(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)42, this.getInstanceNumber(), (short)3, (short)1003, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void savePIN() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)42, this.getInstanceNumber(), (short)3, (short)1004, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setProfileName(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)42, this.getInstanceNumber(), (short)3, (short)1005, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void deleteProfiles(long[] lArray) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)42, this.getInstanceNumber(), (short)3, (short)1006, n);
        if (null == lArray) {
            lArray = new long[]{};
        }
        dSIStream.addElement(lArray);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setMaximumEntries(long l, long l2, long l3) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)42, this.getInstanceNumber(), (short)3, (short)1007, n);
        dSIStream.addElement(l);
        dSIStream.addElement(l2);
        dSIStream.addElement(l3);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setMaximumCacheSize(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)42, this.getInstanceNumber(), (short)3, (short)1008, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void moveHomeProfile(long l, boolean bl, boolean bl2) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)42, this.getInstanceNumber(), (short)3, (short)1009, n);
        dSIStream.addElement(l);
        dSIStream.addElement(bl);
        dSIStream.addElement(bl2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void entryMeter() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)42, this.getInstanceNumber(), (short)3, (short)1010, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void enablePhonebookDownload() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)42, this.getInstanceNumber(), (short)3, (short)1011, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "6.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIProfileManager.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIProfileManagerListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIProfileManagerListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

