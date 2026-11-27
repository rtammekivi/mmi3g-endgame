// 
// Decompiled by Procyon v0.6.0
// 

package com.ibm.oti.io;

public class CharacterConverter_ASCII extends CharacterConverter
{
    public int countChars(final byte[] array, final int n, final int n2) {
        return n2;
    }
    
    public int convert(final byte[] array, int n, final char[] array2, int n2, final int n3) {
        int n4 = n3;
        while (--n4 >= 0) {
            final char c = (char)array[n++];
            if (c <= '\u007f') {
                array2[n2++] = c;
            }
            else {
                array2[n2++] = '\ufffd';
            }
        }
        return n;
    }
    
    public byte[] convert(final char[] array, int i, final int n) {
        final int n2 = i + n;
        int n3 = 0;
        final byte[] array2 = new byte[n];
        while (i < n2) {
            final char c = array[i++];
            if (c > '\u007f') {
                if (c >= '\ud800' && c < '\udc00' && i < n2 && array[i] >= '\udc00' && array[i] < '\ue000') {
                    ++i;
                }
                array2[n3++] = 63;
            }
            else {
                array2[n3++] = (byte)c;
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
