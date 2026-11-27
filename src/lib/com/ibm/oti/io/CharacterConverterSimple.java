// 
// Decompiled by Procyon v0.6.0
// 

package com.ibm.oti.io;

import com.ibm.oti.util.BinarySearch;
import com.ibm.oti.vm.VM;

abstract class CharacterConverterSimple extends CharacterConverter
{
    private static final boolean useNative;
    
    static {
        useNative = VM.useNatives();
    }
    
    abstract String byteTable();
    
    abstract String charKeys();
    
    abstract String charValues();
    
    private native int convertImpl(final byte[] p0, final int p1, final char[] p2, final int p3, final int p4, final String p5);
    
    public int convert(final byte[] array, int n, final char[] array2, int n2, final int n3) {
        if (CharacterConverterSimple.useNative) {
            return this.convertImpl(array, n, array2, n2, n3, this.byteTable());
        }
        final String byteTable = this.byteTable();
        int n4 = n3;
        while (--n4 >= 0) {
            final byte b = array[n++];
            array2[n2++] = (char)((b < '\0') ? byteTable.charAt(b + 128) : b);
        }
        return n;
    }
    
    private native byte[] convertImpl(final char[] p0, final int p1, final int p2, final String p3, final String p4);
    
    public byte[] convert(final char[] array, final int n, final int n2) {
        if (CharacterConverterSimple.useNative) {
            return this.convertImpl(array, n, n2, this.charKeys(), this.charValues());
        }
        final byte[] array2 = new byte[n2];
        int n3 = 0;
        final int n4 = n + n2;
        final String charKeys = this.charKeys();
        final String charValues = this.charValues();
        for (int i = n; i < n4; ++i) {
            final char c = array[i];
            if (c <= '\u007f') {
                array2[n3++] = (byte)c;
            }
            else {
                final int binarySearch = BinarySearch.binarySearch(charKeys, c);
                if (binarySearch >= 0) {
                    array2[n3++] = (byte)charValues.charAt(binarySearch);
                }
                else {
                    if (c >= '\ud800' && c < '\udc00' && i + 1 < n4 && array[i + 1] >= '\udc00' && array[i + 1] < '\ue000') {
                        ++i;
                    }
                    array2[n3++] = 63;
                }
            }
        }
        if (n3 < array2.length) {
            final byte[] array3 = new byte[n3];
            System.arraycopy(array2, 0, array3, 0, n3);
            return array3;
        }
        return array2;
    }
}
