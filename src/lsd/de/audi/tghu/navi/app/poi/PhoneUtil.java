// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.poi;

import de.audi.tghu.navi.app.Navigation;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.navi.app.util.Util;

public class PhoneUtil
{
    private static final int ACCESS_CODE = 0;
    private static final int AREA_CODE = 1;
    private static final int LOCAL_NUMBER = 2;
    private static final int MAX = 3;
    private static final int PARENTHESIS_MAX = 4;
    private static StringBuffer tmpStringBuffer;
    private static String[] phoneNumberParts;
    private static int[] parenthesisIndices;
    
    public static String formatPhonenumber(final String s) {
        if (Util.isEmpty(s)) {
            return s;
        }
        String s2 = s;
        synchronized (PhoneUtil.tmpStringBuffer) {
            final boolean splitPhonenumber = splitPhonenumber(s, PhoneUtil.phoneNumberParts);
            if (splitPhonenumber) {
                clearTmpStringBuffer();
                final int sysConst = SysConst.getSysConst(29);
                switch (sysConst) {
                    case 0:
                    case 2:
                    case 3:
                    case 4: {
                        if (PhoneUtil.phoneNumberParts[0] != null) {
                            PhoneUtil.tmpStringBuffer.append('+').append(PhoneUtil.phoneNumberParts[0]).append(' ');
                        }
                        if (PhoneUtil.phoneNumberParts[1] != null) {
                            PhoneUtil.tmpStringBuffer.append('(').append(PhoneUtil.phoneNumberParts[1]).append(')').append(' ');
                        }
                        if (PhoneUtil.phoneNumberParts[2] != null) {
                            PhoneUtil.tmpStringBuffer.append(PhoneUtil.phoneNumberParts[2]);
                        }
                        s2 = PhoneUtil.tmpStringBuffer.toString();
                        break;
                    }
                    case 1: {
                        if (PhoneUtil.phoneNumberParts[0] != null) {
                            PhoneUtil.tmpStringBuffer.append(PhoneUtil.phoneNumberParts[0]).append(' ');
                        }
                        if (PhoneUtil.phoneNumberParts[1] != null) {
                            PhoneUtil.tmpStringBuffer.append('(').append(PhoneUtil.phoneNumberParts[1]).append(')').append(' ');
                        }
                        if (PhoneUtil.phoneNumberParts[2] != null) {
                            final int length = PhoneUtil.phoneNumberParts[2].length();
                            if (length > 4) {
                                final int n = length - 4;
                                PhoneUtil.tmpStringBuffer.append(PhoneUtil.phoneNumberParts[2].substring(0, n)).append('-').append(PhoneUtil.phoneNumberParts[2].substring(n, length));
                            }
                            else {
                                PhoneUtil.tmpStringBuffer.append(PhoneUtil.phoneNumberParts[2]);
                            }
                        }
                        s2 = PhoneUtil.tmpStringBuffer.toString();
                        break;
                    }
                    default: {
                        Navigation.getLogChannel().log(100000, 263576, sysConst);
                        break;
                    }
                }
            }
            else {
                Navigation.getLogChannel().log(100000, 263577, s);
            }
        }
        return s2;
    }
    
    private static boolean splitPhonenumber(final String s, final String[] array) {
        for (int i = 0; i < array.length; ++i) {
            array[i] = null;
        }
        boolean b = true;
        int n = 0;
        int n2 = 0;
        final int length = s.length();
        for (int n3 = 0; n2 < 4 && n3 < length; ++n3) {
            char char1 = s.charAt(n3);
            if (char1 == '(') {
                if (n != 0) {
                    Navigation.getLogChannel().log(100000, 263578, s, n3);
                    b = false;
                    break;
                }
                n = 1;
                PhoneUtil.parenthesisIndices[n2++] = n3;
            }
            else if (char1 == ')') {
                if (n == 0) {
                    Navigation.getLogChannel().log(100000, 263579, s, n3);
                    b = false;
                    break;
                }
                n = 0;
                PhoneUtil.parenthesisIndices[n2++] = n3;
            }
        }
        if (b = n2 % 2 == 0) {
            if (n2 >= 2) {
                array[0] = s.substring(PhoneUtil.parenthesisIndices[0] + 1, PhoneUtil.parenthesisIndices[1]);
            }
            if (n2 == 4) {
                array[1] = s.substring(PhoneUtil.parenthesisIndices[2] + 1, PhoneUtil.parenthesisIndices[3]);
            }
            final int start = (n2 == 0) ? 0 : (PhoneUtil.parenthesisIndices[n2 - 1] + 1);
            array[2] = s.substring(start, length);
            for (int j = 0; j < array.length; ++j) {
                array[j] = removeNonDigits(array[j]);
            }
        }
        return b;
    }
    
    private static String removeNonDigits(final String s) {
        String string = null;
        if (s != null) {
            clearTmpStringBuffer();
            for (int length = s.length(), i = 0; i < length; ++i) {
                final char char1 = s.charAt(i);
                if (Character.isDigit(char1)) {
                    PhoneUtil.tmpStringBuffer.append(char1);
                }
            }
            string = PhoneUtil.tmpStringBuffer.toString();
        }
        return string;
    }
    
    private static void clearTmpStringBuffer() {
        PhoneUtil.tmpStringBuffer.delete(0, PhoneUtil.tmpStringBuffer.length());
    }
    
    public static String makePhonenumberDialable(final String s) {
        String string = s;
        if (s != null) {
            synchronized (PhoneUtil.tmpStringBuffer) {
                PhoneUtil.tmpStringBuffer.delete(0, PhoneUtil.tmpStringBuffer.length());
                for (int length = s.length(), i = 0; i < length; ++i) {
                    final char char1 = s.charAt(i);
                    if (char1 != ' ' && char1 != '(' && char1 != ')') {
                        if (char1 == '-') {
                            continue;
                        }
                        PhoneUtil.tmpStringBuffer.append(char1);
                    }
                }
                string = PhoneUtil.tmpStringBuffer.toString();
            }
        } else {
            Navigation.getLogChannel().log(10000, 263580);
        }
        return string;
    }
    
    static {
        PhoneUtil.tmpStringBuffer = new StringBuffer();
        PhoneUtil.phoneNumberParts = new String[3];
        PhoneUtil.parenthesisIndices = new int[4];
    }
}
