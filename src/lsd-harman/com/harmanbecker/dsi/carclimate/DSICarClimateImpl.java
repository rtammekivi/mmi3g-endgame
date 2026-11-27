/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carclimate;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.carclimate.AUXTimerImpl;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carclimate.AUXTimer;
import org.dsi.ifc.carclimate.DSICarClimate;
import org.dsi.ifc.carclimate.DSICarClimateListener;

public class DSICarClimateImpl
extends DSIBaseImpl
implements DSICarClimate {
    public static final short COMPONENTTYPE = 30;
    public static final short ET_ACDISTRIBUTIONCAPABILITIES = 1;
    public static final short ET_ACCAPABILITIES = 2;
    public static final short ET_ACCONFIGURATION = 3;
    public static final short ET_ACTEMPMETRIC = 4;
    public static final short ET_ACAIRVOLUME = 5;
    public static final short ET_AUXHEATERCAPABILITIES = 6;
    public static final short ET_AUXTIMER = 7;
    public static final short ET_SEATCAPABILITIES = 8;
    public static final short ET_ACSETUPINFO = 9;
    public static final short ET_ACPOPUPREQUEST = 10;

    public DSICarClimateImpl(DSIManager dSIManager) {
        super((short)30, 0, dSIManager);
    }

    public DSICarClimateImpl(DSIManager dSIManager, int n) {
        super((short)30, n, dSIManager);
    }

    public DSICarClimateImpl(DSIManager dSIManager, int n, int n2) {
        super((short)30, n, n2, dSIManager);
    }

    public void setACTempFrontLeft(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1000, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setACTempFrontRight(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1001, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setACTempRearLeft(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1002, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setACTempRearRight(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1003, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setACAirDistributionFrontLeft(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1004, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setACAirDistributionFrontRight(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1005, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setACAirDistributionRearLeft(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1006, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setACAirDistributionRearRight(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1007, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setACAirVolumeFrontLeft(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1008, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setACAirVolumeFrontRight(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1009, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setACAirVolumeRearLeft(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1010, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setACAirVolumeRearRight(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1011, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchACEcon(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1012, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchACAircirculation(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1013, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setACSyncMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1014, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setACMiddleExhaustion(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1015, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchACIndirectAirVentilation(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1016, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchACSolar(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1017, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchAUXAuxHeater(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1018, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchAUXVentilation(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1019, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchAUXHeater(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1020, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchAUXQuickheater(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1021, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchAUXEnginePreHeater(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1022, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setAUXOperationTime(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1023, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void switchAUXTimerStatus(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1024, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getAuxTimer(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1025, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setAUXTimer(int n, AUXTimer aUXTimer) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1026, n2);
        dSIStream.addElement(n);
        if (null == aUXTimer) {
            throw new DSINonFatalException("failed calling request - parameter 'aUXTimer' is null!");
        }
        AUXTimerImpl aUXTimerImpl = new AUXTimerImpl(aUXTimer);
        dSIStream.addElement(aUXTimerImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSEATHeaterFrontLeft(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1027, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSEATHeaterFrontRight(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1028, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSEATHeaterRearLeft(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1029, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSEATHeaterRearRight(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1030, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSEATVentilationFrontLeft(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1031, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSEATVentilationFrontRight(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1032, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSEATVentilationRearLeft(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1033, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setSEATVentilationRearRight(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1034, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void showPopup(int n, int n2, int n3, int n4) throws DSINonFatalException, DSIFatalException {
        int n5 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1035, n5);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(n3);
        dSIStream.addElement(n4);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void cancelPopup(int n, int n2, int n3, int n4) throws DSINonFatalException, DSIFatalException {
        int n5 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1036, n5);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(n3);
        dSIStream.addElement(n4);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void queuePopup(int n, int n2, int n3, int n4) throws DSINonFatalException, DSIFatalException {
        int n5 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1037, n5);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(n3);
        dSIStream.addElement(n4);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void requestPopup(int n, int n2, int n3, int n4) throws DSINonFatalException, DSIFatalException {
        int n5 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1038, n5);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(n3);
        dSIStream.addElement(n4);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void cancelPopupNew(int n, int n2, int n3, int n4, boolean bl) throws DSINonFatalException, DSIFatalException {
        int n5 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1039, n5);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(n3);
        dSIStream.addElement(n4);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void hmiIsReady(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1040, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setBlowerLowering(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)30, this.getInstanceNumber(), (short)3, (short)1041, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "4.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSICarClimate.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSICarClimateListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSICarClimateListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

