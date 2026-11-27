/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.timtuner.TIMMemoUsage
 *  org.dsi.ifc.timtuner.TIMMessage
 *  org.dsi.ifc.timtuner.TIMRecordingSettings
 *  org.dsi.ifc.timtuner.TIMStatus
 *  org.dsi.ifc.timtuner.TIMTimer
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.timtuner.TIMMemoUsage;
import org.dsi.ifc.timtuner.TIMMessage;
import org.dsi.ifc.timtuner.TIMRecordingSettings;
import org.dsi.ifc.timtuner.TIMStatus;
import org.dsi.ifc.timtuner.TIMTimer;

public final class Transport_timtuner
extends TransportUtils {

    public static void packTIMMemoUsage(Buffer buffer, TIMMemoUsage tIMMemoUsage) {
        if (tIMMemoUsage == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.timtuner.TIMMemoUsage.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(tIMMemoUsage.memoUsage));
        buffer.append(":");
        buffer.append(Short.toString(tIMMemoUsage.freeListRows));
        buffer.append("}");
    }

    public static void packTIMMemoUsageArray(Buffer buffer, TIMMemoUsage[] tIMMemoUsageArray) {
        if (tIMMemoUsageArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.timtuner.TIMMemoUsage.class.getName());
        buffer.append("[]");
        for (int i = 0; i < tIMMemoUsageArray.length; ++i) {
            buffer.append(":");
            Transport_timtuner.packTIMMemoUsage(buffer, tIMMemoUsageArray[i]);
        }
        buffer.append("}");
    }

    public static void packTIMMessage(Buffer buffer, TIMMessage tIMMessage) {
        if (tIMMessage == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.timtuner.TIMMessage.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(tIMMessage.name));
        buffer.append(":");
        buffer.append(Short.toString(tIMMessage.messageID));
        buffer.append(":");
        buffer.append(Short.toString(tIMMessage.lengthSeconds));
        buffer.append(":");
        buffer.append(Short.toString(tIMMessage.lengthMinutes));
        buffer.append(":");
        buffer.append(Short.toString(tIMMessage.recordTimeSeconds));
        buffer.append(":");
        buffer.append(Short.toString(tIMMessage.recordTimeMinutes));
        buffer.append(":");
        buffer.append(Short.toString(tIMMessage.recordTimeHour));
        buffer.append(":");
        buffer.append(Short.toString(tIMMessage.recordTimeDay));
        buffer.append(":");
        buffer.append(Short.toString(tIMMessage.recordTimeMonth));
        buffer.append(":");
        buffer.append(Integer.toString(tIMMessage.recordTimeYear));
        buffer.append("}");
    }

    public static void packTIMMessageArray(Buffer buffer, TIMMessage[] tIMMessageArray) {
        if (tIMMessageArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.timtuner.TIMMessage.class.getName());
        buffer.append("[]");
        for (int i = 0; i < tIMMessageArray.length; ++i) {
            buffer.append(":");
            Transport_timtuner.packTIMMessage(buffer, tIMMessageArray[i]);
        }
        buffer.append("}");
    }

    public static void packTIMRecordingSettings(Buffer buffer, TIMRecordingSettings tIMRecordingSettings) {
        if (tIMRecordingSettings == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.timtuner.TIMRecordingSettings.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(tIMRecordingSettings.numOfRecTimers));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(tIMRecordingSettings.enableRecAfterShutdown));
        buffer.append("}");
    }

    public static void packTIMRecordingSettingsArray(Buffer buffer, TIMRecordingSettings[] tIMRecordingSettingsArray) {
        if (tIMRecordingSettingsArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.timtuner.TIMRecordingSettings.class.getName());
        buffer.append("[]");
        for (int i = 0; i < tIMRecordingSettingsArray.length; ++i) {
            buffer.append(":");
            Transport_timtuner.packTIMRecordingSettings(buffer, tIMRecordingSettingsArray[i]);
        }
        buffer.append("}");
    }

    public static void packTIMStatus(Buffer buffer, TIMStatus tIMStatus) {
        if (tIMStatus == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.timtuner.TIMStatus.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(tIMStatus.status));
        buffer.append(":");
        buffer.append(Integer.toString(tIMStatus.timePosition));
        buffer.append("}");
    }

    public static void packTIMStatusArray(Buffer buffer, TIMStatus[] tIMStatusArray) {
        if (tIMStatusArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.timtuner.TIMStatus.class.getName());
        buffer.append("[]");
        for (int i = 0; i < tIMStatusArray.length; ++i) {
            buffer.append(":");
            Transport_timtuner.packTIMStatus(buffer, tIMStatusArray[i]);
        }
        buffer.append("}");
    }

    public static void packTIMTimer(Buffer buffer, TIMTimer tIMTimer) {
        if (tIMTimer == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.timtuner.TIMTimer.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(tIMTimer.timerID));
        buffer.append(":");
        buffer.append(Short.toString(tIMTimer.timerMinutes));
        buffer.append(":");
        buffer.append(Short.toString(tIMTimer.timerHour));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(tIMTimer.timerActive));
        buffer.append("}");
    }

    public static void packTIMTimerArray(Buffer buffer, TIMTimer[] tIMTimerArray) {
        if (tIMTimerArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.timtuner.TIMTimer.class.getName());
        buffer.append("[]");
        for (int i = 0; i < tIMTimerArray.length; ++i) {
            buffer.append(":");
            Transport_timtuner.packTIMTimer(buffer, tIMTimerArray[i]);
        }
        buffer.append("}");
    }

}

