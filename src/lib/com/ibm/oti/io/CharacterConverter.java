// 
// Decompiled by Procyon v0.6.0
// 

package com.ibm.oti.io;

import com.ibm.oti.vm.VM;
import java.util.HashMap;

public class CharacterConverter
{
    private String name;
    private static byte[] EMPTY;
    private static final boolean useNative;
    private static HashMap mappings;
    
    static {
        CharacterConverter.EMPTY = new byte[0];
        useNative = VM.useNatives();
        CharacterConverter.mappings = new HashMap(350);
    }
    
    static void initializeMappings() {
        CharacterConverter.mappings.put("8859-1", "ISO8859_1");
        CharacterConverter.mappings.put("ISO8859-1", "ISO8859_1");
        CharacterConverter.mappings.put("ISO-8859-1", "ISO8859_1");
        CharacterConverter.mappings.put("ISO-8859-1:1987", "ISO8859_1");
        CharacterConverter.mappings.put("ISO-IR-100", "ISO8859_1");
        CharacterConverter.mappings.put("LATIN1", "ISO8859_1");
        CharacterConverter.mappings.put("CSISOLATIN1", "ISO8859_1");
        CharacterConverter.mappings.put("CP819", "ISO8859_1");
        CharacterConverter.mappings.put("IBM-819", "ISO8859_1");
        CharacterConverter.mappings.put("IBM819", "ISO8859_1");
        CharacterConverter.mappings.put("L1", "ISO8859_1");
        CharacterConverter.mappings.put("8859-2", "ISO8859_2");
        CharacterConverter.mappings.put("ISO8859-2", "ISO8859_2");
        CharacterConverter.mappings.put("ISO-8859-2", "ISO8859_2");
        CharacterConverter.mappings.put("ISO-8859-2:1987", "ISO8859_2");
        CharacterConverter.mappings.put("ISO-IR-101", "ISO8859_2");
        CharacterConverter.mappings.put("LATIN2", "ISO8859_2");
        CharacterConverter.mappings.put("CSISOLATIN2", "ISO8859_2");
        CharacterConverter.mappings.put("CP912", "ISO8859_2");
        CharacterConverter.mappings.put("IBM-912", "ISO8859_2");
        CharacterConverter.mappings.put("IBM912", "ISO8859_2");
        CharacterConverter.mappings.put("L2", "ISO8859_2");
        CharacterConverter.mappings.put("8859-3", "ISO8859_3");
        CharacterConverter.mappings.put("ISO8859-3", "ISO8859_3");
        CharacterConverter.mappings.put("ISO-8859-3", "ISO8859_3");
        CharacterConverter.mappings.put("ISO-8859-3:1988", "ISO8859_3");
        CharacterConverter.mappings.put("ISO-IR-109", "ISO8859_3");
        CharacterConverter.mappings.put("LATIN3", "ISO8859_3");
        CharacterConverter.mappings.put("CSISOLATIN3", "ISO8859_3");
        CharacterConverter.mappings.put("CP913", "ISO8859_3");
        CharacterConverter.mappings.put("IBM-913", "ISO8859_3");
        CharacterConverter.mappings.put("L3", "ISO8859_3");
        CharacterConverter.mappings.put("8859-4", "ISO8859_4");
        CharacterConverter.mappings.put("ISO8859-4", "ISO8859_4");
        CharacterConverter.mappings.put("ISO-8859-4", "ISO8859_4");
        CharacterConverter.mappings.put("ISO-8859-4:1988", "ISO8859_4");
        CharacterConverter.mappings.put("ISO-IR-110", "ISO8859_4");
        CharacterConverter.mappings.put("LATIN4", "ISO8859_4");
        CharacterConverter.mappings.put("CSISOLATIN4", "ISO8859_4");
        CharacterConverter.mappings.put("CP914", "ISO8859_4");
        CharacterConverter.mappings.put("IBM-914", "ISO8859_4");
        CharacterConverter.mappings.put("L4", "ISO8859_4");
        CharacterConverter.mappings.put("8859-5", "ISO8859_5");
        CharacterConverter.mappings.put("ISO8859-5", "ISO8859_5");
        CharacterConverter.mappings.put("ISO-8859-5", "ISO8859_5");
        CharacterConverter.mappings.put("ISO-8859-5:1988", "ISO8859_5");
        CharacterConverter.mappings.put("ISO-IR-144", "ISO8859_5");
        CharacterConverter.mappings.put("CYRILLIC", "ISO8859_5");
        CharacterConverter.mappings.put("CSISOLATINCYRILLIC", "ISO8859_5");
        CharacterConverter.mappings.put("CP915", "ISO8859_5");
        CharacterConverter.mappings.put("IBM-915", "ISO8859_5");
        CharacterConverter.mappings.put("IBM915", "ISO8859_5");
        CharacterConverter.mappings.put("8859-6", "ISO8859_6");
        CharacterConverter.mappings.put("ARABIC", "ISO8859_6");
        CharacterConverter.mappings.put("ASMO-708", "ISO8859_6");
        CharacterConverter.mappings.put("CP1089", "ISO8859_6");
        CharacterConverter.mappings.put("CSISOLATINARABIC", "ISO8859_6");
        CharacterConverter.mappings.put("ECMA-114", "ISO8859_6");
        CharacterConverter.mappings.put("IBM-1089", "ISO8859_6");
        CharacterConverter.mappings.put("IBM1089", "ISO8859_6");
        CharacterConverter.mappings.put("ISO-8859-6", "ISO8859_6");
        CharacterConverter.mappings.put("ISO-8859-6:1987", "ISO8859_6");
        CharacterConverter.mappings.put("ISO-IR-127", "ISO8859_6");
        CharacterConverter.mappings.put("ISO8859-6", "ISO8859_6");
        CharacterConverter.mappings.put("8859-7", "ISO8859_7");
        CharacterConverter.mappings.put("CP813", "ISO8859_7");
        CharacterConverter.mappings.put("ISO-8859-7", "ISO8859_7");
        CharacterConverter.mappings.put("CSISOLATINGREEK", "ISO8859_7");
        CharacterConverter.mappings.put("ECMA-118", "ISO8859_7");
        CharacterConverter.mappings.put("ELOT-928", "ISO8859_7");
        CharacterConverter.mappings.put("GREEK", "ISO8859_7");
        CharacterConverter.mappings.put("GREEK8", "ISO8859_7");
        CharacterConverter.mappings.put("IBM-813", "ISO8859_7");
        CharacterConverter.mappings.put("IBM813", "ISO8859_7");
        CharacterConverter.mappings.put("ISO-8859-7:1987", "ISO8859_7");
        CharacterConverter.mappings.put("ISO-IR-126", "ISO8859_7");
        CharacterConverter.mappings.put("ISO8859-7", "ISO8859_7");
        CharacterConverter.mappings.put("8859-8", "ISO8859_8");
        CharacterConverter.mappings.put("CP916", "ISO8859_8");
        CharacterConverter.mappings.put("CSISOLATINHEBREW", "ISO8859_8");
        CharacterConverter.mappings.put("HEBREW", "ISO8859_8");
        CharacterConverter.mappings.put("IBM-916", "ISO8859_8");
        CharacterConverter.mappings.put("IBM916", "ISO8859_8");
        CharacterConverter.mappings.put("ISO-8859-8", "ISO8859_8");
        CharacterConverter.mappings.put("ISO-8859-8:1988", "ISO8859_8");
        CharacterConverter.mappings.put("ISO-IR-138", "ISO8859_8");
        CharacterConverter.mappings.put("ISO8859-8", "ISO8859_8");
        CharacterConverter.mappings.put("8859-9", "ISO8859_9");
        CharacterConverter.mappings.put("ISO8859-9", "ISO8859_9");
        CharacterConverter.mappings.put("ISO-8859-9", "ISO8859_9");
        CharacterConverter.mappings.put("ISO-IR-148", "ISO8859_9");
        CharacterConverter.mappings.put("LATIN5", "ISO8859_9");
        CharacterConverter.mappings.put("CSISOLATIN5", "ISO8859_9");
        CharacterConverter.mappings.put("CP920", "ISO8859_9");
        CharacterConverter.mappings.put("IBM-920", "ISO8859_9");
        CharacterConverter.mappings.put("IBM920", "ISO8859_9");
        CharacterConverter.mappings.put("L5", "ISO8859_9");
        CharacterConverter.mappings.put("8859-10", "ISO8859_10");
        CharacterConverter.mappings.put("ISO-8859-10", "ISO8859_10");
        CharacterConverter.mappings.put("ISO_8859-10:1992", "ISO8859_10");
        CharacterConverter.mappings.put("CSISOLATIN6", "ISO8859_10");
        CharacterConverter.mappings.put("IBM-919", "ISO8859_10");
        CharacterConverter.mappings.put("ISO-IR-157", "ISO8859_10");
        CharacterConverter.mappings.put("ISO8859-10", "ISO8859_10");
        CharacterConverter.mappings.put("L6", "ISO8859_10");
        CharacterConverter.mappings.put("LATIN6", "ISO8859_10");
        CharacterConverter.mappings.put("8859-13", "ISO8859_13");
        CharacterConverter.mappings.put("ISO-8859-13", "ISO8859_13");
        CharacterConverter.mappings.put("ISO8859-13", "ISO8859_13");
        CharacterConverter.mappings.put("8859-14", "ISO8859_14");
        CharacterConverter.mappings.put("ISO-8859-14", "ISO8859_14");
        CharacterConverter.mappings.put("ISO_8859-14:1998", "ISO8859_14");
        CharacterConverter.mappings.put("ISO-IR-199", "ISO8859_14");
        CharacterConverter.mappings.put("ISO8859-14", "ISO8859_14");
        CharacterConverter.mappings.put("ISOCELTIC", "ISO8859_14");
        CharacterConverter.mappings.put("L8", "ISO8859_14");
        CharacterConverter.mappings.put("LATIN8", "ISO8859_14");
        CharacterConverter.mappings.put("8859-15", "ISO8859_15");
        CharacterConverter.mappings.put("ISO8859-15", "ISO8859_15");
        CharacterConverter.mappings.put("ISO-8859-15", "ISO8859_15");
        CharacterConverter.mappings.put("LATIN0", "ISO8859_15");
        CharacterConverter.mappings.put("LATIN9", "ISO8859_15");
        CharacterConverter.mappings.put("CSISOLATIN0", "ISO8859_15");
        CharacterConverter.mappings.put("CSISOLATIN9", "ISO8859_15");
        CharacterConverter.mappings.put("CP923", "ISO8859_15");
        CharacterConverter.mappings.put("IBM-923", "ISO8859_15");
        CharacterConverter.mappings.put("IBM923", "ISO8859_15");
        CharacterConverter.mappings.put("ISO8859_15_FDIS", "ISO8859_15");
        CharacterConverter.mappings.put("L9", "ISO8859_15");
        CharacterConverter.mappings.put("8859-16", "ISO8859_16");
        CharacterConverter.mappings.put("ISO-8859-16", "ISO8859_16");
        CharacterConverter.mappings.put("ISO8859-16", "ISO8859_16");
        CharacterConverter.mappings.put("SHIFT-JIS", "MS932");
        CharacterConverter.mappings.put("MS_KANJI", "MS932");
        CharacterConverter.mappings.put("CSSHIFTJIS", "MS932");
        CharacterConverter.mappings.put("CSWINDOWS31J", "MS932");
        CharacterConverter.mappings.put("WINDOWS-31J", "MS932");
        CharacterConverter.mappings.put("X-SJIS", "MS932");
        CharacterConverter.mappings.put("WINDOWS-932", "MS932");
        CharacterConverter.mappings.put("936", "MS936");
        CharacterConverter.mappings.put("WINDOWS-936", "MS936");
        CharacterConverter.mappings.put("CP1361", "MS949");
        CharacterConverter.mappings.put("MS949", "MS949");
        CharacterConverter.mappings.put("IBM-1361", "MS949");
        CharacterConverter.mappings.put("IBM1361", "MS949");
        CharacterConverter.mappings.put("KSC5601-1992", "MS949");
        CharacterConverter.mappings.put("MS1361", "MS949");
        CharacterConverter.mappings.put("MS_949", "MS949");
        CharacterConverter.mappings.put("WINDOWS-949", "MS949");
        CharacterConverter.mappings.put("X-WINDOWS-949", "MS949");
        CharacterConverter.mappings.put("950", "MS950");
        CharacterConverter.mappings.put("WINDOWS-950", "MS950");
        CharacterConverter.mappings.put("X-WINDOWS-950", "MS950");
        CharacterConverter.mappings.put("EUCJIS", "EUC_JP");
        CharacterConverter.mappings.put("CSEUCPKDFMTJAPANESE", "EUC_JP");
        CharacterConverter.mappings.put("EXTENDED_UNIX_CODE_PACKED_FORMAT_FOR_JAPANESE", "EUC_JP");
        CharacterConverter.mappings.put("EUC-JP", "EUC_JP");
        CharacterConverter.mappings.put("EUCJP", "EUC_JP");
        CharacterConverter.mappings.put("X-EUC-JP", "EUC_JP");
        CharacterConverter.mappings.put("X-EUCJP", "EUC_JP");
        CharacterConverter.mappings.put("EUC-JP-LINUX", "EUC_JP");
        CharacterConverter.mappings.put("KSC5601", "EUC_KR");
        CharacterConverter.mappings.put("KS_C_5601-1987", "EUC_KR");
        CharacterConverter.mappings.put("KSC-5601", "EUC_KR");
        CharacterConverter.mappings.put("EUC-KR", "EUC_KR");
        CharacterConverter.mappings.put("EUCKR", "EUC_KR");
        CharacterConverter.mappings.put("KSC5601-1987", "EUC_KR");
        CharacterConverter.mappings.put("5601", "EUC_KR");
        CharacterConverter.mappings.put("CP970", "EUC_KR");
        CharacterConverter.mappings.put("IBM-970", "EUC_KR");
        CharacterConverter.mappings.put("IBM-EUCKR", "EUC_KR");
        CharacterConverter.mappings.put("JIS", "ISO2022JP");
        CharacterConverter.mappings.put("ISO-2022-JP", "ISO2022JP");
        CharacterConverter.mappings.put("CSISO2022JP", "ISO2022JP");
        CharacterConverter.mappings.put("JIS-ENCODING", "ISO2022JP");
        CharacterConverter.mappings.put("CSJISENCODING", "ISO2022JP");
        CharacterConverter.mappings.put("ISO2022-JP", "ISO2022JP");
        CharacterConverter.mappings.put("BIG5-HKSCS", "BIG5");
        CharacterConverter.mappings.put("BIG5-0", "BIG5");
        CharacterConverter.mappings.put("GB18030-2000", "GB18030");
        CharacterConverter.mappings.put("IBM-1392", "GB18030");
        CharacterConverter.mappings.put("WINDOWS-54936", "GB18030");
        CharacterConverter.mappings.put("IBM-437", "CP437");
        CharacterConverter.mappings.put("IBM437", "CP437");
        CharacterConverter.mappings.put("437", "CP437");
        CharacterConverter.mappings.put("CSPC8CODEPAGE437", "CP437");
        CharacterConverter.mappings.put("IBM-850", "CP850");
        CharacterConverter.mappings.put("IBM850", "CP850");
        CharacterConverter.mappings.put("850", "CP850");
        CharacterConverter.mappings.put("CSPC850MULTILINGUAL", "CP850");
        CharacterConverter.mappings.put("IBM-852", "CP852");
        CharacterConverter.mappings.put("IBM852", "CP852");
        CharacterConverter.mappings.put("852", "CP852");
        CharacterConverter.mappings.put("CSPCP852", "CP852");
        CharacterConverter.mappings.put("IBM-858", "CP858");
        CharacterConverter.mappings.put("IBM858", "CP858");
        CharacterConverter.mappings.put("858", "CP858");
        CharacterConverter.mappings.put("CSPC858MULTILINGUAL", "CP858");
        CharacterConverter.mappings.put("IBM-860", "CP860");
        CharacterConverter.mappings.put("IBM860", "CP860");
        CharacterConverter.mappings.put("860", "CP860");
        CharacterConverter.mappings.put("CSIBM860", "CP860");
        CharacterConverter.mappings.put("IBM-863", "CP863");
        CharacterConverter.mappings.put("IBM863", "CP863");
        CharacterConverter.mappings.put("863", "CP863");
        CharacterConverter.mappings.put("CSIBM863", "CP863");
        CharacterConverter.mappings.put("IBM-865", "CP865");
        CharacterConverter.mappings.put("IBM865", "CP865");
        CharacterConverter.mappings.put("865", "CP865");
        CharacterConverter.mappings.put("CSIBM865", "CP865");
        CharacterConverter.mappings.put("IBM-866", "CP866");
        CharacterConverter.mappings.put("IBM866", "CP866");
        CharacterConverter.mappings.put("866", "CP866");
        CharacterConverter.mappings.put("IBM-1250", "CP1250");
        CharacterConverter.mappings.put("WINDOWS-1250", "CP1250");
        CharacterConverter.mappings.put("IBM-1251", "CP1251");
        CharacterConverter.mappings.put("WINDOWS-1251", "CP1251");
        CharacterConverter.mappings.put("IBM-1252", "CP1252");
        CharacterConverter.mappings.put("WINDOWS-1252", "CP1252");
        CharacterConverter.mappings.put("IBM-1253", "CP1253");
        CharacterConverter.mappings.put("WINDOWS-1253", "CP1253");
        CharacterConverter.mappings.put("IBM-1254", "CP1254");
        CharacterConverter.mappings.put("WINDOWS-1254", "CP1254");
        CharacterConverter.mappings.put("IBM-1255", "CP1255");
        CharacterConverter.mappings.put("WINDOWS-1255", "CP1255");
        CharacterConverter.mappings.put("IBM-1256", "CP1256");
        CharacterConverter.mappings.put("WINDOWS-1256", "CP1256");
        CharacterConverter.mappings.put("IBM-1257", "CP1257");
        CharacterConverter.mappings.put("WINDOWS-1257", "CP1257");
        CharacterConverter.mappings.put("IBM-1129", "CP1258");
        CharacterConverter.mappings.put("IBM-1258", "CP1258");
        CharacterConverter.mappings.put("WINDOWS-1258", "CP1258");
        CharacterConverter.mappings.put("UTF-8", "UTF8");
        CharacterConverter.mappings.put("646", "ASCII");
        CharacterConverter.mappings.put("ANSI_X3.4-1968", "ASCII");
        CharacterConverter.mappings.put("ANSI_X3.4-1986", "ASCII");
        CharacterConverter.mappings.put("CP367", "ASCII");
        CharacterConverter.mappings.put("ISO-646.IRV:1991", "ASCII");
        CharacterConverter.mappings.put("ISO646-US", "ASCII");
        CharacterConverter.mappings.put("US-ASCII", "ASCII");
        CharacterConverter.mappings.put("ASCII7", "ASCII");
        CharacterConverter.mappings.put("CSASCII", "ASCII");
        CharacterConverter.mappings.put("DEFAULT", "ASCII");
        CharacterConverter.mappings.put("DIRECT", "ASCII");
        CharacterConverter.mappings.put("IBM-367", "ASCII");
        CharacterConverter.mappings.put("ISO-646.IRV:1983", "ASCII");
        CharacterConverter.mappings.put("ISO-IR-6", "ASCII");
        CharacterConverter.mappings.put("US", "ASCII");
        CharacterConverter.mappings.put("UTF-16BE", "UNICODEBIGUNMARKED");
        CharacterConverter.mappings.put("UTF-16LE", "UNICODELITTLEUNMARKED");
        CharacterConverter.mappings.put("UTF-16", "UTF16");
    }
    
