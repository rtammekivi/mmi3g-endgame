/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.amfmtuner.AdditionalStationInfo
 *  org.dsi.ifc.amfmtuner.DSIAMFMTunerListener
 *  org.dsi.ifc.amfmtuner.HDPSDInfo
 *  org.dsi.ifc.amfmtuner.RadioText
 *  org.dsi.ifc.amfmtuner.Station
 *  org.dsi.ifc.amfmtuner.WavebandInfo
 *  org.dsi.ifc.base.DSIListener
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_amfmtuner;
import java.util.Dictionary;
import org.dsi.ifc.amfmtuner.AdditionalStationInfo;
import org.dsi.ifc.amfmtuner.DSIAMFMTunerListener;
import org.dsi.ifc.amfmtuner.HDPSDInfo;
import org.dsi.ifc.amfmtuner.RadioText;
import org.dsi.ifc.amfmtuner.Station;
import org.dsi.ifc.amfmtuner.WavebandInfo;
import org.dsi.ifc.base.DSIListener;

public final class DSIAMFMTunerListenerProxy
extends AbstractListenerTraceProxy
implements DSIAMFMTunerListener {

    public DSIAMFMTunerListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.amfmtuner.DSIAMFMTunerListener.class.getName());
    }

    public DSIAMFMTunerListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.amfmtuner.DSIAMFMTunerListener.class.getName());
    }

    public void updateSelectedStation(Station station, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSelectedStation");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_amfmtuner.packStation(buffer, station);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAMFMTunerListener)this.yyDestService).updateSelectedStation(station, n);
    }

    public void updateStationList(Station[] stationArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateStationList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_amfmtuner.packStationArray(buffer, stationArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAMFMTunerListener)this.yyDestService).updateStationList(stationArray, n);
    }

    public void updateStationListMW(int[] nArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateStationListMW");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packIntArray(buffer, nArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAMFMTunerListener)this.yyDestService).updateStationListMW(nArray, n);
    }

    public void updateStationListLW(int[] nArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateStationListLW");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packIntArray(buffer, nArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAMFMTunerListener)this.yyDestService).updateStationListLW(nArray, n);
    }

    public void updateWavebandInfoList(WavebandInfo[] wavebandInfoArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateWavebandInfoList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_amfmtuner.packWavebandInfoArray(buffer, wavebandInfoArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAMFMTunerListener)this.yyDestService).updateWavebandInfoList(wavebandInfoArray, n);
    }

    public void updateRadioText(RadioText radioText, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRadioText");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_amfmtuner.packRadioText(buffer, radioText);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAMFMTunerListener)this.yyDestService).updateRadioText(radioText, n);
    }

    public void updateAFSwitchStatus(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAFSwitchStatus");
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
        ((DSIAMFMTunerListener)this.yyDestService).updateAFSwitchStatus(bl, n);
    }

    public void updateREGSwitchStatus(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateREGSwitchStatus");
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
        ((DSIAMFMTunerListener)this.yyDestService).updateREGSwitchStatus(n, n2);
    }

    public void updateLinkingUsageStatus(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateLinkingUsageStatus");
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
        ((DSIAMFMTunerListener)this.yyDestService).updateLinkingUsageStatus(n, n2);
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
        ((DSIAMFMTunerListener)this.yyDestService).updateDetectedDevice(n, n2);
    }

    public void updateAdditionalStationInfo(AdditionalStationInfo additionalStationInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAdditionalStationInfo");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_amfmtuner.packAdditionalStationInfo(buffer, additionalStationInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAMFMTunerListener)this.yyDestService).updateAdditionalStationInfo(additionalStationInfo, n);
    }

    public void updateHDMode(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateHDMode");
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
        ((DSIAMFMTunerListener)this.yyDestService).updateHDMode(n, n2);
    }

    public void updateHDPSDInfo(HDPSDInfo hDPSDInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateHDPSDInfo");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_amfmtuner.packHDPSDInfo(buffer, hDPSDInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIAMFMTunerListener)this.yyDestService).updateHDPSDInfo(hDPSDInfo, n);
    }

    public void tuneWavebandStatus(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "tuneWavebandStatus");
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
        ((DSIAMFMTunerListener)this.yyDestService).tuneWavebandStatus(n);
    }

    public void tuneFrequencyStepsStatus(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "tuneFrequencyStepsStatus");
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
        ((DSIAMFMTunerListener)this.yyDestService).tuneFrequencyStepsStatus(n);
    }

    public void selectStationStatus(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "selectStationStatus");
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
        ((DSIAMFMTunerListener)this.yyDestService).selectStationStatus(n);
    }

    public void seekStationStatus(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "seekStationStatus");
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
        ((DSIAMFMTunerListener)this.yyDestService).seekStationStatus(n);
    }

    public void autostoreStatus(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "autostoreStatus");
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
        ((DSIAMFMTunerListener)this.yyDestService).autostoreStatus(n);
    }

}

