// 
// Decompiled by Procyon v0.6.0
// 

package java.text;

import com.ibm.oti.util.Msg;

final class CompactShortArray implements Cloneable
{
    public static final int UNICODECOUNT = 65536;
    static final int BLOCKSHIFT = 7;
    static final int BLOCKCOUNT = 128;
    static final int INDEXSHIFT = 9;
    static final int INDEXCOUNT = 512;
    static final int BLOCKMASK = 127;
    private short[] values;
    private short[] indices;
    private int[] hashes;
    private boolean isCompact;
    short defaultValue;
    
    public CompactShortArray() {
        this((short)0);
    }
    
    public CompactShortArray(final short defaultValue) {
        this.values = new short[65536];
        this.indices = new short[512];
        this.hashes = new int[512];
        for (int i = 0; i < 65536; ++i) {
            this.values[i] = defaultValue;
        }
        for (int j = 0; j < 512; ++j) {
            this.indices[j] = (short)(j << 7);
            this.hashes[j] = 0;
        }
        this.isCompact = false;
        this.defaultValue = defaultValue;
    }
    
    public CompactShortArray(final short[] indices, final short[] values, final short defaultValue) {
        if (indices.length != 512) {
            throw new IllegalArgumentException(Msg.getString("K0013"));
        }
        for (int i = 0; i < 512; ++i) {
            final short n = indices[i];
            if (n < 0 || n >= values.length + 128) {
                throw new IllegalArgumentException(Msg.getString("K0013"));
            }
        }
        this.indices = indices;
        this.values = values;
        this.isCompact = true;
        this.defaultValue = defaultValue;
    }
    
    public short elementAt(final char c) {
        return this.values[(this.indices[c >> 7] & 0xFFFF) + (c & '\u007f')];
    }
    
    public void setElementAt(final char c, final short n) {
        if (this.isCompact) {
            this.expand();
        }
        this.touchBlock(c >> 7, this.values[c] = n);
    }
    
    public void setElementAt(final char c, final char c2, final short n) {
        if (this.isCompact) {
            this.expand();
        }
        for (char c3 = c; c3 <= c2; ++c3) {
            this.touchBlock(c3 >> 7, this.values[c3] = n);
        }
    }
    
    public void compact() {
        if (!this.isCompact) {
            int n = 0;
            int n2 = 0;
            short n3 = -1;
            for (int i = 0; i < this.indices.length; ++i, n2 += 128) {
                this.indices[i] = -1;
                final boolean blockTouched = this.blockTouched(i);
                if (!blockTouched && n3 != -1) {
                    this.indices[i] = n3;
                }
                else {
                    int n4;
                    int j;
                    for (n4 = 0, j = 0; j < n; ++j, n4 += 128) {
                        if (this.hashes[i] == this.hashes[j] && arrayRegionMatches(this.values, n2, this.values, n4, 128)) {
                            this.indices[i] = (short)n4;
                        }
                    }
                    if (this.indices[i] == -1) {
                        System.arraycopy(this.values, n2, this.values, n4, 128);
                        this.indices[i] = (short)n4;
                        this.hashes[j] = this.hashes[i];
                        ++n;
                        if (!blockTouched) {
                            n3 = (short)n4;
                        }
                    }
                }
            }
            final int n5 = n * 128;
            final short[] values = new short[n5];
            System.arraycopy(this.values, 0, values, 0, n5);
            this.values = values;
            this.isCompact = true;
            this.hashes = null;
        }
    }
    
    static final boolean arrayRegionMatches(final short[] array, final int n, final short[] array2, final int n2, final int n3) {
        final int n4 = n + n3;
        final int n5 = n2 - n;
        for (int i = n; i < n4; ++i) {
            if (array[i] != array2[i + n5]) {
                return false;
            }
        }
        return true;
    }
    
    private final void touchBlock(final int n, final int n2) {
        this.hashes[n] = (this.hashes[n] + (n2 << 1) | 0x1);
    }
    
    private final boolean blockTouched(final int n) {
        return this.hashes[n] != 0;
    }
    
    public short[] getIndexArray() {
        return this.indices;
    }
    
    public short[] getStringArray() {
        return this.values;
    }
    
    public Object clone() {
        try {
            final CompactShortArray compactShortArray = (CompactShortArray)super.clone();
            compactShortArray.values = (short[])this.values.clone();
            compactShortArray.indices = (short[])this.indices.clone();
            return compactShortArray;
        }
        catch (final CloneNotSupportedException ex) {
            throw new InternalError();
        }
    }
    
    public boolean equals(final Object o) {
        if (o == null) {
            return false;
        }
        if (this == o) {
            return true;
        }
        if (this.getClass() != o.getClass()) {
            return false;
        }
        final CompactShortArray compactShortArray = (CompactShortArray)o;
        for (int i = 0; i < 65536; ++i) {
            if (this.elementAt((char)i) != compactShortArray.elementAt((char)i)) {
                return false;
            }
        }
        return true;
    }
    
    public int hashCode() {
        int n = 0;
        for (int min = Math.min(3, this.values.length / 16), i = 0; i < this.values.length; i += min) {
            n = n * 37 + this.values[i];
        }
        return n;
    }
    
    public Iterator getIterator() {
        return new Iterator();
    }
    
    private void expand() {
        if (this.isCompact) {
            final short[] values = new short[65536];
            for (int i = 0; i < 65536; ++i) {
                values[i] = this.elementAt((char)i);
            }
            for (int j = 0; j < 512; ++j) {
                this.indices[j] = (short)(j << 7);
            }
            this.values = null;
            this.values = values;
            this.isCompact = false;
        }
    }
    
    class Iterator
    {
        int nextIndex;
        int index;
        short nextValue;
        short value;
        short iUntouched;
        boolean touched;
        short defValue;
        
        Iterator() {
            this.nextIndex = -1;
            this.index = -1;
            this.iUntouched = -1;
            this.touched = true;
            this.defValue = CompactShortArray.this.defaultValue;
            CompactShortArray.this.compact();
        }
        
        public boolean hasNext() {
            this.nextIndex = this.index;
            if (this.index != this.nextIndex) {
                return true;
            }
            while (++this.nextIndex < 65535) {
                if ((this.nextIndex & 0x7F) == 0x0) {
                    final int n = this.nextIndex >> 7;
                    if (CompactShortArray.this.indices[n] == this.iUntouched) {
                        this.nextIndex += 127;
                        continue;
                    }
                    if (this.iUntouched == -1 && !this.touched) {
                        this.iUntouched = CompactShortArray.this.indices[n - 1];
                    }
                    else {
                        this.touched = false;
                    }
                }
                this.nextValue = CompactShortArray.this.elementAt((char)this.nextIndex);
                if (this.nextValue != this.defValue) {
                    this.touched = true;
                    break;
                }
            }
            return this.nextIndex < 65535;
        }
        
        public char next() {
            if (this.index == this.nextIndex && !this.hasNext()) {
                throw new ArrayIndexOutOfBoundsException();
            }
            this.index = this.nextIndex;
            this.value = this.nextValue;
            return (char)this.index;
        }
        
        public short shortValue() {
            return this.value;
        }
    }
}
