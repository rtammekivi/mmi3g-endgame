/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carkombi;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.carkombi.InspectionResetImpl;
import com.harmanbecker.dsi.carkombi.SBCWarningSpeedImpl;
import com.harmanbecker.dsi.carkombi.SBordComputerDisplayDataImpl;
import com.harmanbecker.dsi.carkombi.SClockDateImpl;
import com.harmanbecker.dsi.carkombi.SClockTimeImpl;
import com.harmanbecker.dsi.carkombi.SResetBCParamImpl;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carkombi.DSICarKombi;
import org.dsi.ifc.carkombi.DSICarKombiListener;
import org.dsi.ifc.carkombi.InspectionReset;
import org.dsi.ifc.carkombi.SBCWarningSpeed;
import org.dsi.ifc.carkombi.SBordComputerDisplayData;
import org.dsi.ifc.carkombi.SClockDate;
import org.dsi.ifc.carkombi.SClockTime;
import org.dsi.ifc.carkombi.SResetBCParam;

public class DSICarKombiImpl
extends DSIBaseImpl
implements DSICarKombi {
    public static final short COMPONENTTYPE = 51;
    public static final short ET_SSERVICEINFORMATION = 2;
    public static final short ET_SOILINSPECTIONSERVICE = 3;
    public static final short ET_INSPECTIONRESET = 4;
    public static final short ET_SCLOCKDATE = 5;
    public static final short ET_SCLOCKTIME = 6;
    public static final short ET_SCLOCKMODUS = 7;
    public static final short ET_SBORDCOMPUTERDISPLAYDATA = 8;
    public static final short ET_SRESETBCPARAM = 9;
    public static final short ET_SBCWARNINGSPEED = 10;
    public static final short ET_SBCCAPABILITIES = 11;
    public static final short ET_SSIACAPABILITIES = 12;
    public static final short ET_SSETTINGSCAPABILITIES = 13;
    public static final short ET_SBCMENUEDISPLAYCAPABILITIES = 14;

    public DSICarKombiImpl(DSIManager dSIManager) {
        super((short)51, 0, dSIManager);
    }

    public DSICarKombiImpl(DSIManager dSIManager, int n) {
        super((short)51, n, dSIManager);
    }

    public DSICarKombiImpl(DSIManager dSIManager, int n, int n2) {
        super((short)51, n, n2, dSIManager);
    }

    public void inspectionReset(InspectionReset inspectionReset) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)51, this.getInstanceNumber(), (short)3, (short)1000, n);
        if (null == inspectionReset) {
            throw new DSINonFatalException("failed calling request - parameter 'resetParameter' is null!");
        }
        InspectionResetImpl inspectionResetImpl = new InspectionResetImpl(inspectionReset);
        dSIStream.addElement(inspectionResetImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setClockDate(SClockDate sClockDate) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)51, this.getInstanceNumber(), (short)3, (short)1001, n);
        if (null == sClockDate) {
            throw new DSINonFatalException("failed calling request - parameter 'date' is null!");
        }
        SClockDateImpl sClockDateImpl = new SClockDateImpl(sClockDate);
        dSIStream.addElement(sClockDateImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setClockTime(SClockTime sClockTime) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)51, this.getInstanceNumber(), (short)3, (short)1002, n);
        if (null == sClockTime) {
            throw new DSINonFatalException("failed calling request - parameter 'time' is null!");
        }
        SClockTimeImpl sClockTimeImpl = new SClockTimeImpl(sClockTime);
        dSIStream.addElement(sClockTimeImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setClockSource(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)51, this.getInstanceNumber(), (short)3, (short)1003, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setBCDisplayData(SBordComputerDisplayData sBordComputerDisplayData) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)51, this.getInstanceNumber(), (short)3, (short)1004, n);
        if (null == sBordComputerDisplayData) {
            throw new DSINonFatalException("failed calling request - parameter 'bcDisplayParam' is null!");
        }
        SBordComputerDisplayDataImpl sBordComputerDisplayDataImpl = new SBordComputerDisplayDataImpl(sBordComputerDisplayData);
        dSIStream.addElement(sBordComputerDisplayDataImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void resetBCDisplayData(SResetBCParam sResetBCParam) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)51, this.getInstanceNumber(), (short)3, (short)1005, n);
        if (null == sResetBCParam) {
            throw new DSINonFatalException("failed calling request - parameter 'resetBCDisplayData' is null!");
        }
        SResetBCParamImpl sResetBCParamImpl = new SResetBCParamImpl(sResetBCParam);
        dSIStream.addElement(sResetBCParamImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setWarningVelocityData(SBCWarningSpeed sBCWarningSpeed) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)51, this.getInstanceNumber(), (short)3, (short)1006, n);
        if (null == sBCWarningSpeed) {
            throw new DSINonFatalException("failed calling request - parameter 'warningVelocityParam' is null!");
        }
        SBCWarningSpeedImpl sBCWarningSpeedImpl = new SBCWarningSpeedImpl(sBCWarningSpeed);
        dSIStream.addElement(sBCWarningSpeedImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setShiftUpIndication(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)51, this.getInstanceNumber(), (short)3, (short)1007, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setLanguage(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)51, this.getInstanceNumber(), (short)3, (short)1008, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setPressureUnit(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)51, this.getInstanceNumber(), (short)3, (short)1009, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setVolumeUnit(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)51, this.getInstanceNumber(), (short)3, (short)1010, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setTemperatureUnit(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)51, this.getInstanceNumber(), (short)3, (short)1011, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setDistanceUnit(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)51, this.getInstanceNumber(), (short)3, (short)1012, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setDistanceSpeedUnit(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)51, this.getInstanceNumber(), (short)3, (short)1013, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setConsumptionUnit(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)51, this.getInstanceNumber(), (short)3, (short)1014, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setClockFormat(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)51, this.getInstanceNumber(), (short)3, (short)1015, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setDateFormat(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)51, this.getInstanceNumber(), (short)3, (short)1016, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setBcLanguage(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)51, this.getInstanceNumber(), (short)3, (short)1017, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "4.4G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSICarKombi.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSICarKombiListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSICarKombiListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

