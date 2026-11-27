/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.media;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.media.ListEntryImpl;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.media.DSIMedia;
import org.dsi.ifc.media.DSIMediaListener;
import org.dsi.ifc.media.ListEntry;

public class DSIMediaImpl
extends DSIBaseImpl
implements DSIMedia {
    public static final short COMPONENTTYPE = 55;
    public static final short ET_PLAYBACKMODE = 2;
    public static final short ET_AUDIOSTREAM = 5;
    public static final short ET_CAPABILITIES = 6;
    public static final short ET_PLAYPOSITION = 10;
    public static final short ET_DEVICEINFO = 12;
    public static final short ET_MEDIAINFO = 13;
    public static final short ET_ENTRYINFO = 14;
    public static final short ET_LISTENTRY = 15;
    public static final short ET_ACTIVEMEDIA = 16;

    public DSIMediaImpl(DSIManager dSIManager) {
        super((short)55, 0, dSIManager);
    }

    public DSIMediaImpl(DSIManager dSIManager, int n) {
        super((short)55, n, dSIManager);
    }

    public DSIMediaImpl(DSIManager dSIManager, int n, int n2) {
        super((short)55, n, n2, dSIManager);
    }

    public void setPlaybackMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1000, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setPreferredLanguage(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1001, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setVideoNorm(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1002, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setRating(long l, long l2) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1003, n);
        dSIStream.addElement(l);
        dSIStream.addElement(l2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setParentalML(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1004, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestFullyQualifiedName(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1005, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void grantTempPMLRequest() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1006, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void denyTempPMLRequest() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1007, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void enableContentFilter(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1008, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setBrowseMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1009, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setEntry(long l, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1010, n2);
        dSIStream.addElement(l);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void play() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1011, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void resume() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1012, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void pause() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1013, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void stop() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1014, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void seek(int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1015, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void skip(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1016, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setActiveMedia(long l, long l2) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1017, n);
        dSIStream.addElement(l);
        dSIStream.addElement(l2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void changeFolder(ListEntry[] listEntryArray) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1018, n);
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

    public void loadDisc(long l, long l2) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1019, n);
        dSIStream.addElement(l);
        dSIStream.addElement(l2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void ejectDisc(long l, long l2) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1020, n);
        dSIStream.addElement(l);
        dSIStream.addElement(l2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestList(long l, int n, int n2, long l2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1021, n3);
        dSIStream.addElement(l);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(l2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void executeMenuCmd(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1022, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setVideoAngle(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1023, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setAudioStream(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1024, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setVideoFormat(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1025, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSubtitleLanguage(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1026, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestDetailInfo(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1027, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestResetFactorySettings(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1028, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestStillSkip(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)55, this.getInstanceNumber(), (short)3, (short)1029, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "4.6G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIMedia.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIMediaListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIMediaListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

