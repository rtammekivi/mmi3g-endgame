/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.timtuner.DSITIMTunerListener
 *  org.dsi.ifc.timtuner.TIMMemoUsage
 *  org.dsi.ifc.timtuner.TIMMessage
 *  org.dsi.ifc.timtuner.TIMRecordingSettings
 *  org.dsi.ifc.timtuner.TIMStatus
 *  org.dsi.ifc.timtuner.TIMTimer
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_timtuner;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.timtuner.DSITIMTunerListener;
import org.dsi.ifc.timtuner.TIMMemoUsage;
import org.dsi.ifc.timtuner.TIMMessage;
import org.dsi.ifc.timtuner.TIMRecordingSettings;
import org.dsi.ifc.timtuner.TIMStatus;
import org.dsi.ifc.timtuner.TIMTimer;

public final class DSITIMTunerListenerProxy
extends AbstractListenerTraceProxy
implements DSITIMTunerListener {

    public DSITIMTunerListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.timtuner.DSITIMTunerListener.class.getName());
    }

    public DSITIMTunerListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.timtuner.DSITIMTunerListener.class.getName());
    }

    public void updateTIMMessageList(TIMMessage[] tIMMessageArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateTIMMessageList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_timtuner.packTIMMessageArray(buffer, tIMMessageArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITIMTunerListener)this.yyDestService).updateTIMMessageList(tIMMessageArray, n);
    }

    public void updateTIMTimerList(TIMTimer[] tIMTimerArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateTIMTimerList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_timtuner.packTIMTimerArray(buffer, tIMTimerArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITIMTunerListener)this.yyDestService).updateTIMTimerList(tIMTimerArray, n);
    }

    public void updateTIMStatus(TIMStatus tIMStatus, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateTIMStatus");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_timtuner.packTIMStatus(buffer, tIMStatus);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITIMTunerListener)this.yyDestService).updateTIMStatus(tIMStatus, n);
    }

    public void updateTIMMemoUsage(TIMMemoUsage tIMMemoUsage, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateTIMMemoUsage");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_timtuner.packTIMMemoUsage(buffer, tIMMemoUsage);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITIMTunerListener)this.yyDestService).updateTIMMemoUsage(tIMMemoUsage, n);
    }

    public void updateTIMAvailable(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateTIMAvailable");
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
        ((DSITIMTunerListener)this.yyDestService).updateTIMAvailable(n, n2);
    }

    public void updateTIMRecordingSettings(TIMRecordingSettings tIMRecordingSettings, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateTIMRecordingSettings");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_timtuner.packTIMRecordingSettings(buffer, tIMRecordingSettings);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITIMTunerListener)this.yyDestService).updateTIMRecordingSettings(tIMRecordingSettings, n);
    }

    public void playback(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "playback");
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
        ((DSITIMTunerListener)this.yyDestService).playback(n);
    }

}

