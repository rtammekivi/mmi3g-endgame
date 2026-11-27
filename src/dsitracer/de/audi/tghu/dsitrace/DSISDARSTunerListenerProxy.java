/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.sdarstuner.CategoryInfo
 *  org.dsi.ifc.sdarstuner.DSISDARSTunerListener
 *  org.dsi.ifc.sdarstuner.RadioText
 *  org.dsi.ifc.sdarstuner.ServiceStatus
 *  org.dsi.ifc.sdarstuner.ServiceStatus2
 *  org.dsi.ifc.sdarstuner.ServiceStatus3
 *  org.dsi.ifc.sdarstuner.SignalQuality
 *  org.dsi.ifc.sdarstuner.StationInfo
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_sdarstuner;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.sdarstuner.CategoryInfo;
import org.dsi.ifc.sdarstuner.DSISDARSTunerListener;
import org.dsi.ifc.sdarstuner.RadioText;
import org.dsi.ifc.sdarstuner.ServiceStatus;
import org.dsi.ifc.sdarstuner.ServiceStatus2;
import org.dsi.ifc.sdarstuner.ServiceStatus3;
import org.dsi.ifc.sdarstuner.SignalQuality;
import org.dsi.ifc.sdarstuner.StationInfo;

public final class DSISDARSTunerListenerProxy
extends AbstractListenerTraceProxy
implements DSISDARSTunerListener {

    public DSISDARSTunerListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.sdarstuner.DSISDARSTunerListener.class.getName());
    }

    public DSISDARSTunerListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.sdarstuner.DSISDARSTunerListener.class.getName());
    }

    public void updateServiceProvider(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateServiceProvider");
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
        ((DSISDARSTunerListener)this.yyDestService).updateServiceProvider(n, n2);
    }

    public void updateElectronicSerialCode(String string, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateElectronicSerialCode");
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
        ((DSISDARSTunerListener)this.yyDestService).updateElectronicSerialCode(string, n);
    }

    public void updateElectronicSerialCodeDataModule(String string, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateElectronicSerialCodeDataModule");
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
        ((DSISDARSTunerListener)this.yyDestService).updateElectronicSerialCodeDataModule(string, n);
    }

    public void updateServiceStatus(ServiceStatus serviceStatus, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateServiceStatus");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sdarstuner.packServiceStatus(buffer, serviceStatus);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISDARSTunerListener)this.yyDestService).updateServiceStatus(serviceStatus, n);
    }

    public void updateServiceStatus2(ServiceStatus2 serviceStatus2, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateServiceStatus2");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sdarstuner.packServiceStatus2(buffer, serviceStatus2);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISDARSTunerListener)this.yyDestService).updateServiceStatus2(serviceStatus2, n);
    }

    public void updateServiceStatus3(ServiceStatus3 serviceStatus3, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateServiceStatus3");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sdarstuner.packServiceStatus3(buffer, serviceStatus3);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISDARSTunerListener)this.yyDestService).updateServiceStatus3(serviceStatus3, n);
    }

    public void updateSignalQuality(SignalQuality signalQuality, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSignalQuality");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sdarstuner.packSignalQuality(buffer, signalQuality);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISDARSTunerListener)this.yyDestService).updateSignalQuality(signalQuality, n);
    }

    public void updateSelectedStation(StationInfo stationInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSelectedStation");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sdarstuner.packStationInfo(buffer, stationInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISDARSTunerListener)this.yyDestService).updateSelectedStation(stationInfo, n);
    }

    public void updateStationList(StationInfo[] stationInfoArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateStationList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sdarstuner.packStationInfoArray(buffer, stationInfoArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISDARSTunerListener)this.yyDestService).updateStationList(stationInfoArray, n);
    }

    public void updateCategoryList(CategoryInfo[] categoryInfoArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCategoryList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sdarstuner.packCategoryInfoArray(buffer, categoryInfoArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISDARSTunerListener)this.yyDestService).updateCategoryList(categoryInfoArray, n);
    }

    public void updateRadioText(RadioText radioText, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRadioText");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sdarstuner.packRadioText(buffer, radioText);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISDARSTunerListener)this.yyDestService).updateRadioText(radioText, n);
    }

    public void updateDetectedDevice(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDetectedDevice");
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
        ((DSISDARSTunerListener)this.yyDestService).updateDetectedDevice(n, n2);
    }

    public void responseSelectStation(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseSelectStation");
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
        ((DSISDARSTunerListener)this.yyDestService).responseSelectStation(n);
    }

}

