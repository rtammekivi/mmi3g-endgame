/*
 * Decompiled with CFR 0.152.
 */
package java.text;

import com.ibm.oti.util.Msg;
import java.text.Utility;

final class CompactIntArray
implements Cloneable {
    public static final int UNICODECOUNT = 65536;
    private static final int BLOCKSHIFT = 7;
    private static final int BLOCKCOUNT = 128;
    private static final int INDEXSHIFT = 9;
    private static final int INDEXCOUNT = 512;
    private static final int BLOCKMASK = 127;
    private int[] values;
    private short[] indices;
    private boolean isCompact;
    private int[] hashes;

    public CompactIntArray() {
        this((int)0);
    }

    public CompactIntArray(int n) {
        this.values = new int[65536];
        this.indices = new short[512];
        this.hashes = new int[512];
        int n2 = 0;
        while (n2 < 65536) {
            this.values[n2] = n;
            ++n2;
        }
        n2 = 0;
        while (n2 < 512) {
            this.indices[n2] = (short)(n2 << 7);
            this.hashes[n2] = 0;
            ++n2;
        }
        this.isCompact = false;
    }

    public CompactIntArray(short[] sArray, int[] nArray) {
        if (sArray.length != 512) {
            throw new IllegalArgumentException((String)Msg.getString((String)"K0013"));
        }
        int n = 0;
        while (n < 512) {
            short s = sArray[n];
            if (s < 0) throw new IllegalArgumentException((String)Msg.getString((String)"K0013"));
            if (s >= nArray.length + 128) {
                throw new IllegalArgumentException((String)Msg.getString((String)"K0013"));
            }
            ++n;
        }
        this.indices = sArray;
        this.values = nArray;
        this.isCompact = true;
    }

    public int elementAt(char c) {
        return this.values[(this.indices[c >> 7] & 0xFFFF) + (c & 0x7F)];
    }

    public void setElementAt(char c, int n) {
        if (this.isCompact) {
            this.expand();
        }
        this.values[c] = n;
        this.touchBlock((int)(c >> 7), (int)n);
    }

    public void setElementAt(char n, char c, int n2) {
        if (this.isCompact) {
            this.expand();
        }
        int n3 = n;
        while (n3 <= c) {
            this.values[n3] = n2;
            this.touchBlock((int)(n3 >> 7), (int)n2);
            ++n3;
        }
    }

    public void compact() {
        if (this.isCompact) return;
        int n = 0;
        int n2 = 0;
        short n3 = -1;
        int n4 = 0;
        while (n4 < this.indices.length) {
            this.indices[n4] = -1;
            boolean bl = this.blockTouched((int)n4);
            if (!bl && n3 != -1) {
                this.indices[n4] = n3;
            } else {
                int n5 = 0;
                int n6 = 0;
                n6 = 0;
                while (n6 < n) {
                    if (this.hashes[n4] == this.hashes[n6] && Utility.arrayRegionMatches((int[])this.values, (int)n2, (int[])this.values, (int)n5, (int)128)) {
                        this.indices[n4] = (short)n5;
                        break;
                    }
                    ++n6;
                    n5 += 128;
                }
                if (this.indices[n4] == -1) {
                    System.arraycopy((Object)this.values, (int)n2, (Object)this.values, (int)n5, (int)128);
                    this.indices[n4] = (short)n5;
                    this.hashes[n6] = this.hashes[n4];
                    ++n;
                    if (!bl) {
                        n3 = (short)n5;
                    }
                }
            }
            ++n4;
            n2 += 128;
        }
        n4 = n * 128;
        int[] nArray = new int[n4];
        System.arraycopy((Object)this.values, (int)0, (Object)nArray, (int)0, (int)n4);
        this.values = nArray;
        this.isCompact = true;
        this.hashes = null;
    }

    private final void touchBlock(int n, int n2) {
        this.hashes[n] = this.hashes[n] + (n2 << 1) | 1;
    }

    private final boolean blockTouched(int n) {
        if (this.hashes[n] == 0) return false;
        return true;
    }

    public short[] getIndexArray() {
        return this.indices;
    }

    public int[] getStringArray() {
        return this.values;
    }

    public Object clone() {
        try {
            CompactIntArray compactIntArray = (CompactIntArray)super.clone();
            compactIntArray.values = (int[])this.values.clone();
            compactIntArray.indices = (short[])this.indices.clone();
            if (this.hashes == null) return compactIntArray;
            compactIntArray.hashes = (int[])this.hashes.clone();
            return compactIntArray;
        }
        catch (CloneNotSupportedException cloneNotSupportedException) {
            throw new InternalError();
        }
    }

    public boolean equals(Object object) {
        if (object == null) {
            return false;
        }
        if (this == object) {
            return true;
        }
        if (this.getClass() != object.getClass()) {
            return false;
        }
        CompactIntArray compactIntArray = (CompactIntArray)object;
        int n = 0;
        while (n < 65536) {
            if (this.elementAt((char)((char)n)) != compactIntArray.elementAt((char)((char)n))) {
                return false;
            }
            ++n;
        }
        return true;
    }

    public int hashCode() {
        int n = 0;
        int n2 = Math.min((int)3, (int)(this.values.length / 16));
        int n3 = 0;
        while (n3 < this.values.length) {
            n = n * 37 + this.values[n3];
            n3 += n2;
        }
        return n;
    }

    private void expand() {
        if (!this.isCompact) return;
        this.hashes = new int[512];
        int[] nArray = new int[65536];
        int n = 0;
        while (n < 65536) {
            int n2;
            nArray[n] = n2 = this.elementAt((char)((char)n));
            this.touchBlock((int)(n >> 7), (int)n2);
            ++n;
        }
        n = 0;
        while (n < 512) {
            this.indices[n] = (short)(n << 7);
            ++n;
        }
        this.values = nArray;
        this.isCompact = false;
    }
}

