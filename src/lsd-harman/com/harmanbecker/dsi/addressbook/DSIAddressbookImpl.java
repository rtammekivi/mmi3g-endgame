/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.addressbook;

import com.harmanbecker.dsi.addressbook.ADBEntryImpl;
import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.addressbook.DSIAddressbook;
import org.dsi.ifc.addressbook.DSIAddressbookListener;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;

public class DSIAddressbookImpl
extends DSIBaseImpl
implements DSIAddressbook {
    public static final short COMPONENTTYPE = 23;
    public static final short ET_ADBENTRY = 5;
    public static final short ET_ADBDATASET = 8;
    public static final short ET_ADBPERSONALDATA = 9;
    public static final short ET_ADBPHONEDATA = 10;
    public static final short ET_ADBADDRESSDATA = 11;
    public static final short ET_ADBNAVIGATIONDATA = 12;
    public static final short ET_ADBMESSAGINGDATA = 13;
    public static final short ET_ADBRESOLVEDNUMBER = 14;

    public DSIAddressbookImpl(DSIManager dSIManager) {
        super((short)23, 0, dSIManager);
    }

    public DSIAddressbookImpl(DSIManager dSIManager, int n) {
        super((short)23, n, dSIManager);
    }

    public DSIAddressbookImpl(DSIManager dSIManager, int n, int n2) {
        super((short)23, n, n2, dSIManager);
    }

    public void insertEntry(ADBEntry aDBEntry) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1000, n);
        if (null == aDBEntry) {
            throw new DSINonFatalException("failed calling request - parameter 'entry' is null!");
        }
        ADBEntryImpl aDBEntryImpl = new ADBEntryImpl(aDBEntry);
        dSIStream.addElement(aDBEntryImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getEntry(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1001, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void updateEntry(ADBEntry aDBEntry, boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1002, n);
        if (null == aDBEntry) {
            throw new DSINonFatalException("failed calling request - parameter 'entry' is null!");
        }
        ADBEntryImpl aDBEntryImpl = new ADBEntryImpl(aDBEntry);
        dSIStream.addElement(aDBEntryImpl);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void deleteEntry(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1003, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void deleteAll() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1004, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void startView(int n, long l) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1005, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void viewWindow(long l, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1006, n2);
        dSIStream.addElement(l);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void startSpeller(int n, long l) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1007, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void spellerAddChars(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1008, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void spellerRemoveChar() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1009, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getAllVoiceTags() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1010, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void deleteVoiceTags(long[] lArray) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1011, n);
        if (null == lArray) {
            lArray = new long[]{};
        }
        dSIStream.addElement(lArray);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void lockTEF(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1012, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getEntriesOfList(long[] lArray) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1013, n);
        if (null == lArray) {
            lArray = new long[]{};
        }
        dSIStream.addElement(lArray);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void resolvePhoneNumbers(String[] stringArray) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1014, n);
        if (null == stringArray) {
            stringArray = new String[]{};
        }
        dSIStream.addElement(stringArray);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void startView2nd(int n, long l) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1015, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void viewWindow2nd(long l, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1016, n2);
        dSIStream.addElement(l);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void startSpeller2nd(int n, long l) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1017, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void spellerAddChars2nd(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1018, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void spellerRemoveChar2nd() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1019, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void deleteCustomerData() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1020, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void resetToFactorySettings() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1021, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSortOrder(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1022, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void createBackupFile(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1023, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void importBackupFile(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1024, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setLanguage(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1025, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getListOfEntryIDs(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1026, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getEntireEntriesOfList(long[] lArray) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1027, n);
        if (null == lArray) {
            lArray = new long[]{};
        }
        dSIStream.addElement(lArray);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void deleteAllOpp() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)23, this.getInstanceNumber(), (short)3, (short)1028, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "10.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIAddressbook.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIAddressbookListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIAddressbookListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

