/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.carclimate.ACAirVolume
 *  org.dsi.ifc.carclimate.ACCapabilities
 *  org.dsi.ifc.carclimate.ACConfiguration
 *  org.dsi.ifc.carclimate.ACPopupRequest
 *  org.dsi.ifc.carclimate.ACSetupInfo
 *  org.dsi.ifc.carclimate.ACTempMetric
 *  org.dsi.ifc.carclimate.AUXHeaterCapabilities
 *  org.dsi.ifc.carclimate.AUXTimer
 *  org.dsi.ifc.carclimate.DSICarClimateListener
 *  org.dsi.ifc.carclimate.SEATCapabilities
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_carclimate;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.carclimate.ACAirVolume;
import org.dsi.ifc.carclimate.ACCapabilities;
import org.dsi.ifc.carclimate.ACConfiguration;
import org.dsi.ifc.carclimate.ACPopupRequest;
import org.dsi.ifc.carclimate.ACSetupInfo;
import org.dsi.ifc.carclimate.ACTempMetric;
import org.dsi.ifc.carclimate.AUXHeaterCapabilities;
import org.dsi.ifc.carclimate.AUXTimer;
import org.dsi.ifc.carclimate.DSICarClimateListener;
import org.dsi.ifc.carclimate.SEATCapabilities;

