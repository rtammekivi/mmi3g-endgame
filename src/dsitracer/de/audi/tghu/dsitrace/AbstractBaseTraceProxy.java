/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIBase
 *  org.dsi.ifc.base.DSIFatalException
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.base.DSINonFatalException
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractTraceProxy;
import de.audi.tghu.dsitrace.BinaryTraceEvent;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.IDSIListenerFacade;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TraceConfigurator;
import de.audi.tghu.dsitrace.TransportUtils;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;

public abstract class AbstractBaseTraceProxy
extends AbstractTraceProxy {
    protected String YY_NAME = org.dsi.ifc.base.DSIBase.class.getName();

    public AbstractBaseTraceProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
    }

    public AbstractBaseTraceProxy(ITraceRegistry iTraceRegistry, int n, Object object, int n2) {
        super(iTraceRegistry, n, object, n2);
    }

    protected void yySetTypeName(String string) {
        this.YY_NAME = string;
    }

    protected Buffer yyNewBufferFor(String string, String string2) {
        long l = System.currentTimeMillis();
        Buffer buffer = new Buffer();
        buffer.append(Integer.toString(this.yyInstanceId));
        buffer.append("#");
        buffer.append(string);
        buffer.append("#");
        buffer.append(string2);
        buffer.append("#");
        buffer.append(Long.toString(l));
        return buffer;
    }

    protected BinaryTraceEvent yyNewBinaryEventFor(int n) {
        long l = System.currentTimeMillis();
        return new BinaryTraceEvent(this.yyInstanceId, n, l);
    }

    public String getName() {
        return ((DSIBase)this.yyDestService).getName();
    }

    public String getServiceAdapterVersion() {
        return ((DSIBase)this.yyDestService).getServiceAdapterVersion();
    }

    public String toString() {
        int n = this.yyTraceMode;
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append(this.getClass().getName());
        stringBuffer.append(" serviceInstanceId=" + this.yyInstanceId);
        if (n >= 0 && n <= 2) {
            stringBuffer.append(" traceMode=" + TraceConfigurator.Settings.VALUES[n]);
        } else {
            stringBuffer.append(" traceMode=" + n);
        }
        return stringBuffer.toString();
    }

    protected abstract IDSIListenerFacade yyGetListenerFacade(DSIListener var1);

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        DSIListener dSIListener2 = dSIListener;
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                IDSIListenerFacade iDSIListenerFacade = this.yyGetListenerFacade(dSIListener);
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setNotification");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShortArray(buffer, sArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, iDSIListenerFacade.yyGetUUID());
                }
                this.yyAppend(buffer);
                dSIListener2 = iDSIListenerFacade;
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBase)this.yyDestService).setNotification(sArray, dSIListener2);
    }

    public void setNotification(short s, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        DSIListener dSIListener2 = dSIListener;
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                IDSIListenerFacade iDSIListenerFacade = this.yyGetListenerFacade(dSIListener);
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setNotification");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, iDSIListenerFacade.yyGetUUID());
                }
                this.yyAppend(buffer);
                dSIListener2 = iDSIListenerFacade;
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBase)this.yyDestService).setNotification(s, dSIListener2);
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        DSIListener dSIListener2 = dSIListener;
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                IDSIListenerFacade iDSIListenerFacade = this.yyGetListenerFacade(dSIListener);
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setNotification");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, iDSIListenerFacade.yyGetUUID());
                }
                this.yyAppend(buffer);
                dSIListener2 = iDSIListenerFacade;
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBase)this.yyDestService).setNotification(dSIListener2);
    }

    public void clearNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        DSIListener dSIListener2 = dSIListener;
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                IDSIListenerFacade iDSIListenerFacade = this.yyGetListenerFacade(dSIListener);
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "clearNotification");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShortArray(buffer, sArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, iDSIListenerFacade.yyGetUUID());
                }
                this.yyAppend(buffer);
                dSIListener2 = iDSIListenerFacade;
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBase)this.yyDestService).clearNotification(sArray, dSIListener2);
    }

    public void clearNotification(short s, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        DSIListener dSIListener2 = dSIListener;
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                IDSIListenerFacade iDSIListenerFacade = this.yyGetListenerFacade(dSIListener);
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "clearNotification");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, iDSIListenerFacade.yyGetUUID());
                }
                this.yyAppend(buffer);
                dSIListener2 = iDSIListenerFacade;
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBase)this.yyDestService).clearNotification(s, dSIListener2);
    }

    public void clearNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        DSIListener dSIListener2 = dSIListener;
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                IDSIListenerFacade iDSIListenerFacade = this.yyGetListenerFacade(dSIListener);
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "clearNotification");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, iDSIListenerFacade.yyGetUUID());
                }
                this.yyAppend(buffer);
                dSIListener2 = iDSIListenerFacade;
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIBase)this.yyDestService).clearNotification(dSIListener2);
    }

}