    public int countChars(final byte[] array, final int n, final int n2) {
        return n2;
    }
    
    public char[] convert(final byte[] array, final int n, final int n2) {
        final int countChars = this.countChars(array, n, n2);
        if (countChars == -1) {
            return new char[0];
        }
        final char[] array2 = new char[countChars];
        this.convert(array, n, array2, 0, countChars);
        return array2;
    }
    
    public int convert(final byte[] array, final int n, final int n2, final CharBuffer charBuffer) {
        int n3 = this.countChars(array, n, n2);
        if (n3 == -1) {
            return n3;
        }
        if (n3 > charBuffer.getSize()) {
            n3 = charBuffer.getSize();
        }
        final int offset = charBuffer.getOffset();
        final int convert = this.convert(array, n, charBuffer.getChars(), offset, n3);
        charBuffer.setPos(offset + n3);
        charBuffer.setOffset(offset + n3);
        return convert;
    }
    
    public int convert(final byte[] array, int n, final char[] array2, int n2, final int n3) {
        if (CharacterConverter.useNative) {
            return this.convertImpl(array, n, array2, n2, n3);
        }
        int n4 = n3;
        while (--n4 >= 0) {
            array2[n2++] = (char)(array[n++] & 0xFF);
        }
        return n;
    }
    
