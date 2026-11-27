/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.dabtuner.AudioStatus
 *  org.dsi.ifc.dabtuner.ComponentInfo
 *  org.dsi.ifc.dabtuner.DSIDABTunerListener
 *  org.dsi.ifc.dabtuner.DataServiceInfo
 *  org.dsi.ifc.dabtuner.EnsembleInfo
 *  org.dsi.ifc.dabtuner.FrequencyInfo
 *  org.dsi.ifc.dabtuner.RadioText
 *  org.dsi.ifc.dabtuner.ServiceInfo
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_dabtuner;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.dabtuner.AudioStatus;
import org.dsi.ifc.dabtuner.ComponentInfo;
import org.dsi.ifc.dabtuner.DSIDABTunerListener;
import org.dsi.ifc.dabtuner.DataServiceInfo;
import org.dsi.ifc.dabtuner.EnsembleInfo;
import org.dsi.ifc.dabtuner.FrequencyInfo;
import org.dsi.ifc.dabtuner.RadioText;
import org.dsi.ifc.dabtuner.ServiceInfo;

public final class DSIDABTunerListenerProxy
extends AbstractListenerTraceProxy
implements DSIDABTunerListener {

    public DSIDABTunerListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.dabtuner.DSIDABTunerListener.class.getName());
    }

    public DSIDABTunerListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.dabtuner.DSIDABTunerListener.class.getName());
    }

    public void updateSelectedEnsemble(EnsembleInfo ensembleInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSelectedEnsemble");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_dabtuner.packEnsembleInfo(buffer, ensembleInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIDABTunerListener)this.yyDestService).updateSelectedEnsemble(ensembleInfo, n);
    }

    public void updateSelectedService(ServiceInfo serviceInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSelectedService");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_dabtuner.packServiceInfo(buffer, serviceInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIDABTunerListener)this.yyDestService).updateSelectedService(serviceInfo, n);
    }

    public void updateSelectedComponent(ComponentInfo componentInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSelectedComponent");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_dabtuner.packComponentInfo(buffer, componentInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIDABTunerListener)this.yyDestService).updateSelectedComponent(componentInfo, n);
    }

    public void updateSelectedFrequency(FrequencyInfo frequencyInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSelectedFrequency");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_dabtuner.packFrequencyInfo(buffer, frequencyInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIDABTunerListener)this.yyDestService).updateSelectedFrequency(frequencyInfo, n);
    }

    public void updateEnsembleList(EnsembleInfo[] ensembleInfoArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateEnsembleList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_dabtuner.packEnsembleInfoArray(buffer, ensembleInfoArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIDABTunerListener)this.yyDestService).updateEnsembleList(ensembleInfoArray, n);
    }

    public void updateServiceList(ServiceInfo[] serviceInfoArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateServiceList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_dabtuner.packServiceInfoArray(buffer, serviceInfoArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIDABTunerListener)this.yyDestService).updateServiceList(serviceInfoArray, n);
    }

    public void updateComponentList(ComponentInfo[] componentInfoArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateComponentList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_dabtuner.packComponentInfoArray(buffer, componentInfoArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIDABTunerListener)this.yyDestService).updateComponentList(componentInfoArray, n);
    }

    public void updateDataServiceList(DataServiceInfo[] dataServiceInfoArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDataServiceList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_dabtuner.packDataServiceInfoArray(buffer, dataServiceInfoArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIDABTunerListener)this.yyDestService).updateDataServiceList(dataServiceInfoArray, n);
    }

    public void updateFrequencyList(FrequencyInfo[] frequencyInfoArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateFrequencyList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_dabtuner.packFrequencyInfoArray(buffer, frequencyInfoArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIDABTunerListener)this.yyDestService).updateFrequencyList(frequencyInfoArray, n);
    }

    public void updateRadioText(RadioText radioText, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRadioText");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_dabtuner.packRadioText(buffer, radioText);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIDABTunerListener)this.yyDestService).updateRadioText(radioText, n);
    }

    public void updateSyncStatus(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSyncStatus");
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
        ((DSIDABTunerListener)this.yyDestService).updateSyncStatus(n, n2);
    }

    public void updateQuality(short s, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateQuality");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIDABTunerListener)this.yyDestService).updateQuality(s, n);
    }

    public void updateDRCSwitchStatus(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDRCSwitchStatus");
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
        ((DSIDABTunerListener)this.yyDestService).updateDRCSwitchStatus(bl, n);
    }

    public void updateLinkingSwitchStatus(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateLinkingSwitchStatus");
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
        ((DSIDABTunerListener)this.yyDestService).updateLinkingSwitchStatus(n, n2);
    }

    public void updateFrequencyTableSwitchStatus(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateFrequencyTableSwitchStatus");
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
        ((DSIDABTunerListener)this.yyDestService).updateFrequencyTableSwitchStatus(n, n2);
    }

    public void updateAnnouncementFilterSwitchStatus(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAnnouncementFilterSwitchStatus");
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
        ((DSIDABTunerListener)this.yyDestService).updateAnnouncementFilterSwitchStatus(n, n2);
    }

    public void updateAnnouncementStatus(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAnnouncementStatus");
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
        ((DSIDABTunerListener)this.yyDestService).updateAnnouncementStatus(n, n2);
    }

    public void updateLinkingStatus(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateLinkingStatus");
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
        ((DSIDABTunerListener)this.yyDestService).updateLinkingStatus(n, n2);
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
        ((DSIDABTunerListener)this.yyDestService).updateLinkingUsageStatus(n, n2);
    }

    public void updateAudioStatus(AudioStatus audioStatus, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAudioStatus");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_dabtuner.packAudioStatus(buffer, audioStatus);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIDABTunerListener)this.yyDestService).updateAudioStatus(audioStatus, n);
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
        ((DSIDABTunerListener)this.yyDestService).updateDetectedDevice(n, n2);
    }

    public void updateQualityInfo(String string, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateQualityInfo");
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
        ((DSIDABTunerListener)this.yyDestService).updateQualityInfo(string, n);
    }

    public void selectServiceStatus(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "selectServiceStatus");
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
        ((DSIDABTunerListener)this.yyDestService).selectServiceStatus(n);
    }

    public void seekServiceStatus(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "seekServiceStatus");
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
        ((DSIDABTunerListener)this.yyDestService).seekServiceStatus(n);
    }

    public void tuneEnsembleStatus(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "tuneEnsembleStatus");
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
        ((DSIDABTunerListener)this.yyDestService).tuneEnsembleStatus(n);
    }

    public void selectDataServiceStatus(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "selectDataServiceStatus");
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
        ((DSIDABTunerListener)this.yyDestService).selectDataServiceStatus(n);
    }

}