public final class DSICarClimateListenerProxy
extends AbstractListenerTraceProxy
implements DSICarClimateListener {

    public DSICarClimateListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.carclimate.DSICarClimateListener.class.getName());
    }

    public DSICarClimateListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.carclimate.DSICarClimateListener.class.getName());
    }

    public void updateACConfiguration(ACConfiguration aCConfiguration, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACConfiguration");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carclimate.packACConfiguration(buffer, aCConfiguration);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarClimateListener)this.yyDestService).updateACConfiguration(aCConfiguration, n);
    }

    public void updateACCapabilities(ACCapabilities aCCapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACCapabilities");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carclimate.packACCapabilities(buffer, aCCapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarClimateListener)this.yyDestService).updateACCapabilities(aCCapabilities, n);
    }

    public void updateACTempFrontLeft(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACTempFrontLeft");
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
        ((DSICarClimateListener)this.yyDestService).updateACTempFrontLeft(n, n2);
    }

    public void updateACTempFrontRight(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACTempFrontRight");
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
        ((DSICarClimateListener)this.yyDestService).updateACTempFrontRight(n, n2);
    }

    public void updateACTempRearLeft(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACTempRearLeft");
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
        ((DSICarClimateListener)this.yyDestService).updateACTempRearLeft(n, n2);
    }

    public void updateACTempRearRight(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACTempRearRight");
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
        ((DSICarClimateListener)this.yyDestService).updateACTempRearRight(n, n2);
    }

    public void updateACTempMetrics(ACTempMetric aCTempMetric, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACTempMetrics");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carclimate.packACTempMetric(buffer, aCTempMetric);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarClimateListener)this.yyDestService).updateACTempMetrics(aCTempMetric, n);
    }

    public void updateACAirDistributionFrontLeft(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACAirDistributionFrontLeft");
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
        ((DSICarClimateListener)this.yyDestService).updateACAirDistributionFrontLeft(n, n2);
    }

    public void updateACAirDistributionFrontRight(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACAirDistributionFrontRight");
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
        ((DSICarClimateListener)this.yyDestService).updateACAirDistributionFrontRight(n, n2);
    }

    public void updateACAirDistributionRearLeft(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACAirDistributionRearLeft");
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
        ((DSICarClimateListener)this.yyDestService).updateACAirDistributionRearLeft(n, n2);
    }

    public void updateACAirDistributionRearRight(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACAirDistributionRearRight");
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
        ((DSICarClimateListener)this.yyDestService).updateACAirDistributionRearRight(n, n2);
    }

    public void updateACAirVolumeFrontLeft(ACAirVolume aCAirVolume, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACAirVolumeFrontLeft");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carclimate.packACAirVolume(buffer, aCAirVolume);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarClimateListener)this.yyDestService).updateACAirVolumeFrontLeft(aCAirVolume, n);
    }

    public void updateACAirVolumeFrontRight(ACAirVolume aCAirVolume, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACAirVolumeFrontRight");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carclimate.packACAirVolume(buffer, aCAirVolume);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarClimateListener)this.yyDestService).updateACAirVolumeFrontRight(aCAirVolume, n);
    }

    public void updateACAirVolumeRearLeft(ACAirVolume aCAirVolume, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACAirVolumeRearLeft");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carclimate.packACAirVolume(buffer, aCAirVolume);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarClimateListener)this.yyDestService).updateACAirVolumeRearLeft(aCAirVolume, n);
    }

    public void updateACAirVolumeRearRight(ACAirVolume aCAirVolume, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACAirVolumeRearRight");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carclimate.packACAirVolume(buffer, aCAirVolume);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarClimateListener)this.yyDestService).updateACAirVolumeRearRight(aCAirVolume, n);
    }

    public void updateACEcon(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACEcon");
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
        ((DSICarClimateListener)this.yyDestService).updateACEcon(bl, n);
    }

    public void updateACAircirculation(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACAircirculation");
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
        ((DSICarClimateListener)this.yyDestService).updateACAircirculation(bl, n);
    }

    public void updateACMiddleExhaustion(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACMiddleExhaustion");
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
        ((DSICarClimateListener)this.yyDestService).updateACMiddleExhaustion(n, n2);
    }

    public void updateACIndirectAirVentilation(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACIndirectAirVentilation");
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
        ((DSICarClimateListener)this.yyDestService).updateACIndirectAirVentilation(bl, n);
    }

    public void updateACSolar(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACSolar");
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
        ((DSICarClimateListener)this.yyDestService).updateACSolar(bl, n);
    }

    public void updateACSyncMode(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACSyncMode");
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
        ((DSICarClimateListener)this.yyDestService).updateACSyncMode(n, n2);
    }

    public void updateACSetupInfo(ACSetupInfo aCSetupInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACSetupInfo");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carclimate.packACSetupInfo(buffer, aCSetupInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarClimateListener)this.yyDestService).updateACSetupInfo(aCSetupInfo, n);
    }

    public void updateAUXHeaterCapabilities(AUXHeaterCapabilities aUXHeaterCapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAUXHeaterCapabilities");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carclimate.packAUXHeaterCapabilities(buffer, aUXHeaterCapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarClimateListener)this.yyDestService).updateAUXHeaterCapabilities(aUXHeaterCapabilities, n);
    }

    public void updateAUXAuxHeater(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAUXAuxHeater");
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
        ((DSICarClimateListener)this.yyDestService).updateAUXAuxHeater(bl, n);
    }

    public void updateAUXVentilation(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAUXVentilation");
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
        ((DSICarClimateListener)this.yyDestService).updateAUXVentilation(bl, n);
    }

    public void updateAUXEnginePreHeater(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAUXEnginePreHeater");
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
        ((DSICarClimateListener)this.yyDestService).updateAUXEnginePreHeater(bl, n);
    }

    public void updateAUXHeater(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAUXHeater");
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
        ((DSICarClimateListener)this.yyDestService).updateAUXHeater(n, n2);
    }

    public void updateAUXQuickheater(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAUXQuickheater");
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
        ((DSICarClimateListener)this.yyDestService).updateAUXQuickheater(n, n2);
    }

    public void updateAUXOperationTime(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAUXOperationTime");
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
        ((DSICarClimateListener)this.yyDestService).updateAUXOperationTime(n, n2);
    }

    public void updateAUXTimerStatus(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAUXTimerStatus");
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
        ((DSICarClimateListener)this.yyDestService).updateAUXTimerStatus(n, n2);
    }

    public void updateSEATCapabilities(SEATCapabilities sEATCapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSEATCapabilities");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carclimate.packSEATCapabilities(buffer, sEATCapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarClimateListener)this.yyDestService).updateSEATCapabilities(sEATCapabilities, n);
    }

    public void updateSEATHeaterFrontLeft(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSEATHeaterFrontLeft");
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
        ((DSICarClimateListener)this.yyDestService).updateSEATHeaterFrontLeft(n, n2);
    }

    public void updateSEATHeaterFrontRight(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSEATHeaterFrontRight");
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
        ((DSICarClimateListener)this.yyDestService).updateSEATHeaterFrontRight(n, n2);
    }

    public void updateSEATHeaterRearLeft(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSEATHeaterRearLeft");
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
        ((DSICarClimateListener)this.yyDestService).updateSEATHeaterRearLeft(n, n2);
    }

    public void updateSEATHeaterRearRight(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSEATHeaterRearRight");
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
        ((DSICarClimateListener)this.yyDestService).updateSEATHeaterRearRight(n, n2);
    }

    public void updateSEATVentilationFrontLeft(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSEATVentilationFrontLeft");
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
        ((DSICarClimateListener)this.yyDestService).updateSEATVentilationFrontLeft(n, n2);
    }

    public void updateSEATVentilationFrontRight(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSEATVentilationFrontRight");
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
        ((DSICarClimateListener)this.yyDestService).updateSEATVentilationFrontRight(n, n2);
    }

    public void updateSEATVentilationRearLeft(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSEATVentilationRearLeft");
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
        ((DSICarClimateListener)this.yyDestService).updateSEATVentilationRearLeft(n, n2);
    }

    public void updateSEATVentilationRearRight(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSEATVentilationRearRight");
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
        ((DSICarClimateListener)this.yyDestService).updateSEATVentilationRearRight(n, n2);
    }

    public void updateAUXTimer1(AUXTimer aUXTimer, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAUXTimer1");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carclimate.packAUXTimer(buffer, aUXTimer);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarClimateListener)this.yyDestService).updateAUXTimer1(aUXTimer, n);
    }

    public void updateAUXTimer2(AUXTimer aUXTimer, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAUXTimer2");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carclimate.packAUXTimer(buffer, aUXTimer);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarClimateListener)this.yyDestService).updateAUXTimer2(aUXTimer, n);
    }

    public void updateAUXTimer3(AUXTimer aUXTimer, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAUXTimer3");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carclimate.packAUXTimer(buffer, aUXTimer);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarClimateListener)this.yyDestService).updateAUXTimer3(aUXTimer, n);
    }

    public void updateACRequestPopupMode(ACPopupRequest aCPopupRequest, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACRequestPopupMode");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carclimate.packACPopupRequest(buffer, aCPopupRequest);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarClimateListener)this.yyDestService).updateACRequestPopupMode(aCPopupRequest, n);
    }

    public void updateACStgONOffState(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACStgONOffState");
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
        ((DSICarClimateListener)this.yyDestService).updateACStgONOffState(bl, n);
    }

    public void updateACTempMetricsRear(ACTempMetric aCTempMetric, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateACTempMetricsRear");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carclimate.packACTempMetric(buffer, aCTempMetric);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarClimateListener)this.yyDestService).updateACTempMetricsRear(aCTempMetric, n);
    }

    public void responseAUXTimer(int n, AUXTimer aUXTimer) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "responseAUXTimer");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    Transport_carclimate.packAUXTimer(buffer, aUXTimer);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarClimateListener)this.yyDestService).responseAUXTimer(n, aUXTimer);
    }

    public void requestPopup(int n, int n2, int n3, int n4) {
        int n5 = this.yyTraceMode;
        if (n5 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "requestPopup");
                if (n5 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n3);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n4);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarClimateListener)this.yyDestService).requestPopup(n, n2, n3, n4);
    }

    public void cancelPopup(int n, int n2, int n3, int n4) {
        int n5 = this.yyTraceMode;
        if (n5 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "cancelPopup");
                if (n5 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n3);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n4);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarClimateListener)this.yyDestService).cancelPopup(n, n2, n3, n4);
    }

}

