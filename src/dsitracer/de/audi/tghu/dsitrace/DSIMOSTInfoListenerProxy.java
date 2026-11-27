/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.mostinfo.DSIMOSTInfoListener
 *  org.dsi.ifc.mostinfo.DeviceInfoData
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_mostinfo;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.mostinfo.DSIMOSTInfoListener;
import org.dsi.ifc.mostinfo.DeviceInfoData;

public final class DSIMOSTInfoListenerProxy
extends AbstractListenerTraceProxy
implements DSIMOSTInfoListener {

    public DSIMOSTInfoListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.mostinfo.DSIMOSTInfoListener.class.getName());
    }

    public DSIMOSTInfoListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.mostinfo.DSIMOSTInfoListener.class.getName());
    }

    public void updateMostNodeCount(short s, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateMostNodeCount");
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
        ((DSIMOSTInfoListener)this.yyDestService).updateMostNodeCount(s, n);
    }

    public void updateMostCommunicationState(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateMostCommunicationState");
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
        ((DSIMOSTInfoListener)this.yyDestService).updateMostCommunicationState(n, n2);
    }

    public void updateDeviceInfoData(DeviceInfoData deviceInfoData, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDeviceInfoData");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mostinfo.packDeviceInfoData(buffer, deviceInfoData);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMOSTInfoListener)this.yyDestService).updateDeviceInfoData(deviceInfoData, n);
    }

    public void deviceInfo(int n, int n2, short s, int n3, short[] sArray) {
        int n4 = this.yyTraceMode;
        if (n4 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "deviceInfo");
                if (n4 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n3);
                    buffer.append("|");
                    TransportUtils.packShortArray(buffer, sArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMOSTInfoListener)this.yyDestService).deviceInfo(n, n2, s, n3, sArray);
    }

    public void fBlockList(int n, int n2, int[] nArray) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "fBlockList");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                    buffer.append("|");
                    TransportUtils.packIntArray(buffer, nArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMOSTInfoListener)this.yyDestService).fBlockList(n, n2, nArray);
    }

    public void groupAddress(int n, short s, int n2, int n3) {
        int n4 = this.yyTraceMode;
        if (n4 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "groupAddress");
                if (n4 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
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
        ((DSIMOSTInfoListener)this.yyDestService).groupAddress(n, s, n2, n3);
    }

}

