/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.tmc.DSITmcListener
 *  org.dsi.ifc.tmc.TmcMessageExt
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_tmc;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.tmc.DSITmcListener;
import org.dsi.ifc.tmc.TmcMessageExt;

public final class DSITmcListenerProxy
extends AbstractListenerTraceProxy
implements DSITmcListener {

    public DSITmcListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.tmc.DSITmcListener.class.getName());
    }

    public DSITmcListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.tmc.DSITmcListener.class.getName());
    }

    public void updateEventsOnRoute(long l, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateEventsOnRoute");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITmcListener)this.yyDestService).updateEventsOnRoute(l, n);
    }

    public void updateEventsTotal(long l, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateEventsTotal");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITmcListener)this.yyDestService).updateEventsTotal(l, n);
    }

    public void updateLocationTableAvailable(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateLocationTableAvailable");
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
        ((DSITmcListener)this.yyDestService).updateLocationTableAvailable(bl, n);
    }

    public void updateEtcLanguage(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateEtcLanguage");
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
        ((DSITmcListener)this.yyDestService).updateEtcLanguage(n, n2);
    }

    public void tmcState(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "tmcState");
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
        ((DSITmcListener)this.yyDestService).tmcState(n, n2);
    }

    public void updateIsEngineeringMode(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateIsEngineeringMode");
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
        ((DSITmcListener)this.yyDestService).updateIsEngineeringMode(bl, n);
    }

    public void updateCurrentLanguage(String string, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCurrentLanguage");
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
        ((DSITmcListener)this.yyDestService).updateCurrentLanguage(string, n);
    }

    public void updateIsTmcProAvailable(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateIsTmcProAvailable");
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
        ((DSITmcListener)this.yyDestService).updateIsTmcProAvailable(bl, n);
    }

    public void phonemesForTmcMsg(String string, String string2, String string3, String string4, String string5) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "phonemesForTmcMsg");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string2);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string3);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string4);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string5);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITmcListener)this.yyDestService).phonemesForTmcMsg(string, string2, string3, string4, string5);
    }

    public void windowChange(long l) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "windowChange");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITmcListener)this.yyDestService).windowChange(l);
    }

    public void tmcWindowOne(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "tmcWindowOne");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_tmc.packTmcMessageExtArray(buffer, tmcMessageExtArray);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITmcListener)this.yyDestService).tmcWindowOne(tmcMessageExtArray, l, n);
    }

    public void tmcWindowTwo(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "tmcWindowTwo");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_tmc.packTmcMessageExtArray(buffer, tmcMessageExtArray);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITmcListener)this.yyDestService).tmcWindowTwo(tmcMessageExtArray, l, n);
    }

    public void tmcWindowThree(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "tmcWindowThree");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_tmc.packTmcMessageExtArray(buffer, tmcMessageExtArray);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITmcListener)this.yyDestService).tmcWindowThree(tmcMessageExtArray, l, n);
    }

}

