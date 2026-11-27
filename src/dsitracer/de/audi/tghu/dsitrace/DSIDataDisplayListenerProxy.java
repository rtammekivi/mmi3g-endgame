/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.datadisplay.CFrameStatus
 *  org.dsi.ifc.datadisplay.CVersion
 *  org.dsi.ifc.datadisplay.DSIDataDisplayListener
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_datadisplay;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.datadisplay.CFrameStatus;
import org.dsi.ifc.datadisplay.CVersion;
import org.dsi.ifc.datadisplay.DSIDataDisplayListener;

public final class DSIDataDisplayListenerProxy
extends AbstractListenerTraceProxy
implements DSIDataDisplayListener {

    public DSIDataDisplayListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.datadisplay.DSIDataDisplayListener.class.getName());
    }

    public DSIDataDisplayListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.datadisplay.DSIDataDisplayListener.class.getName());
    }

    public void updateCombiState(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCombiState");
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
        ((DSIDataDisplayListener)this.yyDestService).updateCombiState(n, n2);
    }

    public void updateCombiVersion(CVersion cVersion, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCombiVersion");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_datadisplay.packCVersion(buffer, cVersion);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIDataDisplayListener)this.yyDestService).updateCombiVersion(cVersion, n);
    }

    public void updateNumOfStateLines(byte by, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateNumOfStateLines");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packByte(buffer, by);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIDataDisplayListener)this.yyDestService).updateNumOfStateLines(by, n);
    }

    public void updateNumOfListLines(byte by, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateNumOfListLines");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packByte(buffer, by);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIDataDisplayListener)this.yyDestService).updateNumOfListLines(by, n);
    }

    public void updateStateLineFrame(CFrameStatus cFrameStatus, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateStateLineFrame");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_datadisplay.packCFrameStatus(buffer, cFrameStatus);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIDataDisplayListener)this.yyDestService).updateStateLineFrame(cFrameStatus, n);
    }

    public void updateListFrame(CFrameStatus cFrameStatus, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateListFrame");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_datadisplay.packCFrameStatus(buffer, cFrameStatus);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIDataDisplayListener)this.yyDestService).updateListFrame(cFrameStatus, n);
    }

    public void updateRouteGuidanceFrame(CFrameStatus cFrameStatus, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRouteGuidanceFrame");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_datadisplay.packCFrameStatus(buffer, cFrameStatus);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIDataDisplayListener)this.yyDestService).updateRouteGuidanceFrame(cFrameStatus, n);
    }

    public void frameState(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "frameState");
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
        ((DSIDataDisplayListener)this.yyDestService).frameState(n);
    }

}

