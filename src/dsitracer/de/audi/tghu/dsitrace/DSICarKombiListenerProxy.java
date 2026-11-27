/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.carkombi.DSICarKombiListener
 *  org.dsi.ifc.carkombi.SBCCapabilities
 *  org.dsi.ifc.carkombi.SBCMenueDisplayCapabilities
 *  org.dsi.ifc.carkombi.SBCWarningSpeed
 *  org.dsi.ifc.carkombi.SBordComputerDisplayData
 *  org.dsi.ifc.carkombi.SClockDate
 *  org.dsi.ifc.carkombi.SClockModus
 *  org.dsi.ifc.carkombi.SClockTime
 *  org.dsi.ifc.carkombi.SOilInspectionService
 *  org.dsi.ifc.carkombi.SSIACapabilities
 *  org.dsi.ifc.carkombi.SServiceInformation
 *  org.dsi.ifc.carkombi.SSettingsCapabilities
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_carkombi;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.carkombi.DSICarKombiListener;
import org.dsi.ifc.carkombi.SBCCapabilities;
import org.dsi.ifc.carkombi.SBCMenueDisplayCapabilities;
import org.dsi.ifc.carkombi.SBCWarningSpeed;
import org.dsi.ifc.carkombi.SBordComputerDisplayData;
import org.dsi.ifc.carkombi.SClockDate;
import org.dsi.ifc.carkombi.SClockModus;
import org.dsi.ifc.carkombi.SClockTime;
import org.dsi.ifc.carkombi.SOilInspectionService;
import org.dsi.ifc.carkombi.SSIACapabilities;
import org.dsi.ifc.carkombi.SServiceInformation;
import org.dsi.ifc.carkombi.SSettingsCapabilities;

public final class DSICarKombiListenerProxy
extends AbstractListenerTraceProxy
implements DSICarKombiListener {

    public DSICarKombiListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.carkombi.DSICarKombiListener.class.getName());
    }

    public DSICarKombiListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.carkombi.DSICarKombiListener.class.getName());
    }

    public void updateSIAServiceData(SServiceInformation sServiceInformation, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSIAServiceData");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carkombi.packSServiceInformation(buffer, sServiceInformation);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateSIAServiceData(sServiceInformation, n);
    }

    public void updateSIAOilInspection(SOilInspectionService sOilInspectionService, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSIAOilInspection");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carkombi.packSOilInspectionService(buffer, sOilInspectionService);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateSIAOilInspection(sOilInspectionService, n);
    }

    public void updateClockDate(SClockDate sClockDate, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateClockDate");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carkombi.packSClockDate(buffer, sClockDate);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateClockDate(sClockDate, n);
    }

    public void updateClockTime(SClockTime sClockTime, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateClockTime");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carkombi.packSClockTime(buffer, sClockTime);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateClockTime(sClockTime, n);
    }

    public void updateClockSource(SClockModus sClockModus, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateClockSource");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carkombi.packSClockModus(buffer, sClockModus);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateClockSource(sClockModus, n);
    }

    public void updateBCDisplay(SBordComputerDisplayData sBordComputerDisplayData, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateBCDisplay");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carkombi.packSBordComputerDisplayData(buffer, sBordComputerDisplayData);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateBCDisplay(sBordComputerDisplayData, n);
    }

    public void updateBCWarningVelocity(SBCWarningSpeed sBCWarningSpeed, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateBCWarningVelocity");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carkombi.packSBCWarningSpeed(buffer, sBCWarningSpeed);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateBCWarningVelocity(sBCWarningSpeed, n);
    }

    public void updateShiftUpIndicationStatus(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateShiftUpIndicationStatus");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateShiftUpIndicationStatus(bl, n);
    }

    public void updateLanguage(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateLanguage");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateLanguage(n, n2);
    }

    public void updateTemperatureUnit(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateTemperatureUnit");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateTemperatureUnit(n, n2);
    }

    public void updateDistanceUnit(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDistanceUnit");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateDistanceUnit(n, n2);
    }

    public void updateDistanceSpeedUnit(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDistanceSpeedUnit");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateDistanceSpeedUnit(n, n2);
    }

    public void updatePressureUnit(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updatePressureUnit");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updatePressureUnit(n, n2);
    }

    public void updateVolumeUnit(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateVolumeUnit");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateVolumeUnit(n, n2);
    }

    public void updateConsumptionUnit(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateConsumptionUnit");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateConsumptionUnit(n, n2);
    }

    public void updateClockFormat(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateClockFormat");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateClockFormat(n, n2);
    }

    public void updateDateFormat(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDateFormat");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateDateFormat(n, n2);
    }

    public void updateBCCapabilities(SBCCapabilities sBCCapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateBCCapabilities");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carkombi.packSBCCapabilities(buffer, sBCCapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateBCCapabilities(sBCCapabilities, n);
    }

    public void updateSIACapabilities(SSIACapabilities sSIACapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSIACapabilities");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carkombi.packSSIACapabilities(buffer, sSIACapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateSIACapabilities(sSIACapabilities, n);
    }

    public void updateSettingsCapabilites(SSettingsCapabilities sSettingsCapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSettingsCapabilites");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carkombi.packSSettingsCapabilities(buffer, sSettingsCapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateSettingsCapabilites(sSettingsCapabilities, n);
    }

    public void updateBCDisplayMenueCapabilities(SBCMenueDisplayCapabilities sBCMenueDisplayCapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateBCDisplayMenueCapabilities");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carkombi.packSBCMenueDisplayCapabilities(buffer, sBCMenueDisplayCapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateBCDisplayMenueCapabilities(sBCMenueDisplayCapabilities, n);
    }

    public void updateBCLangauge(String string, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateBCLangauge");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateBCLangauge(string, n);
    }

    public void updateClockDateByUserIsChanged(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateClockDateByUserIsChanged");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarKombiListener)this.yyDestService).updateClockDateByUserIsChanged(bl, n);
    }

}

