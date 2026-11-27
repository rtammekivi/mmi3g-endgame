/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mediarecorder;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.mediarecorder.ListEntryImpl;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.mediarecorder.DSIMediaRecorder;
import org.dsi.ifc.mediarecorder.DSIMediaRecorderListener;
import org.dsi.ifc.mediarecorder.ListEntry;

public class DSIMediaRecorderImpl
extends DSIBaseImpl
implements DSIMediaRecorder {
    public static final short COMPONENTTYPE = 28;
    public static final short ET_DEVICEINFO = 5;
    public static final short ET_MEDIAINFO = 6;
    public static final short ET_LISTENTRY = 7;
    public static final short ET_ACTIVE_MEDIA = 8;
    public static final short ET_DATABASESPACE = 10;
    public static final short ET_RECORDINGLENGTH = 11;
    public static final short ET_IMPORTSTATUS = 12;
    public static final short ET_DELETIONSTATUS = 13;
    public static final short ET_FORMATSTATUS = 14;

    public DSIMediaRecorderImpl(DSIManager dSIManager) {
        super((short)28, 0, dSIManager);
    }

    public DSIMediaRecorderImpl(DSIManager dSIManager, int n) {
        super((short)28, n, dSIManager);
    }

    public DSIMediaRecorderImpl(DSIManager dSIManager, int n, int n2) {
        super((short)28, n, n2, dSIManager);
    }

    public void setBrowseMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)28, this.getInstanceNumber(), (short)3, (short)1000, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setActiveMedia(long l, long l2) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)28, this.getInstanceNumber(), (short)3, (short)1001, n);
        dSIStream.addElement(l);
        dSIStream.addElement(l2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void enableContentFilter(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)28, this.getInstanceNumber(), (short)3, (short)1002, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestList(long l, int n, int n2, long l2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)28, this.getInstanceNumber(), (short)3, (short)1003, n3);
        dSIStream.addElement(l);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(l2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void changeFolder(ListEntry[] listEntryArray) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)28, this.getInstanceNumber(), (short)3, (short)1004, n);
        if (null == listEntryArray) {
            listEntryArray = new ListEntry[]{};
        }
        dSIStream.addElement(listEntryArray.length);
        for (int i = 0; i < listEntryArray.length; ++i) {
            ListEntryImpl listEntryImpl = new ListEntryImpl(listEntryArray[i]);
            dSIStream.addElement(listEntryImpl);
        }
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void enableRecurseSubdirectories(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)28, this.getInstanceNumber(), (short)3, (short)1005, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void addSelection(boolean bl, int n, int n2, long l, int n3) throws DSINonFatalException, DSIFatalException {
        int n4 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)28, this.getInstanceNumber(), (short)3, (short)1006, n4);
        dSIStream.addElement(bl);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(l);
        dSIStream.addElement(n3);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void undoLastSelection() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)28, this.getInstanceNumber(), (short)3, (short)1007, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void resetSelection() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)28, this.getInstanceNumber(), (short)3, (short)1008, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void startImport() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)28, this.getInstanceNumber(), (short)3, (short)1009, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void abortImport() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)28, this.getInstanceNumber(), (short)3, (short)1010, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void startDelete() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)28, this.getInstanceNumber(), (short)3, (short)1011, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void abortDelete() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)28, this.getInstanceNumber(), (short)3, (short)1012, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void format(long l, long l2, String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)28, this.getInstanceNumber(), (short)3, (short)1013, n);
        dSIStream.addElement(l);
        dSIStream.addElement(l2);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setTargetMedia(long l, long l2) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)28, this.getInstanceNumber(), (short)3, (short)1014, n);
        dSIStream.addElement(l);
        dSIStream.addElement(l2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void startRecording() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)28, this.getInstanceNumber(), (short)3, (short)1015, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void stopRecording() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)28, this.getInstanceNumber(), (short)3, (short)1016, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "1.4G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIMediaRecorder.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIMediaRecorderListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIMediaRecorderListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

