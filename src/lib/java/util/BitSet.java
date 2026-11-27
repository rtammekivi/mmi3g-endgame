/*
 * Decompiled with CFR 0.152.
 */
package java.util;

import com.ibm.oti.util.Msg;
import java.io.Serializable;

public class BitSet
implements Serializable,
Cloneable {
    private static final long serialVersionUID = 7997698588986878753L;
    private long[] bits;
    private static final int ELM_SIZE = 64;

    public BitSet() {
        this(64);
    }

    public BitSet(int n) {
        if (n < 0) {
            throw new NegativeArraySizeException();
        }
        this.bits = new long[n / 64 + (n % 64 > 0 ? 1 : 0)];
    }

    public Object clone() {
        try {
            BitSet bitSet = (BitSet)super.clone();
            bitSet.bits = (long[])this.bits.clone();
            return bitSet;
        }
        catch (CloneNotSupportedException cloneNotSupportedException) {
            return null;
        }
    }

   	public boolean equals(Object obj) {
   		if (this == obj)
   			return true;
   		if (obj instanceof BitSet) {
   			long[] bsBits = ((BitSet) obj).bits;
   			int length1 = bits.length, length2 = bsBits.length;
   			// If one of the BitSets is larger than the other, check to see if
   			// any of
   			// its extra bits are set. If so return false.
   			if (length1 <= length2) {
   				for (int i = 0; i < length1; i++)
   					if (bits[i] != bsBits[i])
   						return false;
   				for (int i = length1; i < length2; i++)
   					if (bsBits[i] != 0)
   						return false;
   			} else {
   				for (int i = 0; i < length2; i++)
   					if (bits[i] != bsBits[i])
   						return false;
   				for (int i = length2; i < length1; i++)
   					if (bits[i] != 0)
   						return false;
   			}
   			return true;
   		}
   		return false;
   	}

    private void growBits(int n) {
        long[] lArray = new long[++n / 64 + (n % 64 > 0 ? 1 : 0)];
        System.arraycopy((Object)this.bits, 0, (Object)lArray, 0, this.bits.length);
        this.bits = lArray;
    }

    public int hashCode() {
        long l = 1234L;
        int n = 0;
        int n2 = this.bits.length;
        while (n < n2) {
            l ^= this.bits[n] * (long)(n + 1);
            ++n;
        }
        return (int)(l >> 32 ^ l);
    }

    public boolean get(int n) {
        if (n >= 0) {
            if (n < this.bits.length * 64) {
                return (this.bits[n / 64] & 1L << n % 64) != 0L;
            }
            return false;
        }
        throw new IndexOutOfBoundsException(Msg.getString("K0006"));
    }

    public void set(int n) {
        if (n >= 0) {
            if (n >= this.bits.length * 64) {
                this.growBits(n);
            }
        } else {
            throw new IndexOutOfBoundsException(Msg.getString("K0006"));
        }
        int n2 = n / 64;
        this.bits[n2] = this.bits[n2] | 1L << n % 64;
    }

    public void clear(int n) {
        if (n >= 0) {
            if (n < this.bits.length * 64) {
                int n2 = n / 64;
                this.bits[n2] = this.bits[n2] & (1L << n % 64 ^ 0xFFFFFFFFFFFFFFFFL);
            }
        } else {
            throw new IndexOutOfBoundsException(Msg.getString("K0006"));
        }
    }

   	public void and(BitSet bs) {
   		long[] bsBits = bs.bits;
   		int length1 = bits.length, length2 = bsBits.length;
   		if (length1 <= length2) {
   			for (int i = 0; i < length1; i++)
   				bits[i] &= bsBits[i];
   		} else {
   			for (int i = 0; i < length2; i++)
   				bits[i] &= bsBits[i];
   			for (int i = length2; i < length1; i++)
   				bits[i] = 0;
   		}
   	}

    public void andNot(BitSet bitSet) {
        long[] lArray = bitSet.bits;
        int n = this.bits.length < lArray.length ? this.bits.length : lArray.length;
        int n2 = 0;
        while (n2 < n) {
            int n3 = n2;
            this.bits[n3] = this.bits[n3] & (lArray[n2] ^ 0xFFFFFFFFFFFFFFFFL);
            ++n2;
        }
    }

    public void or(BitSet bitSet) {
        int n = bitSet.length();
        int n2 = n / 64 + (n % 64 > 0 ? 1 : 0);
        if (n2 > this.bits.length) {
            this.growBits(n - 1);
        }
        long[] lArray = bitSet.bits;
        int n3 = 0;
        while (n3 < n2) {
            int n4 = n3;
            this.bits[n4] = this.bits[n4] | lArray[n3];
            ++n3;
        }
    }

    public void xor(BitSet bitSet) {
        int n = bitSet.length();
        int n2 = n / 64 + (n % 64 > 0 ? 1 : 0);
        if (n2 > this.bits.length) {
            this.growBits(n - 1);
        }
        long[] lArray = bitSet.bits;
        int n3 = 0;
        while (n3 < n2) {
            int n4 = n3;
            this.bits[n4] = this.bits[n4] ^ lArray[n3];
            ++n3;
        }
    }

    public int size() {
        return this.bits.length * 64;
    }

    public int length() {
        int n = this.bits.length - 1;
        while (n >= 0 && this.bits[n] == 0L) {
            --n;
        }
        if (n == -1) {
            return 0;
        }
        int n2 = 63;
        long l = this.bits[n];
        while ((l & 1L << n2) == 0L && n2 > 0) {
            --n2;
        }
        return n * 64 + n2 + 1;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer(this.bits.length / 2);
        int n = 0;
        stringBuffer.append('{');
        boolean bl = false;
        int n2 = 0;
        while (n2 < this.bits.length) {
            if (this.bits[n2] == 0L) {
                n += 64;
            } else {
                int n3 = 0;
                while (n3 < 64) {
                    if ((this.bits[n2] & 1L << n3) != 0L) {
                        if (bl) {
                            stringBuffer.append(", ");
                        }
                        stringBuffer.append(n);
                        bl = true;
                    }
                    ++n;
                    ++n3;
                }
            }
            ++n2;
        }
        stringBuffer.append('}');
        return stringBuffer.toString();
    }
}

