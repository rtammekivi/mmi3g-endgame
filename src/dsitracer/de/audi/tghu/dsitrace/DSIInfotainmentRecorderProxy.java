/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIFatalException
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.base.DSINonFatalException
 *  org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorder
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractBaseTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.DSIInfotainmentRecorderListenerProxy;
import de.audi.tghu.dsitrace.IDSIListenerFacade;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorder;

public final class DSIInfotainmentRecorderProxy
extends AbstractBaseTraceProxy
implements DSIInfotainmentRecorder {

    public DSIInfotainmentRecorderProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorder.class.getName());
    }

    protected IDSIListenerFacade yyGetListenerFacade(DSIListener dSIListener) {
        IDSIListenerFacade iDSIListenerFacade = this.yyRegistry.getListenerFacade(dSIListener, org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorderListener.class.getName());
        if (iDSIListenerFacade == null) {
            iDSIListenerFacade = new DSIInfotainmentRecorderListenerProxy(this.yyRegistry, dSIListener, this.yyTraceMode);
            this.yyRegistry.registerListenerFacade(iDSIListenerFacade);
        }
        return iDSIListenerFacade;
    }

    public void mMIPanel_LogEntry(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "mMIPanel_LogEntry");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIInfotainmentRecorder)this.yyDestService).mMIPanel_LogEntry(string);
    }

    public void audioManagment_LogEntry(short s, short s2, short s3, short s4, long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "audioManagment_LogEntry");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s2);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s3);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s4);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIInfotainmentRecorder)this.yyDestService).audioManagment_LogEntry(s, s2, s3, s4, l);
    }

    public void keyBd_LogEntry(int n, int n2, int n3) throws DSINonFatalException, DSIFatalException {
        int n4 = this.yyTraceMode;
        if (n4 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "keyBd_LogEntry");
                if (n4 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n3);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIInfotainmentRecorder)this.yyDestService).keyBd_LogEntry(n, n2, n3);
    }

    public void timer_LogEntry(long l, long l2, long l3, long l4, long l5, long l6, String string) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "timer_LogEntry");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l2);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l3);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l4);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l5);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l6);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIInfotainmentRecorder)this.yyDestService).timer_LogEntry(l, l2, l3, l4, l5, l6, string);
    }

    public void memory_LogEntry(long l, long l2) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "memory_LogEntry");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIInfotainmentRecorder)this.yyDestService).memory_LogEntry(l, l2);
    }

    public void onOff_wake_up_reason_LogEntry(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "onOff_wake_up_reason_LogEntry");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIInfotainmentRecorder)this.yyDestService).onOff_wake_up_reason_LogEntry(s);
    }

    public void onOff_last_current_MMI_state_LogEntry(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "onOff_last_current_MMI_state_LogEntry");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIInfotainmentRecorder)this.yyDestService).onOff_last_current_MMI_state_LogEntry(s);
    }

    public void onOff_last_selected_MMI_state_LogEntry(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "onOff_last_selected_MMI_state_LogEntry");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIInfotainmentRecorder)this.yyDestService).onOff_last_selected_MMI_state_LogEntry(s);
    }

    public void onOff_current_MMI_state_LogEntry(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "onOff_current_MMI_state_LogEntry");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIInfotainmentRecorder)this.yyDestService).onOff_current_MMI_state_LogEntry(s);
    }

    public void onOff_selected_MMI_state_LogEntry(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "onOff_selected_MMI_state_LogEntry");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIInfotainmentRecorder)this.yyDestService).onOff_selected_MMI_state_LogEntry(s);
    }

    public void onOff_terminal_S15_state_LogEntry(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "onOff_terminal_S15_state_LogEntry");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIInfotainmentRecorder)this.yyDestService).onOff_terminal_S15_state_LogEntry(s);
    }

    public void onOff_state_transition_LogEntry(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "onOff_state_transition_LogEntry");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIInfotainmentRecorder)this.yyDestService).onOff_state_transition_LogEntry(s);
    }

    public void onOff_shutdown_reason_LogEntry(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "onOff_shutdown_reason_LogEntry");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIInfotainmentRecorder)this.yyDestService).onOff_shutdown_reason_LogEntry(s);
    }

    public void backupTrigger(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "backupTrigger");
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
        ((DSIInfotainmentRecorder)this.yyDestService).backupTrigger(n);
    }

    public void enableTrigger(boolean bl, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "enableTrigger");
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
        ((DSIInfotainmentRecorder)this.yyDestService).enableTrigger(bl, n);
    }

    public void logInit(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "logInit");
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
        ((DSIInfotainmentRecorder)this.yyDestService).logInit(n);
    }

    public void logBackup(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "logBackup");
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
        ((DSIInfotainmentRecorder)this.yyDestService).logBackup(n);
    }

}

