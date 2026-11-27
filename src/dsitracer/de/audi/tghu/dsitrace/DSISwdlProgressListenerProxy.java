/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.swdlprogress.DSISwdlProgressListener
 *  org.dsi.ifc.swdlprogress.DeviceOverviewProgress
 *  org.dsi.ifc.swdlprogress.GeneralProgress
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_swdlprogress;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.swdlprogress.DSISwdlProgressListener;
import org.dsi.ifc.swdlprogress.DeviceOverviewProgress;
import org.dsi.ifc.swdlprogress.GeneralProgress;

public final class DSISwdlProgressListenerProxy
extends AbstractListenerTraceProxy
implements DSISwdlProgressListener {

    public DSISwdlProgressListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.swdlprogress.DSISwdlProgressListener.class.getName());
    }

    public DSISwdlProgressListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.swdlprogress.DSISwdlProgressListener.class.getName());
    }

    public void updateGeneralProgress(GeneralProgress generalProgress, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateGeneralProgress");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_swdlprogress.packGeneralProgress(buffer, generalProgress);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlProgressListener)this.yyDestService).updateGeneralProgress(generalProgress, n);
    }

    public void updateDevicesOverviewProgress(DeviceOverviewProgress[] deviceOverviewProgressArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDevicesOverviewProgress");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_swdlprogress.packDeviceOverviewProgressArray(buffer, deviceOverviewProgressArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlProgressListener)this.yyDestService).updateDevicesOverviewProgress(deviceOverviewProgressArray, n);
    }

    public void updateTriggerPanel(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateTriggerPanel");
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
        ((DSISwdlProgressListener)this.yyDestService).updateTriggerPanel(n, n2);
    }

    public void updateLostDevices(String[] stringArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateLostDevices");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packStringArray(buffer, stringArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlProgressListener)this.yyDestService).updateLostDevices(stringArray, n);
    }

    public void updateOverviewStatus(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateOverviewStatus");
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
        ((DSISwdlProgressListener)this.yyDestService).updateOverviewStatus(n, n2);
    }

    public void updateActiveDevices(String[] stringArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateActiveDevices");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packStringArray(buffer, stringArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlProgressListener)this.yyDestService).updateActiveDevices(stringArray, n);
    }

    public void getStaticProgressDetails(int n, int n2, short s, String string) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getStaticProgressDetails");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlProgressListener)this.yyDestService).getStaticProgressDetails(n, n2, s, string);
    }

    public void getDynamicProgressDetails(int n, byte by, String string) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getDynamicProgressDetails");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packByte(buffer, by);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlProgressListener)this.yyDestService).getDynamicProgressDetails(n, by, string);
    }

    public void indicatePopUp(int n, String string, byte by, int n2, int n3, String string2) {
        int n4 = this.yyTraceMode;
        if (n4 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "indicatePopUp");
                if (n4 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packByte(buffer, by);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n3);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlProgressListener)this.yyDestService).indicatePopUp(n, string, by, n2, n3, string2);
    }

    public void indicateDismissPopUp(int n, String string) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "indicateDismissPopUp");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlProgressListener)this.yyDestService).indicateDismissPopUp(n, string);
    }

}

