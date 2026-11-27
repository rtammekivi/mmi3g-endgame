/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.dabtuner.AudioStatus
 *  org.dsi.ifc.dabtuner.ComponentInfo
 *  org.dsi.ifc.dabtuner.DataServiceInfo
 *  org.dsi.ifc.dabtuner.EnsembleInfo
 *  org.dsi.ifc.dabtuner.FrequencyInfo
 *  org.dsi.ifc.dabtuner.RadioText
 *  org.dsi.ifc.dabtuner.ServiceInfo
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.dabtuner.AudioStatus;
import org.dsi.ifc.dabtuner.ComponentInfo;
import org.dsi.ifc.dabtuner.DataServiceInfo;
import org.dsi.ifc.dabtuner.EnsembleInfo;
import org.dsi.ifc.dabtuner.FrequencyInfo;
import org.dsi.ifc.dabtuner.RadioText;
import org.dsi.ifc.dabtuner.ServiceInfo;

public final class Transport_dabtuner
extends TransportUtils {

    public static void packAudioStatus(Buffer buffer, AudioStatus audioStatus) {
        if (audioStatus == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.dabtuner.AudioStatus.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(audioStatus.SID));
        buffer.append(":");
        buffer.append(Integer.toString(audioStatus.SCIDI));
        buffer.append(":");
        buffer.append(Integer.toString(audioStatus.DRCStatus));
        buffer.append(":");
        buffer.append(Integer.toString(audioStatus.MusicSpeech));
        buffer.append(":");
        buffer.append(Integer.toString(audioStatus.AudioMode));
        buffer.append(":");
        buffer.append(Integer.toString(audioStatus.DecodingAlgorithm));
        buffer.append(":");
        buffer.append(Long.toString(audioStatus.AudioBitrate));
        buffer.append(":");
        buffer.append(Integer.toString(audioStatus.OriginalStatus));
        buffer.append(":");
        buffer.append(Integer.toString(audioStatus.CopyrightStatus));
        buffer.append(":");
        buffer.append(Integer.toString(audioStatus.SamplingRate));
        buffer.append("}");
    }

    public static void packAudioStatusArray(Buffer buffer, AudioStatus[] audioStatusArray) {
        if (audioStatusArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.dabtuner.AudioStatus.class.getName());
        buffer.append("[]");
        for (int i = 0; i < audioStatusArray.length; ++i) {
            buffer.append(":");
            Transport_dabtuner.packAudioStatus(buffer, audioStatusArray[i]);
        }
        buffer.append("}");
    }

    public static void packComponentInfo(Buffer buffer, ComponentInfo componentInfo) {
        if (componentInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.dabtuner.ComponentInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(componentInfo.EnsID));
        buffer.append(":");
        buffer.append(Short.toString(componentInfo.EnsECC));
        buffer.append(":");
        buffer.append(Long.toString(componentInfo.SID));
        buffer.append(":");
        buffer.append(Integer.toString(componentInfo.SCIDI));
        buffer.append(":");
        buffer.append(Integer.toString(componentInfo.AbbreviationMatrix));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(componentInfo.ShortName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(componentInfo.FullName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(componentInfo.IsPrimaryService));
        buffer.append("}");
    }

    public static void packComponentInfoArray(Buffer buffer, ComponentInfo[] componentInfoArray) {
        if (componentInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.dabtuner.ComponentInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < componentInfoArray.length; ++i) {
            buffer.append(":");
            Transport_dabtuner.packComponentInfo(buffer, componentInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packDataServiceInfo(Buffer buffer, DataServiceInfo dataServiceInfo) {
        if (dataServiceInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.dabtuner.DataServiceInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(dataServiceInfo.EnsID));
        buffer.append(":");
        buffer.append(Short.toString(dataServiceInfo.EnsECC));
        buffer.append(":");
        buffer.append(Long.toString(dataServiceInfo.SID));
        buffer.append(":");
        buffer.append(Integer.toString(dataServiceInfo.SCIDI));
        buffer.append(":");
        buffer.append(Integer.toString(dataServiceInfo.Type));
        buffer.append(":");
        buffer.append(Integer.toString(dataServiceInfo.ServiceAbbreviationMatrix));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(dataServiceInfo.ServiceShortName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(dataServiceInfo.ServiceFullName));
        buffer.append(":");
        buffer.append(Integer.toString(dataServiceInfo.ComponentAbbreviationMatrix));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(dataServiceInfo.ComponentShortName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(dataServiceInfo.ComponentFullName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(dataServiceInfo.URL));
        buffer.append("}");
    }

    public static void packDataServiceInfoArray(Buffer buffer, DataServiceInfo[] dataServiceInfoArray) {
        if (dataServiceInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.dabtuner.DataServiceInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < dataServiceInfoArray.length; ++i) {
            buffer.append(":");
            Transport_dabtuner.packDataServiceInfo(buffer, dataServiceInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packEnsembleInfo(Buffer buffer, EnsembleInfo ensembleInfo) {
        if (ensembleInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.dabtuner.EnsembleInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(ensembleInfo.EnsID));
        buffer.append(":");
        buffer.append(Short.toString(ensembleInfo.EnsECC));
        buffer.append(":");
        buffer.append(Integer.toString(ensembleInfo.AbbreviationMatrix));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(ensembleInfo.ShortName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(ensembleInfo.FullName));
        buffer.append("}");
    }

    public static void packEnsembleInfoArray(Buffer buffer, EnsembleInfo[] ensembleInfoArray) {
        if (ensembleInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.dabtuner.EnsembleInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < ensembleInfoArray.length; ++i) {
            buffer.append(":");
            Transport_dabtuner.packEnsembleInfo(buffer, ensembleInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packFrequencyInfo(Buffer buffer, FrequencyInfo frequencyInfo) {
        if (frequencyInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.dabtuner.FrequencyInfo.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(frequencyInfo.Frequency));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(frequencyInfo.Label));
        buffer.append("}");
    }

    public static void packFrequencyInfoArray(Buffer buffer, FrequencyInfo[] frequencyInfoArray) {
        if (frequencyInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.dabtuner.FrequencyInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < frequencyInfoArray.length; ++i) {
            buffer.append(":");
            Transport_dabtuner.packFrequencyInfo(buffer, frequencyInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packRadioText(Buffer buffer, RadioText radioText) {
        if (radioText == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.dabtuner.RadioText.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(radioText.EnsID));
        buffer.append(":");
        buffer.append(Short.toString(radioText.EnsECC));
        buffer.append(":");
        buffer.append(Integer.toString(radioText.SID));
        buffer.append(":");
        buffer.append(Integer.toString(radioText.SCIDI));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(radioText.Text));
        buffer.append("}");
    }

    public static void packRadioTextArray(Buffer buffer, RadioText[] radioTextArray) {
        if (radioTextArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.dabtuner.RadioText.class.getName());
        buffer.append("[]");
        for (int i = 0; i < radioTextArray.length; ++i) {
            buffer.append(":");
            Transport_dabtuner.packRadioText(buffer, radioTextArray[i]);
        }
        buffer.append("}");
    }

    public static void packServiceInfo(Buffer buffer, ServiceInfo serviceInfo) {
        if (serviceInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.dabtuner.ServiceInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(serviceInfo.EnsID));
        buffer.append(":");
        buffer.append(Short.toString(serviceInfo.EnsECC));
        buffer.append(":");
        buffer.append(Long.toString(serviceInfo.SID));
        buffer.append(":");
        buffer.append(Integer.toString(serviceInfo.AbbreviationMatrix));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(serviceInfo.ShortName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(serviceInfo.FullName));
        buffer.append(":");
        TransportUtils.packByteArray(buffer, serviceInfo.PTYCodes);
        buffer.append("}");
    }

    public static void packServiceInfoArray(Buffer buffer, ServiceInfo[] serviceInfoArray) {
        if (serviceInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.dabtuner.ServiceInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < serviceInfoArray.length; ++i) {
            buffer.append(":");
            Transport_dabtuner.packServiceInfo(buffer, serviceInfoArray[i]);
        }
        buffer.append("}");
    }

}

