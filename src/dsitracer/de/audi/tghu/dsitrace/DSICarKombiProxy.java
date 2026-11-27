/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIFatalException
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.base.DSINonFatalException
 *  org.dsi.ifc.carkombi.DSICarKombi
 *  org.dsi.ifc.carkombi.InspectionReset
 *  org.dsi.ifc.carkombi.SBCWarningSpeed
 *  org.dsi.ifc.carkombi.SBordComputerDisplayData
 *  org.dsi.ifc.carkombi.SClockDate
 *  org.dsi.ifc.carkombi.SClockTime
 *  org.dsi.ifc.carkombi.SResetBCParam
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractBaseTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.DSICarKombiListenerProxy;
import de.audi.tghu.dsitrace.IDSIListenerFacade;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_carkombi;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carkombi.DSICarKombi;
import org.dsi.ifc.carkombi.InspectionReset;
import org.dsi.ifc.carkombi.SBCWarningSpeed;
import org.dsi.ifc.carkombi.SBordComputerDisplayData;
import org.dsi.ifc.carkombi.SClockDate;
import org.dsi.ifc.carkombi.SClockTime;
import org.dsi.ifc.carkombi.SResetBCParam;

public final class DSICarKombiProxy
extends AbstractBaseTraceProxy
implements DSICarKombi {

    public DSICarKombiProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.carkombi.DSICarKombi.class.getName());
    }

    protected IDSIListenerFacade yyGetListenerFacade(DSIListener dSIListener) {
        IDSIListenerFacade iDSIListenerFacade = this.yyRegistry.getListenerFacade(dSIListener, org.dsi.ifc.carkombi.DSICarKombiListener.class.getName());
        if (iDSIListenerFacade == null) {
            iDSIListenerFacade = new DSICarKombiListenerProxy(this.yyRegistry, dSIListener, this.yyTraceMode);
            this.yyRegistry.registerListenerFacade(iDSIListenerFacade);
        }
        return iDSIListenerFacade;
    }

    public void inspectionReset(InspectionReset inspectionReset) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "inspectionReset");
                if (n == 2) {
                    buffer.append("|");
                    Transport_carkombi.packInspectionReset(buffer, inspectionReset);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombi)this.yyDestService).inspectionReset(inspectionReset);
    }

    public void setClockDate(SClockDate sClockDate) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setClockDate");
                if (n == 2) {
                    buffer.append("|");
                    Transport_carkombi.packSClockDate(buffer, sClockDate);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombi)this.yyDestService).setClockDate(sClockDate);
    }

    public void setClockTime(SClockTime sClockTime) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setClockTime");
                if (n == 2) {
                    buffer.append("|");
                    Transport_carkombi.packSClockTime(buffer, sClockTime);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombi)this.yyDestService).setClockTime(sClockTime);
    }

    public void setClockSource(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setClockSource");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombi)this.yyDestService).setClockSource(n);
    }

    public void setBCDisplayData(SBordComputerDisplayData sBordComputerDisplayData) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setBCDisplayData");
                if (n == 2) {
                    buffer.append("|");
                    Transport_carkombi.packSBordComputerDisplayData(buffer, sBordComputerDisplayData);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombi)this.yyDestService).setBCDisplayData(sBordComputerDisplayData);
    }

    public void resetBCDisplayData(SResetBCParam sResetBCParam) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "resetBCDisplayData");
                if (n == 2) {
                    buffer.append("|");
                    Transport_carkombi.packSResetBCParam(buffer, sResetBCParam);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombi)this.yyDestService).resetBCDisplayData(sResetBCParam);
    }

    public void setWarningVelocityData(SBCWarningSpeed sBCWarningSpeed) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setWarningVelocityData");
                if (n == 2) {
                    buffer.append("|");
                    Transport_carkombi.packSBCWarningSpeed(buffer, sBCWarningSpeed);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombi)this.yyDestService).setWarningVelocityData(sBCWarningSpeed);
    }

    public void setShiftUpIndication(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setShiftUpIndication");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombi)this.yyDestService).setShiftUpIndication(bl);
    }

    public void setLanguage(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setLanguage");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombi)this.yyDestService).setLanguage(n);
    }

    public void setPressureUnit(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setPressureUnit");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombi)this.yyDestService).setPressureUnit(n);
    }

    public void setVolumeUnit(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setVolumeUnit");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombi)this.yyDestService).setVolumeUnit(n);
    }

    public void setTemperatureUnit(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setTemperatureUnit");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombi)this.yyDestService).setTemperatureUnit(n);
    }

    public void setDistanceUnit(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setDistanceUnit");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombi)this.yyDestService).setDistanceUnit(n);
    }

    public void setDistanceSpeedUnit(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setDistanceSpeedUnit");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombi)this.yyDestService).setDistanceSpeedUnit(n);
    }

    public void setConsumptionUnit(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setConsumptionUnit");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombi)this.yyDestService).setConsumptionUnit(n);
    }

    public void setClockFormat(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setClockFormat");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombi)this.yyDestService).setClockFormat(n);
    }

    public void setDateFormat(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setDateFormat");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombi)this.yyDestService).setDateFormat(n);
    }

    public void setBcLanguage(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setBcLanguage");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombi)this.yyDestService).setBcLanguage(string);
    }

}

