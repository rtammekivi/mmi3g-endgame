// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view;

import java.io.UnsupportedEncodingException;
import java.util.HashMap;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.FileNotFoundException;

public abstract class AbstractSpellerCharacterSet2 implements ISpellerCharacterSet, WidgetConstants
{
    protected static final int MAINCHAR_ARRAY_SIZE = 35;
    protected static String charSetPath;
    protected static final int CHARS_MAX_LENGTH = 128;
    protected static char[] validCharsArr;
    protected boolean charSetDisabled;
    protected int highlightedPosition;
    protected CharSet characterSet;
    protected HMITerminalImpl terminal;
    protected ISpellerController spellerController;
    private static final int BYTE_CHAR_COUNT = 0;
    private static final int BYTE_SUBCHAR_COUNT = 1;
    private static final int CONTENT_DATA_INDEX = 2;
    private static final int BYTE_DELTA_X = 2;
    private static final int BYTE_DELTA_Y = 3;
    private static final int BYTE_DELTA_W = 0;
    private static final int BYTE_FLAGS = 1;
    protected int language;
    protected String countryAbbreviation;
    public static boolean charSetCacheActive;
    protected static HashMap loadedCharSets;
    
    public AbstractSpellerCharacterSet2() {
        this.highlightedPosition = -1;
        this.characterSet = null;
        this.spellerController = null;
        this.language = 0;
        this.countryAbbreviation = null;
        AbstractSpellerCharacterSet2.charSetPath = System.getProperty("SpellerCharacterSetPath");
        if (AbstractSpellerCharacterSet2.charSetPath == null) {
            ISpellerController.spellerLogCh.log(1000, "AbstractSpellerCharacterSet2#constructor no path to speller characterset found - can't find characters for speller");
        }
    }
    
    public void initialize(final HMITerminalImpl terminal) {
        this.terminal = terminal;
    }
    
    public void setLanguage(final int language) {
        this.language = language;
    }
    
    public void setCountry(final String countryAbbreviation) {
        this.countryAbbreviation = countryAbbreviation;
    }
    
    public int getNearestCharacterPosition(int i) {
        int i2 = -1;
        int i3 = -1;
        int i4 = -1;
        int length = getLength();
        int i5 = 0;
        int i6 = 0;
        for (int i7 = i; i7 < length; i7++) {
            if (isPositionEnabled(i7)) {
                i3 = i7;
                break;
            }
            i5++;
        }
        for (int i8 = i; i8 >= 0; i8--) {
            if (isPositionEnabled(i8)) {
                i4 = i8;
                break;
            }
            i6++;
        }
        if (i3 != -1) {
            if (i4 != -1) {
                int i9 = i6 < i5 ? i4 : i3;
                i2 = i9;
            } else {
                i2 = i3;
            }
        } else if (i4 != -1) {
            i2 = i4;
        }
        return i2;
    }
    
