/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.persistence;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.persistence.DSIPersistence;
import org.dsi.ifc.persistence.DSIPersistenceListener;

public class DSIPersistenceImpl
extends DSIBaseImpl
implements DSIPersistence {
    public static final short COMPONENTTYPE = 12;

    public DSIPersistenceImpl(DSIManager dSIManager) {
        super((short)12, 0, dSIManager);
    }

    public DSIPersistenceImpl(DSIManager dSIManager, int n) {
        super((short)12, n, dSIManager);
    }

    public DSIPersistenceImpl(DSIManager dSIManager, int n, int n2) {
        super((short)12, n, n2, dSIManager);
    }

    public void writeInt(int n, long l, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)12, this.getInstanceNumber(), (short)3, (short)1000, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void readInt(int n, long l) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)12, this.getInstanceNumber(), (short)3, (short)1001, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void writeBuffer(int n, long l, byte[] byArray) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)12, this.getInstanceNumber(), (short)3, (short)1002, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        if (null == byArray) {
            byArray = new byte[]{};
        }
        dSIStream.addElement(byArray);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void readBuffer(int n, long l) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)12, this.getInstanceNumber(), (short)3, (short)1003, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void writeString(int n, long l, String string) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)12, this.getInstanceNumber(), (short)3, (short)1004, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void readString(int n, long l) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)12, this.getInstanceNumber(), (short)3, (short)1005, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void writeArray(int n, long l, int[] nArray) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)12, this.getInstanceNumber(), (short)3, (short)1006, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        if (null == nArray) {
            nArray = new int[]{};
        }
        dSIStream.addElement(nArray);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void readArray(int n, long l) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)12, this.getInstanceNumber(), (short)3, (short)1007, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void writeIntSet(int n, long l, int n2, int[] nArray) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)12, this.getInstanceNumber(), (short)3, (short)1008, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        dSIStream.addElement(n2);
        if (null == nArray) {
            nArray = new int[]{};
        }
        dSIStream.addElement(nArray);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void readIntSet(int n, long l, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)12, this.getInstanceNumber(), (short)3, (short)1009, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void writeStringSet(int n, long l, int n2, String[] stringArray) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)12, this.getInstanceNumber(), (short)3, (short)1010, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        dSIStream.addElement(n2);
        if (null == stringArray) {
            stringArray = new String[]{};
        }
        dSIStream.addElement(stringArray);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void readStringSet(int n, long l, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)12, this.getInstanceNumber(), (short)3, (short)1011, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void enterEngineeringSession(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)12, this.getInstanceNumber(), (short)3, (short)1012, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void exitEngineeringSession(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)12, this.getInstanceNumber(), (short)3, (short)1013, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getVisibleSystemLanguages() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)12, this.getInstanceNumber(), (short)3, (short)1014, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void flushSQLDatabase() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)12, this.getInstanceNumber(), (short)3, (short)1015, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSQLDatabaseMedium(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)12, this.getInstanceNumber(), (short)3, (short)1016, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "10.1G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIPersistence.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIPersistenceListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIPersistenceListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