    private native int convertImpl(final byte[] p0, final int p1, final char[] p2, final int p3, final int p4);
    
    public byte[] convert(final char[] array, int i, final int n) {
        if (CharacterConverter.useNative) {
            return this.convertImpl(array, i, n);
        }
        final int n2 = i + n;
        int n3 = 0;
        final byte[] array2 = new byte[n];
        while (i < n2) {
            final char c = array[i++];
            if (c > '\u00ff') {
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
    
    private native byte[] convertImpl(final char[] p0, final int p1, final int p2);
    
    public static CharacterConverter getConverter(String name) {
        final char[] array = new char[name.length()];
        for (int i = 0; i < array.length; ++i) {
            array[i] = Character.toUpperCase(name.charAt(i));
        }
        name = new String(array);
        String s = (String)CharacterConverter.mappings.get(name);
        if (s == null && CharacterConverter.mappings.size() != 0) {
            for (int j = 0; j < array.length; ++j) {
                if (array[j] == '_') {
                    array[j] = '-';
                }
            }
            name = new String(array);
            s = (String)CharacterConverter.mappings.get(name);
        }
        if (s != null) {
            name = s;
        }
        Class clazz;
        try {
            clazz = Class.forName("com.ibm.oti.io.CharacterConverter_" + name);
        }
        catch (final ClassNotFoundException ex) {
            if (CharacterConverter.mappings.size() != 0) {
                return getNativeConverter(name);
            }
            initializeMappings();
            String s2 = (String)CharacterConverter.mappings.get(name);
            if (s2 == null) {
                for (int k = 0; k < array.length; ++k) {
                    if (array[k] == '_') {
                        array[k] = '-';
                    }
                }
                name = new String(array);
                s2 = (String)CharacterConverter.mappings.get(name);
            }
            if (s2 == null) {
                return getNativeConverter(name);
            }
            try {
                clazz = Class.forName("com.ibm.oti.io.CharacterConverter_" + s2);
            }
            catch (final ClassNotFoundException ex2) {
                return getNativeConverter(s2);
            }
        }
        try {
            final CharacterConverter characterConverter = (CharacterConverter)clazz.newInstance();
            characterConverter.setName(name);
            return characterConverter;
        }
        catch (final IllegalAccessException ex3) {
            return null;
        }
        catch (final InstantiationException ex4) {
            return null;
        }
    }
    
    private static CharacterConverter getNativeConverter(final String s) {
        boolean b = NativeCharacterConverter.supportsNativeConversion();
        NativeCharacterConverter nativeCharacterConverter = null;
        if (b) {
            nativeCharacterConverter = new NativeCharacterConverter();
            b = nativeCharacterConverter.supportsCodePage(s);
        }
        if (b) {
            nativeCharacterConverter.setJavaEncoding(s);
            nativeCharacterConverter.setName(s);
            return nativeCharacterConverter;
        }
        return null;
    }
    
    public static CharacterConverter getDefaultConverter(final String s) {
        CharacterConverter characterConverter = getConverter(s);
        if (characterConverter == null) {
            characterConverter = getConverter("ISO8859_1");
        }
        if (characterConverter == null) {
            return new CharacterConverter();
        }
        return characterConverter;
    }
    
    public boolean isCalled(final String s) {
        return this.name.equals(s);
    }
    
    public void setName(final String name) {
        this.name = name;
    }
    
    public CharacterConverter getModeless() {
        return this;
    }
    
    public byte[] getClosingBytes() {
        return CharacterConverter.EMPTY;
    }
}
