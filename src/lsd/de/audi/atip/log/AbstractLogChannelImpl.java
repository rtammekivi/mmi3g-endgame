/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.log;

import de.audi.atip.log.LogChannel;
import java.io.ByteArrayOutputStream;

public abstract class AbstractLogChannelImpl
implements LogChannel {
    public String name;
    public int loglevel;
    public static final int FLAG_WIDTH = 3;
    public static final int POS1 = 0;
    public static final int POS2 = 3;
    public static final int POS3 = 6;
    public static final int POS4 = 9;
    public static final int FLAG_NONE = 0;
    public static final int FLAG_LONG = 1;
    public static final int FLAG_OBJECT = 2;
    public static final int FLAG_BOOL_TRUE = 3;
    public static final int FLAG_BOOL_FALSE = 4;
    public static final int FLAG_DOUBLE = 5;
    public static final int FLAG_CHAR = 6;

    public AbstractLogChannelImpl() {
        this.setDefaultConfiguration();
    }

    protected void setDefaultConfiguration() {
        this.loglevel = 0;
    }

    public int getCurrentLogThreshold() {
        return this.loglevel;
    }

    public abstract void log(int var1, ByteArrayOutputStream var2);

    public abstract void log(int var1, String var2, Object var3, Object var4, Object var5, Object var6, long var7, long var9, long var11, int var13, Throwable var14);

    public abstract void log(int var1, int var2, Object var3, Object var4, Object var5, Object var6, long var7, long var9, long var11, int var13, Throwable var14);

    public void log(int n, String string) {
        if (n <= this.loglevel) {
            this.log(n, string, null);
        }
    }

    public void log(int n, int n2) {
        if (n <= this.loglevel) {
            this.log(n, n2, (Throwable)null);
        }
    }

    public void log(int n, String string, long l) {
        if (n <= this.loglevel) {
            this.log(n, string, l, null);
        }
    }

    public void log(int n, int n2, long l) {
        if (n <= this.loglevel) {
            this.log(n, n2, l, null);
        }
    }

    public void log(int n, String string, boolean bl) {
        if (n <= this.loglevel) {
            this.log(n, string, bl, null);
        }
    }

    public void log(int n, int n2, boolean bl) {
        if (n <= this.loglevel) {
            this.log(n, n2, bl, null);
        }
    }

    public void log(int n, String string, boolean bl, boolean bl2) {
        if (n <= this.loglevel) {
            this.log(n, string, bl, bl2, null);
        }
    }

    public void log(int n, int n2, boolean bl, boolean bl2) {
        if (n <= this.loglevel) {
            this.log(n, n2, bl, bl2, null);
        }
    }

    public void log(int n, String string, boolean bl, boolean bl2, boolean bl3) {
        if (n <= this.loglevel) {
            this.log(n, string, bl, bl2, bl3, null);
        }
    }

    public void log(int n, int n2, boolean bl, boolean bl2, boolean bl3) {
        if (n <= this.loglevel) {
            this.log(n, n2, bl, bl2, bl3, null);
        }
    }

    public void log(int n, String string, boolean bl, long l) {
        if (n <= this.loglevel) {
            this.log(n, string, bl, l, null);
        }
    }

    public void log(int n, int n2, boolean bl, long l) {
        if (n <= this.loglevel) {
            this.log(n, n2, bl, l, null);
        }
    }

    public void log(int n, String string, boolean bl, Object object) {
        if (n <= this.loglevel) {
            this.log(n, string, bl, object, null);
        }
    }

    public void log(int n, int n2, boolean bl, Object object) {
        if (n <= this.loglevel) {
            this.log(n, n2, bl, object, null);
        }
    }

    public void log(int n, String string, boolean bl, Object object, Object object2) {
        if (n <= this.loglevel) {
            this.log(n, string, bl, object, object2, null);
        }
    }

    public void log(int n, int n2, boolean bl, Object object, Object object2) {
        if (n <= this.loglevel) {
            this.log(n, n2, bl, object, object2, null);
        }
    }

    public void log(int n, String string, boolean bl, Object object, Object object2, long l) {
        if (n <= this.loglevel) {
            this.log(n, string, bl, object, object2, l, null);
        }
    }

    public void log(int n, int n2, boolean bl, Object object, Object object2, long l) {
        if (n <= this.loglevel) {
            this.log(n, n2, bl, object, object2, l, null);
        }
    }

    public void log(int n, String string, Object object) {
        if (n <= this.loglevel) {
            this.log(n, string, object, null);
        }
    }

    public void log(int n, int n2, Object object) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, null);
        }
    }

    public void log(int n, String string, long l, long l2) {
        if (n <= this.loglevel) {
            this.log(n, string, l, l2, null);
        }
    }

    public void log(int n, int n2, long l, long l2) {
        if (n <= this.loglevel) {
            this.log(n, n2, l, l2, null);
        }
    }

    public void log(int n, String string, Object object, long l) {
        if (n <= this.loglevel) {
            this.log(n, string, object, l, null);
        }
    }

    public void log(int n, int n2, Object object, long l) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, l, null);
        }
    }

    public void log(int n, String string, Object object, double d) {
        if (n <= this.loglevel) {
            this.log(n, string, object, d, null);
        }
    }

    public void log(int n, int n2, Object object, double d) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, d, null);
        }
    }

    public void log(int n, String string, Object object, char c) {
        if (n <= this.loglevel) {
            this.log(n, string, object, c, null);
        }
    }

    public void log(int n, int n2, Object object, char c) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, c, null);
        }
    }

    public void log(int n, String string, long l, long l2, long l3) {
        if (n <= this.loglevel) {
            this.log(n, string, l, l2, l3, null);
        }
    }

    public void log(int n, int n2, long l, long l2, long l3) {
        if (n <= this.loglevel) {
            this.log(n, n2, l, l2, l3, null);
        }
    }

    public void log(int n, String string, Object object, long l, long l2) {
        if (n <= this.loglevel) {
            this.log(n, string, object, l, l2, null);
        }
    }

    public void log(int n, int n2, Object object, long l, long l2) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, l, l2, null);
        }
    }

    public void log(int n, String string, Object object, Object object2) {
        if (n <= this.loglevel) {
            this.log(n, string, object, object2, null);
        }
    }

    public void log(int n, int n2, Object object, Object object2) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, object2, null);
        }
    }

    public void log(int n, String string, Object object, Object object2, Object object3) {
        if (n <= this.loglevel) {
            this.log(n, string, object, object2, object3, null);
        }
    }

    public void log(int n, int n2, Object object, Object object2, Object object3) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, object2, object3, null);
        }
    }

    public void log(int n, String string, Object object, Object object2, Object object3, long l) {
        if (n <= this.loglevel) {
            this.log(n, string, object, object2, object3, l, null);
        }
    }

    public void log(int n, int n2, Object object, Object object2, Object object3, long l) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, object2, object3, l, null);
        }
    }

    public void log(int n, String string, Object object, Object object2, Object object3, Object object4) {
        if (n <= this.loglevel) {
            this.log(n, string, object, object2, object3, object4, null);
        }
    }

    public void log(int n, int n2, Object object, Object object2, Object object3, Object object4) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, object2, object3, object4, null);
        }
    }

    public void log(int n, String string, Object object, Object object2, long l) {
        if (n <= this.loglevel) {
            this.log(n, string, object, object2, l, null);
        }
    }

    public void log(int n, int n2, Object object, Object object2, long l) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, object2, l, null);
        }
    }

    public void log(int n, String string, Object object, Object object2, char c) {
        if (n <= this.loglevel) {
            this.log(n, string, object, object2, c, null);
        }
    }

    public void log(int n, int n2, Object object, Object object2, char c) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, object2, c, null);
        }
    }

    public void log(int n, String string, Object object, Object object2, double d) {
        if (n <= this.loglevel) {
            this.log(n, string, object, object2, d, null);
        }
    }

    public void log(int n, int n2, Object object, Object object2, double d) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, object2, d, null);
        }
    }

    public void log(int n, String string, double d) {
        if (n <= this.loglevel) {
            this.log(n, string, d, null);
        }
    }

    public void log(int n, int n2, double d) {
        if (n <= this.loglevel) {
            this.log(n, n2, d, null);
        }
    }

    public void log(int n, String string, double d, double d2) {
        if (n <= this.loglevel) {
            this.log(n, string, d, d2, null);
        }
    }

    public void log(int n, int n2, double d, double d2) {
        if (n <= this.loglevel) {
            this.log(n, n2, d, d2, null);
        }
    }

    public void log(int n, String string, double d, double d2, double d3) {
        if (n <= this.loglevel) {
            this.log(n, string, d, d2, d3, null);
        }
    }

    public void log(int n, int n2, double d, double d2, double d3) {
        if (n <= this.loglevel) {
            this.log(n, n2, d, d2, d3, null);
        }
    }

    public void log(int n, String string, char c) {
        if (n <= this.loglevel) {
            this.log(n, string, c, null);
        }
    }

    public void log(int n, int n2, char c) {
        if (n <= this.loglevel) {
            this.log(n, n2, c, null);
        }
    }

    public void log(int n, String string, char c, char c2) {
        if (n <= this.loglevel) {
            this.log(n, string, c, c2, null);
        }
    }

    public void log(int n, int n2, char c, char c2) {
        if (n <= this.loglevel) {
            this.log(n, n2, c, c2, null);
        }
    }

    public void log(int n, String string, char c, char c2, char c3) {
        if (n <= this.loglevel) {
            this.log(n, string, c, c2, c3, null);
        }
    }

    public void log(int n, int n2, char c, char c2, char c3) {
        if (n <= this.loglevel) {
            this.log(n, n2, c, c2, c3, null);
        }
    }

    public void log(int n, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, "Exception occured: ", throwable);
        }
    }

    public void log(int n, String string, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, null, null, null, null, 0L, 0L, 0L, 0, throwable);
        }
    }

    public void log(int n, int n2, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, null, null, null, null, 0L, 0L, 0L, 0, throwable);
        }
    }

    public void log(int n, String string, long l, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, null, null, null, null, l, 0L, 0L, 1, throwable);
        }
    }

    public void log(int n, int n2, long l, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, null, null, null, null, l, 0L, 0L, 1, throwable);
        }
    }

    public void log(int n, String string, boolean bl, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, null, null, null, null, 0L, 0L, 0L, bl ? 3 : 4, throwable);
        }
    }

    public void log(int n, int n2, boolean bl, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, null, null, null, null, 0L, 0L, 0L, bl ? 3 : 4, throwable);
        }
    }

    public void log(int n, String string, boolean bl, boolean bl2, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, null, null, null, null, 0L, 0L, 0L, (bl ? 3 : 4) | (bl2 ? 3 : 4) << 3, throwable);
        }
    }

    public void log(int n, int n2, boolean bl, boolean bl2, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, null, null, null, null, 0L, 0L, 0L, (bl ? 3 : 4) | (bl2 ? 3 : 4) << 3, throwable);
        }
    }

    public void log(int n, String string, boolean bl, boolean bl2, boolean bl3, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, null, null, null, null, 0L, 0L, 0L, (bl ? 3 : 4) | (bl2 ? 3 : 4) << 3 | (bl3 ? 3 : 4) << 6, throwable);
        }
    }

    public void log(int n, int n2, boolean bl, boolean bl2, boolean bl3, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, null, null, null, null, 0L, 0L, 0L, (bl ? 3 : 4) | (bl2 ? 3 : 4) << 3 | (bl3 ? 3 : 4) << 6, throwable);
        }
    }

    public void log(int n, String string, boolean bl, long l, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, null, null, null, null, l, 0L, 0L, (bl ? 3 : 4) | 8, throwable);
        }
    }

    public void log(int n, int n2, boolean bl, long l, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, null, null, null, null, l, 0L, 0L, (bl ? 3 : 4) | 8, throwable);
        }
    }

    public void log(int n, String string, boolean bl, Object object, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, object, null, null, null, 0L, 0L, 0L, (bl ? 3 : 4) | 0x10, throwable);
        }
    }

    public void log(int n, int n2, boolean bl, Object object, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, null, null, null, 0L, 0L, 0L, (bl ? 3 : 4) | 0x10, throwable);
        }
    }

    public void log(int n, String string, boolean bl, Object object, Object object2, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, object, object2, null, null, 0L, 0L, 0L, (bl ? 3 : 4) | 0x10 | 0x80 | 0x200, throwable);
        }
    }

    public void log(int n, int n2, boolean bl, Object object, Object object2, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, object2, null, null, 0L, 0L, 0L, (bl ? 3 : 4) | 0x10 | 0x80 | 0x200, throwable);
        }
    }

    public void log(int n, String string, boolean bl, Object object, Object object2, long l, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, object, object2, null, null, l, 0L, 0L, (bl ? 3 : 4) | 0x10 | 0x80 | 0x200, throwable);
        }
    }

    public void log(int n, int n2, boolean bl, Object object, Object object2, long l, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, object2, null, null, l, 0L, 0L, (bl ? 3 : 4) | 0x10 | 0x80 | 0x200, throwable);
        }
    }

    public void log(int n, String string, Object object, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, object, null, null, null, 0L, 0L, 0L, 2, throwable);
        }
    }

    public void log(int n, int n2, Object object, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, null, null, null, 0L, 0L, 0L, 2, throwable);
        }
    }

    public void log(int n, String string, long l, long l2, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, null, null, null, null, l, l2, 0L, 9, throwable);
        }
    }

    public void log(int n, int n2, long l, long l2, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, null, null, null, null, l, l2, 0L, 9, throwable);
        }
    }

    public void log(int n, String string, Object object, long l, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, object, null, null, null, l, 0L, 0L, 10, throwable);
        }
    }

    public void log(int n, int n2, Object object, long l, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, null, null, null, l, 0L, 0L, 10, throwable);
        }
    }

    public void log(int n, String string, Object object, char c, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, object, null, null, null, (long)c, 0L, 0L, 50, throwable);
        }
    }

    public void log(int n, int n2, Object object, char c, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, null, null, null, (long)c, 0L, 0L, 50, throwable);
        }
    }

    public void log(int n, String string, Object object, double d, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, object, null, null, null, Double.doubleToLongBits(d), 0L, 0L, 42, throwable);
        }
    }

    public void log(int n, int n2, Object object, double d, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, null, null, null, Double.doubleToLongBits(d), 0L, 0L, 42, throwable);
        }
    }

    public void log(int n, String string, long l, long l2, long l3, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, null, null, null, null, l, l2, l3, 73, throwable);
        }
    }

    public void log(int n, int n2, long l, long l2, long l3, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, null, null, null, null, l, l2, l3, 73, throwable);
        }
    }

    public void log(int n, String string, Object object, long l, long l2, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, object, null, null, null, l, l2, 0L, 74, throwable);
        }
    }

    public void log(int n, int n2, Object object, long l, long l2, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, null, null, null, l, l2, 0L, 74, throwable);
        }
    }

    public void log(int n, String string, Object object, Object object2, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, object, object2, null, null, 0L, 0L, 0L, 18, throwable);
        }
    }

    public void log(int n, int n2, Object object, Object object2, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, object2, null, null, 0L, 0L, 0L, 18, throwable);
        }
    }

    public void log(int n, String string, Object object, Object object2, long l, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, object, object2, null, null, l, 0L, 0L, 82, throwable);
        }
    }

    public void log(int n, int n2, Object object, Object object2, long l, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, object2, null, null, l, 0L, 0L, 82, throwable);
        }
    }

    public void log(int n, String string, Object object, Object object2, double d, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, object, object2, null, null, Double.doubleToLongBits(d), 0L, 0L, 338, throwable);
        }
    }

    public void log(int n, int n2, Object object, Object object2, double d, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, object2, null, null, Double.doubleToLongBits(d), 0L, 0L, 338, throwable);
        }
    }

    public void log(int n, String string, Object object, Object object2, char c, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, object, object2, null, null, (long)c, 0L, 0L, 402, throwable);
        }
    }

    public void log(int n, int n2, Object object, Object object2, char c, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, object2, null, null, (long)c, 0L, 0L, 402, throwable);
        }
    }

    public void log(int n, String string, Object object, Object object2, Object object3, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, object, object2, object3, null, 0L, 0L, 0L, 146, throwable);
        }
    }

    public void log(int n, int n2, Object object, Object object2, Object object3, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, object2, object3, null, 0L, 0L, 0L, 146, throwable);
        }
    }

    public void log(int n, String string, Object object, Object object2, Object object3, long l, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, object, object2, object3, null, l, 0L, 0L, 658, throwable);
        }
    }

    public void log(int n, int n2, Object object, Object object2, Object object3, long l, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, object2, object3, null, l, 0L, 0L, 658, throwable);
        }
    }

    public void log(int n, String string, Object object, Object object2, Object object3, Object object4, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, object, object2, object3, object4, 0L, 0L, 0L, 1170, throwable);
        }
    }

    public void log(int n, int n2, Object object, Object object2, Object object3, Object object4, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, object, object2, object3, object4, 0L, 0L, 0L, 1170, throwable);
        }
    }

    public void log(int n, String string, double d, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, null, null, null, null, Double.doubleToLongBits(d), 0L, 0L, 5, throwable);
        }
    }

    public void log(int n, int n2, double d, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, null, null, null, null, Double.doubleToLongBits(d), 0L, 0L, 5, throwable);
        }
    }

    public void log(int n, String string, double d, double d2, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, null, null, null, null, Double.doubleToLongBits(d), Double.doubleToLongBits(d2), 0L, 45, throwable);
        }
    }

    public void log(int n, int n2, double d, double d2, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, null, null, null, null, Double.doubleToLongBits(d), Double.doubleToLongBits(d2), 0L, 45, throwable);
        }
    }

    public void log(int n, String string, double d, double d2, double d3, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, null, null, null, null, Double.doubleToLongBits(d), Double.doubleToLongBits(d2), Double.doubleToLongBits(d3), 365, throwable);
        }
    }

    public void log(int n, int n2, double d, double d2, double d3, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, null, null, null, null, Double.doubleToLongBits(d), Double.doubleToLongBits(d2), Double.doubleToLongBits(d3), 365, throwable);
        }
    }

    public void log(int n, String string, char c, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, null, null, null, null, (long)c, 0L, 0L, 6, throwable);
        }
    }

    public void log(int n, int n2, char c, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, null, null, null, null, (long)c, 0L, 0L, 6, throwable);
        }
    }

    public void log(int n, String string, char c, char c2, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, null, null, null, null, (long)c, (long)c2, 0L, 54, throwable);
        }
    }

    public void log(int n, int n2, char c, char c2, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, null, null, null, null, (long)c, (long)c2, 0L, 54, throwable);
        }
    }

    public void log(int n, String string, char c, char c2, char c3, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, string, null, null, null, null, (long)c, (long)c2, (long)c3, 438, throwable);
        }
    }

    public void log(int n, int n2, char c, char c2, char c3, Throwable throwable) {
        if (n <= this.loglevel) {
            this.log(n, n2, null, null, null, null, (long)c, (long)c2, (long)c3, 438, throwable);
        }
    }
}