    public void storeCharSet() {
        if (this.characterSet == null) {
            ISpellerController.spellerLogCh.log(10000, "AbstractSpellerCharacterSet2#storeCharSet characterSet: %1 - should never happen - possible changes cannot be stored", this.characterSet);
            return;
        }
        if (!this.characterSet.hasBeenEdited()) {
            ISpellerController.spellerLogCh.log(1000000, "AbstractSpellerCharacterSet2#storeCharSet no changes found, no file written.");
            return;
        }
        final int[] deltaX = this.characterSet.getDeltaX();
        final int[] deltaY = this.characterSet.getDeltaY();
        final float[] deltaW = this.characterSet.getDeltaW();
        final byte[] flags = this.characterSet.getFlags();
        if (this.checkConsistency(deltaX, deltaY, deltaW, flags)) {
            final int length = this.characterSet.getLength();
            byte[] array = null;
            final int subcharacterLength = this.characterSet.getSubcharacterLength();
            final int n = (int)(length / subcharacterLength + 0.5f);
            int n2;
            if (n < 128 && subcharacterLength < 128) {
                n2 = 2 + (length << 2) + (length << 1);
                array = new byte[n2];
                array[0] = (byte)n;
                array[1] = (byte)subcharacterLength;
            }
            else {
                ISpellerController.spellerLogCh.log(10000, "Error: Initialization#storeCharSet too many characters in set: %1 max: 127", length);
                return;
            }
            n2 = 2 + (length << 2);
            final byte[] bytes = this.characterSet.getBytes("UTF-16BE");
            if (bytes != null) {
                for (int i = 0; i < bytes.length; ++i) {
                    array[n2 + i] = bytes[i];
                }
                int n3 = 0;
                int n4 = 0;
                int n5 = 0;
                int n6 = 0;
                for (int j = 2; j < n2; ++j) {
                    switch (j % 4) {
                        case 2: {
                            if (deltaX[n3] < -128 || deltaX[n3] > 127) {
                                ISpellerController.spellerLogCh.log(10000, "AbstractSpellerCharacterSet#storeCharSet - error position[%1]: %2 out of range -128 < x < 127  - cannot store value at: %1", n3, deltaX[n3]);
                                break;
                            }
                            array[j] = (byte)deltaX[n3++];
                            break;
                        }
                        case 3: {
                            if (deltaY[n4] < -128 || deltaY[n4] > 127) {
                                ISpellerController.spellerLogCh.log(10000, "AbstractSpellerCharacterSet#storeCharSet - error position[%1]: %2 out of range -128 < x < 127  - cannot store value at: %1", n4, deltaX[n4]);
                                break;
                            }
                            array[j] = (byte)deltaY[n4++];
                            break;
                        }
                        case 0: {
                            if (deltaW[n5] < -12.0f || deltaW[n5] > 12.0f) {
                                ISpellerController.spellerLogCh.log(10000, "AbstractSpellerCharacterSet#storeCharSet - error deltaW[%1]: %2 out of range -12 < x < 12  - cannot store value at: %1", n5, deltaW[n5]);
                                break;
                            }
                            array[j] = (byte)(deltaW[n5++] * 10.0f);
                            break;
                        }
                        case 1: {
                            if (flags[n6] < -128 || flags[n6] > 127) {
                                ISpellerController.spellerLogCh.log(10000, "AbstractSpellerCharacterSet#storeCharSet - error flags[%1]: %2 out of range -128 < x < 127  - cannot store value at: %1", n6, flags[n6]);
                                break;
                            }
                            array[j] = flags[n6++];
                            break;
                        }
                        default:
                    }
                }
                writeSCSFile(this.characterSet.getFileName(), array);
                this.characterSet.setEdited(false);
            }
            else {
                ISpellerController.spellerLogCh.log(10000, "AbstractSpellerCharacterSet#storeCharSet unsupported character encoding - cannot store file");
            }
        }
        else {
            ISpellerController.spellerLogCh.log(10000, "AbstractSpellerCharacterSet#storeCharSet inconsistent data - cannot store file");
        }
    }
    
    private boolean checkConsistency(final int[] array, final int[] array2, final float[] array3, final byte[] array4) {
        final int length = this.characterSet.getLength();
        if (length != array.length) {
            ISpellerController.spellerLogCh.log(10000, "CharSet#checkConsistency inconsistent data - characters.length: %1 != deltaX.length: %2", length, array.length);
            return false;
        }
        if (length != array2.length) {
            ISpellerController.spellerLogCh.log(10000, "CharSet#checkConsistency inconsistent data - characters.length: %1 != deltaY.length: %2", length, array2.length);
            return false;
        }
        if (length != array3.length) {
            ISpellerController.spellerLogCh.log(10000, "CharSet#checkConsistency inconsistent data - characters.length: %1 != deltaW.length: %2", length, array3.length);
            return false;
        }
        if (length != array4.length) {
            ISpellerController.spellerLogCh.log(10000, "CharSet#checkConsistency inconsistent data - characters.length: %1 != flags.length: %2", length, array4.length);
            return false;
        }
        return true;
    }
    
    private static void writeSCSFile(String string, byte[] byArray) {
        String string2 = string + ".org";
        File file = new File(string2);
        if (!file.exists()) {
            new File(string).renameTo(file);
        }
        FileOutputStream fileOutputStream = null;
        try {
            fileOutputStream = new FileOutputStream(string);
            fileOutputStream.write(byArray);
        }
        catch (FileNotFoundException fileNotFoundException) {
            fileNotFoundException.printStackTrace();
        }
        catch (IOException iOException) {
            iOException.printStackTrace();
        }
        finally {
            try {
                if (fileOutputStream != null) {
                    fileOutputStream.close();
                }
            }
            catch (IOException iOException) {
                iOException.printStackTrace();
            }
        }
    }
    
