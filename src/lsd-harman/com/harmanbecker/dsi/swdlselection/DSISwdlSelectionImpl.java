/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.swdlselection;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.swdlselection.DSISwdlSelection;
import org.dsi.ifc.swdlselection.DSISwdlSelectionListener;

public class DSISwdlSelectionImpl
extends DSIBaseImpl
implements DSISwdlSelection {
    public static final short COMPONENTTYPE = 49;
    public static final short ET_LAMECLIENT = 1;
    public static final short ET_CONFIGINFO = 9;

    public DSISwdlSelectionImpl(DSIManager dSIManager) {
        super((short)49, 0, dSIManager);
    }

    public DSISwdlSelectionImpl(DSIManager dSIManager, int n) {
        super((short)49, n, dSIManager);
    }

    public DSISwdlSelectionImpl(DSIManager dSIManager, int n, int n2) {
        super((short)49, n, n2, dSIManager);
    }

    public void setUserSwdl(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1000, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setGotFocus(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1001, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getMedia() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1002, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void storeNfsIpAddress(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1003, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void storeNfsPath(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1004, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setMedium(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1005, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setRelease(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1006, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getUserDefinedAllowed() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1007, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setInstallationType(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1008, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setTargetLanguage(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1009, n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getIncompatibleDevices() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1010, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void checkConsistency() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1011, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void startDownload() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1012, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void createCriticalUnlock() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1013, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void abortVersionUpload() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1014, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void endVersionUpload() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1015, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void storeCifsServer(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1016, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void storeCifsPath(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1017, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void storeCifsUser(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1018, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void storeCifsPassword(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1019, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void updateSoftwareEnabling() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1020, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void storeFsPath(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1021, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void encryptFile(String string, String string2, byte[] byArray) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1022, n);
        dSIStream.addElement(string);
        dSIStream.addElement(string2);
        if (null == byArray) {
            byArray = new byte[]{};
        }
        dSIStream.addElement(byArray);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void checkSignature(String string, short[] sArray, int n, long l) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1023, n2);
        dSIStream.addElement(string);
        if (null == sArray) {
            sArray = new short[]{};
        }
        dSIStream.addElement(sArray);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getPublicKey() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1024, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void checkSingleFsc(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1025, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void checkConsistencyEx() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1026, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void decryptFile(String string, String string2, byte[] byArray) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1027, n);
        dSIStream.addElement(string);
        dSIStream.addElement(string2);
        if (null == byArray) {
            byArray = new byte[]{};
        }
        dSIStream.addElement(byArray);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void abortSetMedium() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1028, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void abortSetRelease() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1029, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getFinalizeTargets() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1030, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setFinalizeTarget(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)49, this.getInstanceNumber(), (short)3, (short)1031, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "2.7G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSISwdlSelection.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSISwdlSelectionListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSISwdlSelectionListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

