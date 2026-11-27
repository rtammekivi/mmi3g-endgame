/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.calllists.DSICallListsListener
 *  org.dsi.ifc.calllists.ListEntry
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_calllists;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.calllists.DSICallListsListener;
import org.dsi.ifc.calllists.ListEntry;

public final class DSICallListsListenerProxy
extends AbstractListenerTraceProxy
implements DSICallListsListener {

    public DSICallListsListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.calllists.DSICallListsListener.class.getName());
    }

    public DSICallListsListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.calllists.DSICallListsListener.class.getName());
    }

    public void updateMEDataValidity(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateMEDataValidity");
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
        ((DSICallListsListener)this.yyDestService).updateMEDataValidity(n, n2);
    }

    public void updateLastDialedNumbersHU(ListEntry[] listEntryArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateLastDialedNumbersHU");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_calllists.packListEntryArray(buffer, listEntryArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICallListsListener)this.yyDestService).updateLastDialedNumbersHU(listEntryArray, n);
    }

    public void updateLastDialedNumbersME(ListEntry[] listEntryArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateLastDialedNumbersME");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_calllists.packListEntryArray(buffer, listEntryArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICallListsListener)this.yyDestService).updateLastDialedNumbersME(listEntryArray, n);
    }

    public void updateLastAnsweredNumbersHU(ListEntry[] listEntryArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateLastAnsweredNumbersHU");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_calllists.packListEntryArray(buffer, listEntryArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICallListsListener)this.yyDestService).updateLastAnsweredNumbersHU(listEntryArray, n);
    }

    public void updateLastAnsweredNumbersME(ListEntry[] listEntryArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateLastAnsweredNumbersME");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_calllists.packListEntryArray(buffer, listEntryArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICallListsListener)this.yyDestService).updateLastAnsweredNumbersME(listEntryArray, n);
    }

    public void updateMissedNumbersHU(ListEntry[] listEntryArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateMissedNumbersHU");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_calllists.packListEntryArray(buffer, listEntryArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICallListsListener)this.yyDestService).updateMissedNumbersHU(listEntryArray, n);
    }

    public void updateMissedNumbersME(ListEntry[] listEntryArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateMissedNumbersME");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_calllists.packListEntryArray(buffer, listEntryArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICallListsListener)this.yyDestService).updateMissedNumbersME(listEntryArray, n);
    }

    public void updateMissedCallIndicator(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateMissedCallIndicator");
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
        ((DSICallListsListener)this.yyDestService).updateMissedCallIndicator(n, n2);
    }

    public void updateIsReverted(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateIsReverted");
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
        ((DSICallListsListener)this.yyDestService).updateIsReverted(bl, n);
    }

}