    protected static CharSet getSet(final String fileName) {
        CharSet decodeSCSStream = (CharSet)AbstractSpellerCharacterSet2.loadedCharSets.get(fileName);
        if (decodeSCSStream == null) {
            final byte[] scsFile = readSCSFile(fileName);
            if (scsFile != null) {
                decodeSCSStream = decodeSCSStream(scsFile);
                decodeSCSStream.setFileName(fileName);
            }
            if (decodeSCSStream != null && AbstractSpellerCharacterSet2.charSetCacheActive) {
                AbstractSpellerCharacterSet2.loadedCharSets.put(fileName, decodeSCSStream);
            }
        }
        return decodeSCSStream;
    }
    
    protected static byte[] readSCSFile(String string) {
        FileInputStream fileInputStream = null;
        byte[] byArray = null;
        try {
            fileInputStream = new FileInputStream(string);
            int n = fileInputStream.read();
            int n2 = fileInputStream.read();
            int n3 = n * n2;
            byArray = new byte[2 + (n3 << 2) + (n3 << 1)];
            byArray[0] = (byte)n;
            byArray[1] = (byte)n2;
            int n4 = 0;
            int i = 2;
            while (n4 != -1) {
                if (i >= byArray.length) {
                    break;
                }
                n4 = fileInputStream.read(byArray, i, byArray.length - i);
                i += n4;
            }
        }
        catch (FileNotFoundException fileNotFoundException) {
            ISpellerController.spellerLogCh.log(1000, "AbstractSpellerCharacterSet2#readFile file not found - speller not operational - returning dummy character set", (Throwable)fileNotFoundException);
            byArray = new byte[]{2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 42, 0, 43};
        }
        catch (IOException iOException) {
            ISpellerController.spellerLogCh.log(1000, "AbstractSpellerCharacterSet2#readFile io exception occured while reading - speller not operational - returning dummy character set", (Throwable)iOException);
            byArray = new byte[]{2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 42, 0, 43};
        }
        finally {
            try {
                if (fileInputStream != null) {
                    fileInputStream.close();
                }
            }
            catch (IOException iOException) {
                iOException.printStackTrace();
            }
        }
        return byArray;
    }
    
    protected static CharSet decodeSCSStream(final byte[] array) {
        final int[] array2 = new int[array[0] * array[1]];
        int n = 0;
        final int[] array3 = new int[array[0] * array[1]];
        int n2 = 0;
        final float[] array4 = new float[array[0] * array[1]];
        int n3 = 0;
        final byte[] array5 = new byte[array[0] * array[1]];
        int n4 = 0;
        char[] charArray = null;
        char[][] buildCharSetTable = null;
        final int n5 = 2 + (array[0] * array[1] << 2);
        for (int i = 2; i < n5; ++i) {
            switch (i % 4) {
                case 2: {
                    array2[n++] = array[i];
                    break;
                }
                case 3: {
                    array3[n2++] = array[i];
                    break;
                }
                case 0: {
                    array4[n3++] = array[i] / 10.0f;
                    break;
                }
                case 1: {
                    array5[n4++] = array[i];
                    break;
                }
                default:
            }
        }
        try {
            charArray = new String(array, n5, (array[0] << 1) * array[1], "UTF-16BE").toCharArray();
            if (array[1] > 1) {
                buildCharSetTable = buildCharSetTable(charArray, array[0], array[1]);
            }
        }
        catch (final UnsupportedEncodingException ex) {
            ex.printStackTrace();
        }
        return new CharSet(charArray, buildCharSetTable, array2, array3, array4, array5);
    }
    
    protected static char[][] buildCharSetTable(final char[] array, final int n, final int n2) {
        final char[][] array2 = new char[n][];
        int n3 = 0;
        for (int i = 0; i < n; ++i) {
            final char[] array3 = new char[n2];
            System.arraycopy(array, n3, array3, 0, n2);
            n3 += n2;
            array2[i] = array3;
        }
        return array2;
    }
    
    static {
        AbstractSpellerCharacterSet2.charSetPath = null;
        AbstractSpellerCharacterSet2.validCharsArr = null;
        AbstractSpellerCharacterSet2.charSetCacheActive = true;
        AbstractSpellerCharacterSet2.loadedCharSets = new HashMap();
    }

    public abstract int getLength();
    public abstract boolean isPositionEnabled(int var1);
}
