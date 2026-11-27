/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.phonoconv.DSIPhonoConvListener
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.phonoconv.DSIPhonoConvListener;

public final class DSIPhonoConvListenerProxy
extends AbstractListenerTraceProxy
implements DSIPhonoConvListener {

    public DSIPhonoConvListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.phonoconv.DSIPhonoConvListener.class.getName());
    }

    public DSIPhonoConvListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.phonoconv.DSIPhonoConvListener.class.getName());
    }

    public void kanjiToPinYinResult(String string, String string2, String string3, String string4) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "kanjiToPinYinResult");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string2);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string3);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string4);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIPhonoConvListener)this.yyDestService).kanjiToPinYinResult(string, string2, string3, string4);
    }

}

