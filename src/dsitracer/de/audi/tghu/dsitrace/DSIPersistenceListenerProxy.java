/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.persistence.DSIPersistenceListener
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.persistence.DSIPersistenceListener;

public final class DSIPersistenceListenerProxy
extends AbstractListenerTraceProxy
implements DSIPersistenceListener {

    public DSIPersistenceListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.persistence.DSIPersistenceListener.class.getName());
    }

    public DSIPersistenceListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.persistence.DSIPersistenceListener.class.getName());
    }

    public void updateActiveSQLDatabaseMedium(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateActiveSQLDatabaseMedium");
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
        ((DSIPersistenceListener)this.yyDestService).updateActiveSQLDatabaseMedium(n, n2);
    }

    public void writeInt(int n, long l, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "writeInt");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIPersistenceListener)this.yyDestService).writeInt(n, l, n2);
    }

    public void readInt(int n, long l, int n2, int n3) {
        int n4 = this.yyTraceMode;
        if (n4 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "readInt");
                if (n4 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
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
        ((DSIPersistenceListener)this.yyDestService).readInt(n, l, n2, n3);
    }

    public void writeBuffer(int n, long l, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "writeBuffer");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIPersistenceListener)this.yyDestService).writeBuffer(n, l, n2);
    }

    public void readBuffer(int n, long l, byte[] byArray, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "readBuffer");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packByteArray(buffer, byArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIPersistenceListener)this.yyDestService).readBuffer(n, l, byArray, n2);
    }

    public void writeString(int n, long l, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "writeString");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIPersistenceListener)this.yyDestService).writeString(n, l, n2);
    }

    public void readString(int n, long l, String string, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "readString");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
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
        ((DSIPersistenceListener)this.yyDestService).readString(n, l, string, n2);
    }

    public void writeArray(int n, long l, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "writeArray");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIPersistenceListener)this.yyDestService).writeArray(n, l, n2);
    }

    public void readArray(int n, long l, int[] nArray, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "readArray");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packIntArray(buffer, nArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIPersistenceListener)this.yyDestService).readArray(n, l, nArray, n2);
    }

    public void writeIntSet(int n, long l, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "writeIntSet");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIPersistenceListener)this.yyDestService).writeIntSet(n, l, n2);
    }

    public void readIntSet(int n, long l, int[] nArray, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "readIntSet");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packIntArray(buffer, nArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIPersistenceListener)this.yyDestService).readIntSet(n, l, nArray, n2);
    }

    public void writeStringSet(int n, long l, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "writeStringSet");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIPersistenceListener)this.yyDestService).writeStringSet(n, l, n2);
    }

    public void readStringSet(int n, long l, String[] stringArray, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "readStringSet");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packStringArray(buffer, stringArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIPersistenceListener)this.yyDestService).readStringSet(n, l, stringArray, n2);
    }

    public void getVisibleSystemLanguages(String string) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getVisibleSystemLanguages");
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
        ((DSIPersistenceListener)this.yyDestService).getVisibleSystemLanguages(string);
    }

    public void flushSQLDatabase(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "flushSQLDatabase");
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
        ((DSIPersistenceListener)this.yyDestService).flushSQLDatabase(n);
    }

}

