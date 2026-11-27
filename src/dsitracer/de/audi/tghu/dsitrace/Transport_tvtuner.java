/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.tvtuner.EPGFullInfo
 *  org.dsi.ifc.tvtuner.EPGFullProgramInfo
 *  org.dsi.ifc.tvtuner.EPGShortInfo
 *  org.dsi.ifc.tvtuner.EPGShortProgramInfo
 *  org.dsi.ifc.tvtuner.EWSInfo
 *  org.dsi.ifc.tvtuner.EWSTime
 *  org.dsi.ifc.tvtuner.ProgramInfo
 *  org.dsi.ifc.tvtuner.ServiceInfo
 *  org.dsi.ifc.tvtuner.Time
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.tvtuner.EPGFullInfo;
import org.dsi.ifc.tvtuner.EPGFullProgramInfo;
import org.dsi.ifc.tvtuner.EPGShortInfo;
import org.dsi.ifc.tvtuner.EPGShortProgramInfo;
import org.dsi.ifc.tvtuner.EWSInfo;
import org.dsi.ifc.tvtuner.EWSTime;
import org.dsi.ifc.tvtuner.ProgramInfo;
import org.dsi.ifc.tvtuner.ServiceInfo;
import org.dsi.ifc.tvtuner.Time;

public final class Transport_tvtuner
extends TransportUtils {

    public static void packEPGFullInfo(Buffer buffer, EPGFullInfo ePGFullInfo) {
        if (ePGFullInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tvtuner.EPGFullInfo.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(ePGFullInfo.id));
        buffer.append(":");
        buffer.append(Integer.toString(ePGFullInfo.tvtype));
        buffer.append(":");
        Transport_tvtuner.packEPGFullProgramInfo(buffer, ePGFullInfo.NowProgramInfo);
        buffer.append(":");
        Transport_tvtuner.packEPGFullProgramInfo(buffer, ePGFullInfo.NextProgramInfo);
        buffer.append("}");
    }

    public static void packEPGFullInfoArray(Buffer buffer, EPGFullInfo[] ePGFullInfoArray) {
        if (ePGFullInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tvtuner.EPGFullInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < ePGFullInfoArray.length; ++i) {
            buffer.append(":");
            Transport_tvtuner.packEPGFullInfo(buffer, ePGFullInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packEPGFullProgramInfo(Buffer buffer, EPGFullProgramInfo ePGFullProgramInfo) {
        if (ePGFullProgramInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tvtuner.EPGFullProgramInfo.class.getName());
        buffer.append(":");
        Transport_tvtuner.packEPGShortProgramInfo(buffer, ePGFullProgramInfo.shortInfo);
        buffer.append(":");
        buffer.append(Integer.toString(ePGFullProgramInfo.contentGroup));
        buffer.append(":");
        buffer.append(Short.toString(ePGFullProgramInfo.contentDetail));
        buffer.append(":");
        buffer.append(Short.toString(ePGFullProgramInfo.parentalRating));
        buffer.append(":");
        buffer.append(Integer.toString(ePGFullProgramInfo.payTVMode));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(ePGFullProgramInfo.epgPage1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(ePGFullProgramInfo.epgPage2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(ePGFullProgramInfo.epgPage3));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(ePGFullProgramInfo.epgPage4));
        buffer.append("}");
    }

    public static void packEPGFullProgramInfoArray(Buffer buffer, EPGFullProgramInfo[] ePGFullProgramInfoArray) {
        if (ePGFullProgramInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tvtuner.EPGFullProgramInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < ePGFullProgramInfoArray.length; ++i) {
            buffer.append(":");
            Transport_tvtuner.packEPGFullProgramInfo(buffer, ePGFullProgramInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packEPGShortInfo(Buffer buffer, EPGShortInfo ePGShortInfo) {
        if (ePGShortInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tvtuner.EPGShortInfo.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(ePGShortInfo.id));
        buffer.append(":");
        buffer.append(Integer.toString(ePGShortInfo.tvtype));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(ePGShortInfo.stationName));
        buffer.append(":");
        Transport_tvtuner.packEPGShortProgramInfo(buffer, ePGShortInfo.NowProgramInfo);
        buffer.append(":");
        Transport_tvtuner.packEPGShortProgramInfo(buffer, ePGShortInfo.NextProgramInfo);
        buffer.append("}");
    }

    public static void packEPGShortInfoArray(Buffer buffer, EPGShortInfo[] ePGShortInfoArray) {
        if (ePGShortInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tvtuner.EPGShortInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < ePGShortInfoArray.length; ++i) {
            buffer.append(":");
            Transport_tvtuner.packEPGShortInfo(buffer, ePGShortInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packEPGShortProgramInfo(Buffer buffer, EPGShortProgramInfo ePGShortProgramInfo) {
        if (ePGShortProgramInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tvtuner.EPGShortProgramInfo.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(ePGShortProgramInfo.programInfo));
        buffer.append(":");
        Transport_tvtuner.packTime(buffer, ePGShortProgramInfo.startTime);
        buffer.append(":");
        Transport_tvtuner.packTime(buffer, ePGShortProgramInfo.endTime);
        buffer.append("}");
    }

    public static void packEPGShortProgramInfoArray(Buffer buffer, EPGShortProgramInfo[] ePGShortProgramInfoArray) {
        if (ePGShortProgramInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tvtuner.EPGShortProgramInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < ePGShortProgramInfoArray.length; ++i) {
            buffer.append(":");
            Transport_tvtuner.packEPGShortProgramInfo(buffer, ePGShortProgramInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packEWSInfo(Buffer buffer, EWSInfo eWSInfo) {
        if (eWSInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tvtuner.EWSInfo.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(eWSInfo.id));
        buffer.append(":");
        Transport_tvtuner.packEWSTime(buffer, eWSInfo.warningTime);
        buffer.append(":");
        buffer.append(Integer.toString(eWSInfo.warningType));
        buffer.append(":");
        buffer.append(Integer.toString(eWSInfo.affectedArea));
        buffer.append(":");
        TransportUtils.packShortArray(buffer, eWSInfo.areaCodeList);
        buffer.append("}");
    }

    public static void packEWSInfoArray(Buffer buffer, EWSInfo[] eWSInfoArray) {
        if (eWSInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tvtuner.EWSInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < eWSInfoArray.length; ++i) {
            buffer.append(":");
            Transport_tvtuner.packEWSInfo(buffer, eWSInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packEWSTime(Buffer buffer, EWSTime eWSTime) {
        if (eWSTime == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tvtuner.EWSTime.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(eWSTime.Hour));
        buffer.append(":");
        buffer.append(Short.toString(eWSTime.Minute));
        buffer.append(":");
        buffer.append(Short.toString(eWSTime.Second));
        buffer.append("}");
    }

    public static void packEWSTimeArray(Buffer buffer, EWSTime[] eWSTimeArray) {
        if (eWSTimeArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tvtuner.EWSTime.class.getName());
        buffer.append("[]");
        for (int i = 0; i < eWSTimeArray.length; ++i) {
            buffer.append(":");
            Transport_tvtuner.packEWSTime(buffer, eWSTimeArray[i]);
        }
        buffer.append("}");
    }

    public static void packProgramInfo(Buffer buffer, ProgramInfo programInfo) {
        if (programInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tvtuner.ProgramInfo.class.getName());
        buffer.append(":");
        Transport_tvtuner.packServiceInfo(buffer, programInfo.serviceInfo);
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(programInfo.channelName));
        buffer.append(":");
        buffer.append(Integer.toString(programInfo.videoFormat));
        buffer.append(":");
        buffer.append(Short.toString(programInfo.availableAudioFormat));
        buffer.append(":");
        buffer.append(Integer.toString(programInfo.selectedAudioFormat));
        buffer.append(":");
        buffer.append(Integer.toString(programInfo.epgFlag));
        buffer.append(":");
        buffer.append(Integer.toString(programInfo.ttFlag));
        buffer.append(":");
        buffer.append(Integer.toString(programInfo.databroadcastFlag1));
        buffer.append(":");
        buffer.append(Integer.toString(programInfo.databroadcastFlag2));
        buffer.append(":");
        buffer.append(Integer.toString(programInfo.databroadcastFlag3));
        buffer.append(":");
        buffer.append(Integer.toString(programInfo.announcement));
        buffer.append(":");
        buffer.append(Integer.toString(programInfo.payTVMode));
        buffer.append(":");
        buffer.append(Integer.toString(programInfo.casInfo));
        buffer.append(":");
        buffer.append(Integer.toString(programInfo.contentGroup));
        buffer.append(":");
        buffer.append(Short.toString(programInfo.contentDetail));
        buffer.append(":");
        buffer.append(Short.toString(programInfo.parentalRating));
        buffer.append(":");
        Transport_tvtuner.packTime(buffer, programInfo.nowStartTime);
        buffer.append(":");
        Transport_tvtuner.packTime(buffer, programInfo.nowEndTime);
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(programInfo.epgQuickInfo));
        buffer.append("}");
    }

    public static void packProgramInfoArray(Buffer buffer, ProgramInfo[] programInfoArray) {
        if (programInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tvtuner.ProgramInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < programInfoArray.length; ++i) {
            buffer.append(":");
            Transport_tvtuner.packProgramInfo(buffer, programInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packServiceInfo(Buffer buffer, ServiceInfo serviceInfo) {
        if (serviceInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tvtuner.ServiceInfo.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(serviceInfo.name));
        buffer.append(":");
        buffer.append(Long.toString(serviceInfo.id));
        buffer.append(":");
        buffer.append(Integer.toString(serviceInfo.tvtype));
        buffer.append(":");
        buffer.append(Integer.toString(serviceInfo.normArea));
        buffer.append("}");
    }

    public static void packServiceInfoArray(Buffer buffer, ServiceInfo[] serviceInfoArray) {
        if (serviceInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tvtuner.ServiceInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < serviceInfoArray.length; ++i) {
            buffer.append(":");
            Transport_tvtuner.packServiceInfo(buffer, serviceInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packTime(Buffer buffer, Time time) {
        if (time == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tvtuner.Time.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(time.Hour));
        buffer.append(":");
        buffer.append(Short.toString(time.Minute));
        buffer.append("}");
    }

    public static void packTimeArray(Buffer buffer, Time[] timeArray) {
        if (timeArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.tvtuner.Time.class.getName());
        buffer.append("[]");
        for (int i = 0; i < timeArray.length; ++i) {
            buffer.append(":");
            Transport_tvtuner.packTime(buffer, timeArray[i]);
        }
        buffer.append("}");
    }

}

