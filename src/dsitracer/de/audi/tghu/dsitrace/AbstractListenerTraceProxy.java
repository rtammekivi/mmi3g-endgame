/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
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
import org.dsi.ifc.base.DSIListener;

public abstract class AbstractListenerTraceProxy
extends AbstractTraceProxy
implements IDSIListenerFacade {
    public static final int YY_NO_SERVICE_INSTANCE_ID = -1000;
    protected String YY_NAME = org.dsi.ifc.base.DSIListener.class.getName();
    protected int yyUuid = -1;

    public AbstractListenerTraceProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
    }

    protected AbstractListenerTraceProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, -1000, (Object)dSIListener, n);
    }

    protected void yySetTypeName(String string) {
        this.YY_NAME = string;
    }

    public int yyGetUUID() {
        return this.yyUuid;
    }

    public DSIListener yyGetListenerObject() {
        return (DSIListener)this.yyDestService;
    }

    public String yyGetListenerType() {
        return this.YY_NAME;
    }

    public boolean yyIsRegisteredService() {
        return this.yyInstanceId != -1000;
    }

    protected Buffer yyNewBufferFor(String string, String string2) {
        long l = System.currentTimeMillis();
        Buffer buffer = new Buffer();
        buffer.append(Integer.toString(this.yyUuid));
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
        return new BinaryTraceEvent(this.yyUuid, n, l);
    }

    public String toString() {
        int n = this.yyTraceMode;
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append(this.getClass().getName());
        stringBuffer.append(" listenerUUID=" + this.yyUuid);
        if (this.yyIsRegisteredService()) {
            stringBuffer.append(" serviceInstanceId=" + this.yyInstanceId);
        }
        if (n >= 0 && n <= 2) {
            stringBuffer.append(" traceMode=" + TraceConfigurator.Settings.VALUES[n]);
        } else {
            stringBuffer.append(" traceMode=" + n);
        }
        return stringBuffer.toString();
    }

    public void asyncException(int n, String string, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "asyncException");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIListener)this.yyDestService).asyncException(n, string, n2);
    }

}

