/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.swdldeviceinfo.DSISwdlDeviceInfoListener
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.swdldeviceinfo.DSISwdlDeviceInfoListener;

public final class DSISwdlDeviceInfoListenerProxy
extends AbstractListenerTraceProxy
implements DSISwdlDeviceInfoListener {

    public DSISwdlDeviceInfoListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.swdldeviceinfo.DSISwdlDeviceInfoListener.class.getName());
    }

    public DSISwdlDeviceInfoListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.swdldeviceinfo.DSISwdlDeviceInfoListener.class.getName());
    }

    public void updateSummaryChanged(String string, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSummaryChanged");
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
        ((DSISwdlDeviceInfoListener)this.yyDestService).updateSummaryChanged(string, n);
    }

    public void getDevices(String[] stringArray, int[] nArray) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getDevices");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packStringArray(buffer, stringArray);
                    buffer.append("|");
                    TransportUtils.packIntArray(buffer, nArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlDeviceInfoListener)this.yyDestService).getDevices(stringArray, nArray);
    }

    public void getModules(String[] stringArray, int[] nArray, short[] sArray) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getModules");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packStringArray(buffer, stringArray);
                    buffer.append("|");
                    TransportUtils.packIntArray(buffer, nArray);
                    buffer.append("|");
                    TransportUtils.packShortArray(buffer, sArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlDeviceInfoListener)this.yyDestService).getModules(stringArray, nArray, sArray);
    }

    public void getLanguages(String[] stringArray, short s, short s2) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getLanguages");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packStringArray(buffer, stringArray);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlDeviceInfoListener)this.yyDestService).getLanguages(stringArray, s, s2);
    }

    public void getErrors(int[] nArray, short[] sArray) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getErrors");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packIntArray(buffer, nArray);
                    buffer.append("|");
                    TransportUtils.packShortArray(buffer, sArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlDeviceInfoListener)this.yyDestService).getErrors(nArray, sArray);
    }

    public void isDataModule(boolean bl) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "isDataModule");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlDeviceInfoListener)this.yyDestService).isDataModule(bl);
    }

    public void isNoExclusiveBoloUpdate(boolean bl) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "isNoExclusiveBoloUpdate");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlDeviceInfoListener)this.yyDestService).isNoExclusiveBoloUpdate(bl);
    }

    public void getVersions(long[] lArray) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getVersions");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLongArray(buffer, lArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlDeviceInfoListener)this.yyDestService).getVersions(lArray);
    }

    public void getTargetVersions(long[] lArray) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getTargetVersions");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLongArray(buffer, lArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlDeviceInfoListener)this.yyDestService).getTargetVersions(lArray);
    }

    public void getAdditionalInfo(int[] nArray) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getAdditionalInfo");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packIntArray(buffer, nArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlDeviceInfoListener)this.yyDestService).getAdditionalInfo(nArray);
    }

    public void getFileNames(String[] stringArray) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getFileNames");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packStringArray(buffer, stringArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlDeviceInfoListener)this.yyDestService).getFileNames(stringArray);
    }

    public void getFileDetails(int n, long l, long l2, long l3, boolean bl, boolean bl2, String string, String string2) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getFileDetails");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l2);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l3);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl2);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlDeviceInfoListener)this.yyDestService).getFileDetails(n, l, l2, l3, bl, bl2, string, string2);
    }

    public void getInfoFilePath(String string, String string2) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getInfoFilePath");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISwdlDeviceInfoListener)this.yyDestService).getInfoFilePath(string, string2);
    }

}

