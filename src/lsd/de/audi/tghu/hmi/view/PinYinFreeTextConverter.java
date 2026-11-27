// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view;

import java.util.HashMap;
import java.io.DataInputStream;
import java.io.InputStream;
import java.io.IOException;
import java.io.FileNotFoundException;
import java.io.UnsupportedEncodingException;
import de.audi.tghu.hmi.view.ISpellerController;
import java.io.FilterInputStream;

public class PinYinFreeTextConverter
{
    private static final String pinYinResourcePath = "resources/WidgetsHWG/china/";
    public static final int MAX_KANJIS = 3072;
    private static final String DELIMITER = "_";
    private static final int NONE = -1;
    private static HashMap nextValidCharsString;
    private static HashMap kanjisString;
    private static final char[] possibleKanjis;
    private static int numberOfKanjis;
    
    public static String getValidPinYinChars(StringBuffer stringBuffer) {
        String string = "";
        char c = ' ';
        char[] cArray = new char[25];
        int n = 0;
        if (stringBuffer.length() == 0) {
            String string2 = PinYinFreeTextConverter.getCompleteNextValidCharsString('_');
            string2 = string2.toUpperCase();
            string2.getChars(0, string2.length(), cArray, 0);
            n = string2.length();
        } else {
            c = stringBuffer.charAt(0);
            String string3 = PinYinFreeTextConverter.getCompleteNextValidCharsString(c);
            string3 = string3.toUpperCase();
            int n2 = string3.length();
            int n3 = 0;
            string = PinYinFreeTextConverter.getCurrentDelimiter(stringBuffer);
            for (int i = 0; i < n2; ++i) {
                if ((n3 = string3.indexOf(string, n3)) == -1) {
                    break;
                }
                n3 += string.length();
                char c2 = string3.charAt(n3);
                if (c2 != ':' && !PinYinFreeTextConverter.charArrayContains(cArray, c2)) {
                    cArray[n++] = c2;
                }
            }
            if (n == 0) {
                ISpellerController.spellerLogCh.log(1000000, "SpellerController#getValidPinYinChars validCharsBufferIndex is 0 - error while determing valid characters. spelledInCharaters: %1 currentDelimiter: %2", (Object)stringBuffer, (Object)string);
            } else if (n == 1) {
                // empty if block
            }
            ISpellerController.spellerLogCh.log(10000000, "SpellerControllerChina#getValidPinYinChars validCharsBuffer: %1", (Object)new String(cArray, 0, n));
        }
        return new String(cArray, 0, n);
    }
    
    private static String getCurrentDelimiter(final StringBuffer sb) {
        final int length = sb.length();
        if (length > 1) {
            return "_" + sb.substring(1, length);
        }
        return "_";
    }
    
    private static boolean charArrayContains(final char[] array, final char c) {
        boolean b = false;
        for (int i = 0; i < array.length; ++i) {
            if (array[i] == c) {
                b = true;
                break;
            }
            if (array[i] == '\0') {
                break;
            }
        }
        return b;
    }
    
    private static String getCompleteNextValidCharsString(final char c) {
        final Character c2 = new Character(c);
        String loadPinYinString = (String)PinYinFreeTextConverter.nextValidCharsString.get(c2);
        if (loadPinYinString == null) {
            loadPinYinString = loadPinYinString(c, "Follow.pinyin");
            PinYinFreeTextConverter.nextValidCharsString.put(c2, loadPinYinString);
        }
        return loadPinYinString;
    }
    
    public static boolean isValidFullPinYin(StringBuffer stringBuffer) {
        if (stringBuffer.length() > 0) {
            char c = stringBuffer.charAt(0);
            String string = PinYinFreeTextConverter.getCompleteNextValidCharsString(c);
            string = string.toUpperCase();
            int n = string.length();
            int n2 = 0;
            String string2 = PinYinFreeTextConverter.getCurrentDelimiter(stringBuffer);
            boolean bl = false;
            for (int i = 0; i < n; ++i) {
                if ((n2 = string.indexOf(string2, n2)) == -1) {
                    break;
                }
                n2 += string2.length();
                char c2 = string.charAt(n2);
                if (c2 == ':') {
                    bl = true;
                    break;
                }
            }
            return bl;
        }
        return false;
    }
    
