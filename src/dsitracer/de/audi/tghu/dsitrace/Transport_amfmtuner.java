/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.amfmtuner.AdditionalStationInfo
 *  org.dsi.ifc.amfmtuner.HDPSDInfo
 *  org.dsi.ifc.amfmtuner.RadioText
 *  org.dsi.ifc.amfmtuner.Station
 *  org.dsi.ifc.amfmtuner.WavebandInfo
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.amfmtuner.AdditionalStationInfo;
import org.dsi.ifc.amfmtuner.HDPSDInfo;
import org.dsi.ifc.amfmtuner.RadioText;
import org.dsi.ifc.amfmtuner.Station;
import org.dsi.ifc.amfmtuner.WavebandInfo;

public final class Transport_amfmtuner
extends TransportUtils {

    public static void packAdditionalStationInfo(Buffer buffer, AdditionalStationInfo additionalStationInfo) {
        if (additionalStationInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.amfmtuner.AdditionalStationInfo.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(additionalStationInfo.digitalAudioPlaying));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(additionalStationInfo.digitalAudioAvailable));
        buffer.append(":");
        buffer.append(Short.toString(additionalStationInfo.programPlaying));
        buffer.append(":");
        buffer.append(Short.toString(additionalStationInfo.programsAvailable));
        buffer.append(":");
        buffer.append(Short.toString(additionalStationInfo.digitalQuality));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(additionalStationInfo.stationName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(additionalStationInfo.artistName));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(additionalStationInfo.albumTitle));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(additionalStationInfo.songTitle));
        buffer.append("}");
    }

    public static void packAdditionalStationInfoArray(Buffer buffer, AdditionalStationInfo[] additionalStationInfoArray) {
        if (additionalStationInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.amfmtuner.AdditionalStationInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < additionalStationInfoArray.length; ++i) {
            buffer.append(":");
            Transport_amfmtuner.packAdditionalStationInfo(buffer, additionalStationInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packHDPSDInfo(Buffer buffer, HDPSDInfo hDPSDInfo) {
        if (hDPSDInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.amfmtuner.HDPSDInfo.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(hDPSDInfo.genre));
        buffer.append(":");
        buffer.append(Long.toString(hDPSDInfo.language));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(hDPSDInfo.shortDescription));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(hDPSDInfo.contentField));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(hDPSDInfo.price));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(hDPSDInfo.validUntil));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(hDPSDInfo.contactURL));
        buffer.append(":");
        buffer.append(Short.toString(hDPSDInfo.receivedAs));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(hDPSDInfo.nameOfSeller));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(hDPSDInfo.comrDescription));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(hDPSDInfo.mimeType));
        buffer.append(":");
        TransportUtils.packByteArray(buffer, hDPSDInfo.binaryData);
        buffer.append("}");
    }

    public static void packHDPSDInfoArray(Buffer buffer, HDPSDInfo[] hDPSDInfoArray) {
        if (hDPSDInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.amfmtuner.HDPSDInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < hDPSDInfoArray.length; ++i) {
            buffer.append(":");
            Transport_amfmtuner.packHDPSDInfo(buffer, hDPSDInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packRadioText(Buffer buffer, RadioText radioText) {
        if (radioText == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.amfmtuner.RadioText.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(radioText.pi));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(radioText.text));
        buffer.append("}");
    }

    public static void packRadioTextArray(Buffer buffer, RadioText[] radioTextArray) {
        if (radioTextArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.amfmtuner.RadioText.class.getName());
        buffer.append("[]");
        for (int i = 0; i < radioTextArray.length; ++i) {
            buffer.append(":");
            Transport_amfmtuner.packRadioText(buffer, radioTextArray[i]);
        }
        buffer.append("}");
    }

    public static void packStation(Buffer buffer, Station station) {
        if (station == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.amfmtuner.Station.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(station.name));
        buffer.append(":");
        buffer.append(Long.toString(station.frequency));
        buffer.append(":");
        buffer.append(Integer.toString(station.pi));
        buffer.append(":");
        buffer.append(Short.toString(station.receptionQuality));
        buffer.append(":");
        buffer.append(Short.toString(station.ptyCode));
        buffer.append(":");
        buffer.append(Integer.toString(station.waveband));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(station.rds));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(station.tp));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(station.ta));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(station.tmc));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(station.scrollingPS));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(station.hd));
        buffer.append("}");
    }

    public static void packStationArray(Buffer buffer, Station[] stationArray) {
        if (stationArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.amfmtuner.Station.class.getName());
        buffer.append("[]");
        for (int i = 0; i < stationArray.length; ++i) {
            buffer.append(":");
            Transport_amfmtuner.packStation(buffer, stationArray[i]);
        }
        buffer.append("}");
    }

    public static void packWavebandInfo(Buffer buffer, WavebandInfo wavebandInfo) {
        if (wavebandInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.amfmtuner.WavebandInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(wavebandInfo.waveband));
        buffer.append(":");
        buffer.append(Long.toString(wavebandInfo.lowerLimit));
        buffer.append(":");
        buffer.append(Long.toString(wavebandInfo.upperLimit));
        buffer.append(":");
        buffer.append(Long.toString(wavebandInfo.stepWidth));
        buffer.append(":");
        buffer.append(Long.toString(wavebandInfo.multiplier));
        buffer.append("}");
    }

    public static void packWavebandInfoArray(Buffer buffer, WavebandInfo[] wavebandInfoArray) {
        if (wavebandInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.amfmtuner.WavebandInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < wavebandInfoArray.length; ++i) {
            buffer.append(":");
            Transport_amfmtuner.packWavebandInfo(buffer, wavebandInfoArray[i]);
        }
        buffer.append("}");
    }

}

