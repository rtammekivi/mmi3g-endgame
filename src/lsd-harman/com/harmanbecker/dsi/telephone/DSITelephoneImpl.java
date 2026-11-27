/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.telephone;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.telephone.CFData1Impl;
import com.harmanbecker.dsi.telephone.FACData1Impl;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.telephone.CFData1;
import org.dsi.ifc.telephone.DSITelephone;
import org.dsi.ifc.telephone.DSITelephoneListener;
import org.dsi.ifc.telephone.FACData1;

public class DSITelephoneImpl
extends DSIBaseImpl
implements DSITelephone {
    public static final short COMPONENTTYPE = 10;
    public static final short ET_ACTIVATIONSTATESTRUCT = 1;
    public static final short ET_NADTEMPERATURESTRUCT = 2;
    public static final short ET_LOCKSTATESTRUCT = 3;
    public static final short ET_NETWORKPROVIDERNAME = 4;
    public static final short ET_NETWORKIDENTIFIERS = 5;
    public static final short ET_SUPPSERVICERESPONSESTRUCT = 6;
    public static final short ET_NETWORKPROVIDER = 7;
    public static final short ET_CALLINFORMATION = 9;
    public static final short ET_CALLDURATION = 11;
    public static final short ET_CWRESULT = 13;
    public static final short ET_CFDATA1 = 15;
    public static final short ET_CFDATA2 = 17;
    public static final short ET_FACDATA1 = 19;
    public static final short ET_FACDATA2 = 21;
    public static final short ET_SERVICECODETYPESTRUCT = 24;
    public static final short ET_REGISTERSTATESTRUCT = 25;

    public DSITelephoneImpl(DSIManager dSIManager) {
        super((short)10, 0, dSIManager);
    }

    public DSITelephoneImpl(DSIManager dSIManager, int n) {
        super((short)10, n, dSIManager);
    }

    public DSITelephoneImpl(DSIManager dSIManager, int n, int n2) {
        super((short)10, n, n2, dSIManager);
    }

    public void requestNetworkRegistration(String string, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1000, n2);
        dSIStream.addElement(string);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestAbortNetworkRegistration() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1001, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestNetworkSearch() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1002, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestAbortNetworkSearch() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1003, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void dialNumber(String string, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1004, n2);
        dSIStream.addElement(string);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void acceptCall(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1005, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void hangupCall(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1006, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setHandsFreeMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1007, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setMICMuteState(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1008, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void swapCalls() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1009, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void joinCalls() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1010, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void splitCall(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1011, n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void sendDTMF(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1012, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void startPhoneEnable(int n, String string, String string2) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1013, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(string);
        dSIStream.addElement(string2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void changeCode(int n, String string, String string2) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1014, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(string);
        dSIStream.addElement(string2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setPowerDownDelay(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1015, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void restoreFactorySettings() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1016, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestCallWaiting(int n, short s) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1017, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestCallForward(CFData1[] cFData1Array) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1018, n);
        if (null == cFData1Array) {
            cFData1Array = new CFData1[]{};
        }
        dSIStream.addElement(cFData1Array.length);
        for (int i = 0; i < cFData1Array.length; ++i) {
            CFData1Impl cFData1Impl = new CFData1Impl(cFData1Array[i]);
            dSIStream.addElement(cFData1Impl);
        }
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestFacilityLock(FACData1[] fACData1Array) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1019, n);
        if (null == fACData1Array) {
            fACData1Array = new FACData1[]{};
        }
        dSIStream.addElement(fACData1Array.length);
        for (int i = 0; i < fACData1Array.length; ++i) {
            FACData1Impl fACData1Impl = new FACData1Impl(fACData1Array[i]);
            dSIStream.addElement(fACData1Impl);
        }
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestCLIR(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1020, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestTelPower(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1021, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestServiceCodeAbort() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1022, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestEmergencyNumbers() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1023, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setLanguage(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1024, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestSetCDMAThreeWayCallingSetting(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)10, this.getInstanceNumber(), (short)3, (short)1025, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "10.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSITelephone.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSITelephoneListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSITelephoneListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