    public static char[] getPossibleKanjis(final StringBuffer sb, final int n) {
        String currentDelimiter = getCurrentDelimiter(sb);
        final char char1 = sb.charAt(0);
        final Character c = new Character(char1);
        String loadPinYinString = (String)PinYinFreeTextConverter.kanjisString.get(c);
        if (loadPinYinString == null) {
            loadPinYinString = loadPinYinString(char1, ".pinyin");
            PinYinFreeTextConverter.kanjisString.put(c, loadPinYinString);
        }
        currentDelimiter = currentDelimiter.toLowerCase();
        int index = 0;
        PinYinFreeTextConverter.numberOfKanjis = 0;
        for (int i = 0; i < n; ++i) {
            index = loadPinYinString.indexOf(currentDelimiter, index);
            if (index == -1) {
                break;
            }
            index = loadPinYinString.indexOf(58, index);
            loadPinYinString.getChars(++index, index + 1, PinYinFreeTextConverter.possibleKanjis, i);
            PinYinFreeTextConverter.numberOfKanjis = i + 1;
        }
        return PinYinFreeTextConverter.possibleKanjis;
    }
    
    public static int getNumberOfKanjs() {
        return PinYinFreeTextConverter.numberOfKanjis;
    }
    
    protected static ClassLoader getResourceClassLoader() {
        final ClassLoader classLoader = PinYinFreeTextConverter.class.getClassLoader();
        return (classLoader != null) ? classLoader : ClassLoader.getSystemClassLoader();
    }
    
    private static String loadPinYinString(char c, String string) {
        DataInputStream dataInputStream = null;
        byte[] byArray = null;
        int n = 0;
        try {
            InputStream inputStream = PinYinFreeTextConverter.getResourceClassLoader().getResourceAsStream(pinYinResourcePath + c + string);
            if (inputStream == null) {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#loadPinYinString resource stream is null: %1", inputStream);
            }
            dataInputStream = new DataInputStream(inputStream);
            int n2 = dataInputStream.readInt();
            ISpellerController.spellerLogCh.log(10000000, "SpellerControllerChina#loadPinYinString length of file: %1", (long)n2);
            byArray = new byte[n2];
            int n3 = 0;
            int i = 0;
            while (n3 != -1) {
                if (i >= byArray.length) {
                    break;
                }
                n3 = dataInputStream.read(byArray, i, byArray.length - i);
                if (n3 > 0) {
                    n += n3;
                }
                i += n3;
            }
        }
        catch (FileNotFoundException fileNotFoundException) {
            ISpellerController.spellerLogCh.log(1000, "SpellerControllerChina#loadPinYinString file not found - speller not operational - returning dummy character set", (Throwable)fileNotFoundException);
            byArray = new byte[]{2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 42, 0, 43};
        }
        catch (IOException iOException) {
            ISpellerController.spellerLogCh.log(1000, "SpellerControllerChina#loadPinYinString io exception occured while reading - speller not operational - returning dummy character set", (Throwable)iOException);
            byArray = new byte[]{2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 42, 0, 43};
        }
        finally {
            try {
                if (dataInputStream != null) {
                    dataInputStream.close();
                }
            }
            catch (IOException iOException) {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#loadPinYinString trying to close DataInputStream dis: %1", (Object)dataInputStream);
            }
        }
        String result = null;
        try {
            result = new String(byArray, 0, n, "UTF-8");
        }
        catch (UnsupportedEncodingException unsupportedEncodingException) {
            ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#loadPinYinString trying to convert read content to String in UTF-8 encoding: %1", (Throwable)unsupportedEncodingException);
        }
        return result;
    }
    
    static {
        PinYinFreeTextConverter.nextValidCharsString = new HashMap(25);
        PinYinFreeTextConverter.kanjisString = new HashMap(25);
        possibleKanjis = new char[3072];
        PinYinFreeTextConverter.numberOfKanjis = 0;
    }
}
