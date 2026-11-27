/*
 * Decompiled with CFR 0.152.
 */
package java.text;

import com.ibm.oti.locale.Locale;
import com.ibm.oti.util.ExtendedResourceBundle;
import java.io.IOException;
import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
import java.io.ObjectStreamField;
import java.io.Serializable;
import java.text.Format;
import java.util.Arrays;

public final class DecimalFormatSymbols
implements Cloneable,
Serializable {
    private static final long serialVersionUID = 5772796243397350300L;
    private final int ZeroDigit;
    private final int Digit;
    private final int DecimalSeparator;
    private final int GroupingSeparator;
    private final int PatternSeparator;
    private final int Percent;
    private final int PerMill;
    private final int Exponent;
    private final int MonetaryDecimalSeparator;
    private final int MinusSign;
    transient char[] patternChars;
    private String infinity;
    private String NaN;
    private String currencySymbol;
    private String intlCurrencySymbol;
    private static final ObjectStreamField[] serialPersistentFields;

    static {
        ObjectStreamField[] objectStreamFieldArray = new ObjectStreamField[15];
        Class clazz = java.lang.String.class;
        objectStreamFieldArray[0] = new ObjectStreamField("currencySymbol", clazz);
        objectStreamFieldArray[1] = new ObjectStreamField("decimalSeparator", Character.TYPE);
        objectStreamFieldArray[2] = new ObjectStreamField("digit", Character.TYPE);
        objectStreamFieldArray[3] = new ObjectStreamField("exponential", Character.TYPE);
        objectStreamFieldArray[4] = new ObjectStreamField("groupingSeparator", Character.TYPE);
        Class clazz2 = java.lang.String.class;
        objectStreamFieldArray[5] = new ObjectStreamField("infinity", clazz2);
        Class clazz3 = java.lang.String.class;
        objectStreamFieldArray[6] = new ObjectStreamField("intlCurrencySymbol", clazz3);
        objectStreamFieldArray[7] = new ObjectStreamField("minusSign", Character.TYPE);
        objectStreamFieldArray[8] = new ObjectStreamField("monetarySeparator", Character.TYPE);
        Class clazz4 = java.lang.String.class;
        objectStreamFieldArray[9] = new ObjectStreamField("NaN", clazz4);
        objectStreamFieldArray[10] = new ObjectStreamField("patternSeparator", Character.TYPE);
        objectStreamFieldArray[11] = new ObjectStreamField("percent", Character.TYPE);
        objectStreamFieldArray[12] = new ObjectStreamField("perMill", Character.TYPE);
        objectStreamFieldArray[13] = new ObjectStreamField("serialVersionOnStream", Integer.TYPE);
        objectStreamFieldArray[14] = new ObjectStreamField("zeroDigit", Character.TYPE);
        serialPersistentFields = objectStreamFieldArray;
    }

    public DecimalFormatSymbols() {
        this(java.util.Locale.getDefault());
    }

    public DecimalFormatSymbols(java.util.Locale locale) {
        this.ZeroDigit = 0;
        this.Digit = 1;
        this.DecimalSeparator = 2;
        this.GroupingSeparator = 3;
        this.PatternSeparator = 4;
        this.Percent = 5;
        this.PerMill = 6;
        this.Exponent = 7;
        this.MonetaryDecimalSeparator = 8;
        this.MinusSign = 9;
        ExtendedResourceBundle extendedResourceBundle = (ExtendedResourceBundle)Format.getBundle(locale);
        this.patternChars = ((String)extendedResourceBundle.getObject(Locale.DECIMAL_PATTERN_CHARS)).toCharArray();
        this.infinity = (String)extendedResourceBundle.getObject(Locale.INFINITY);
        this.NaN = (String)extendedResourceBundle.getObject(Locale.NAN);
        this.currencySymbol = (String)extendedResourceBundle.getObject(Locale.CURRENCY_SYMBOL);
        this.intlCurrencySymbol = (String)extendedResourceBundle.getObject(Locale.INTL_CURRENCY_SYMBOL);
    }

    public Object clone() {
        try {
            DecimalFormatSymbols decimalFormatSymbols = (DecimalFormatSymbols)super.clone();
            decimalFormatSymbols.patternChars = (char[])this.patternChars.clone();
            return decimalFormatSymbols;
        }
        catch (CloneNotSupportedException cloneNotSupportedException) {
            return null;
        }
    }

    public boolean equals(Object object) {
        if (this == object) {
            return true;
        }
        if (!(object instanceof DecimalFormatSymbols)) {
            return false;
        }
        DecimalFormatSymbols decimalFormatSymbols = (DecimalFormatSymbols)object;
        return Arrays.equals(this.patternChars, decimalFormatSymbols.patternChars) && this.infinity.equals(decimalFormatSymbols.infinity) && this.NaN.equals(decimalFormatSymbols.NaN) && this.currencySymbol.equals(decimalFormatSymbols.currencySymbol) && this.intlCurrencySymbol.equals(decimalFormatSymbols.intlCurrencySymbol);
    }

    public String getInternationalCurrencySymbol() {
        return this.intlCurrencySymbol;
    }

    public String getCurrencySymbol() {
        return this.currencySymbol;
    }

    public char getDecimalSeparator() {
        return this.patternChars[2];
    }

    public char getDigit() {
        return this.patternChars[1];
    }

    public char getGroupingSeparator() {
        return this.patternChars[3];
    }

    public String getInfinity() {
        return this.infinity;
    }

    String getLocalPatternChars() {
        return new String(this.patternChars, 0, this.patternChars.length - 2);
    }

    public char getMinusSign() {
        return this.patternChars[9];
    }

    public char getMonetaryDecimalSeparator() {
        return this.patternChars[8];
    }

    public String getNaN() {
        return this.NaN;
    }

    public char getPatternSeparator() {
        return this.patternChars[4];
    }

    public char getPercent() {
        return this.patternChars[5];
    }

    public char getPerMill() {
        return this.patternChars[6];
    }

    public char getZeroDigit() {
        return this.patternChars[0];
    }

    char getExponential() {
        return this.patternChars[7];
    }

    public int hashCode() {
        return new String(this.patternChars).hashCode() + this.infinity.hashCode() + this.NaN.hashCode() + this.currencySymbol.hashCode() + this.intlCurrencySymbol.hashCode();
    }

    public void setInternationalCurrencySymbol(String string) {
        this.intlCurrencySymbol = string;
    }

    public void setCurrencySymbol(String string) {
        this.currencySymbol = string;
    }

    public void setDecimalSeparator(char c) {
        this.patternChars[2] = c;
    }

    public void setDigit(char c) {
        this.patternChars[1] = c;
    }

    public void setGroupingSeparator(char c) {
        this.patternChars[3] = c;
    }

    public void setInfinity(String string) {
        this.infinity = string;
    }

    public void setMinusSign(char c) {
        this.patternChars[9] = c;
    }

    public void setMonetaryDecimalSeparator(char c) {
        this.patternChars[8] = c;
    }

    public void setNaN(String string) {
        this.NaN = string;
    }

    public void setPatternSeparator(char c) {
        this.patternChars[4] = c;
    }

    public void setPercent(char c) {
        this.patternChars[5] = c;
    }

    public void setPerMill(char c) {
        this.patternChars[6] = c;
    }

    public void setZeroDigit(char c) {
        this.patternChars[0] = c;
    }

    void setExponential(char c) {
        this.patternChars[7] = c;
    }

    private void writeObject(ObjectOutputStream objectOutputStream) throws IOException {
        ObjectOutputStream.PutField putField = objectOutputStream.putFields();
        putField.put("currencySymbol", this.currencySymbol);
        putField.put("decimalSeparator", this.getDecimalSeparator());
        putField.put("digit", this.getDigit());
        putField.put("exponential", this.getExponential());
        putField.put("groupingSeparator", this.getGroupingSeparator());
        putField.put("infinity", this.infinity);
        putField.put("intlCurrencySymbol", this.intlCurrencySymbol);
        putField.put("minusSign", this.getMinusSign());
        putField.put("monetarySeparator", this.getMonetaryDecimalSeparator());
        putField.put("NaN", this.NaN);
        putField.put("patternSeparator", this.getPatternSeparator());
        putField.put("percent", this.getPercent());
        putField.put("perMill", this.getPerMill());
        putField.put("serialVersionOnStream", 1);
        putField.put("zeroDigit", this.getZeroDigit());
        objectOutputStream.writeFields();
    }

    private void readObject(ObjectInputStream objectInputStream) throws IOException, ClassNotFoundException {
        ObjectInputStream.GetField getField = objectInputStream.readFields();
        this.patternChars = new char[10];
        this.currencySymbol = (String)getField.get("currencySymbol", "");
        this.setDecimalSeparator(getField.get("decimalSeparator", '.'));
        this.setDigit(getField.get("digit", '#'));
        this.setGroupingSeparator(getField.get("groupingSeparator", ','));
        this.infinity = (String)getField.get("infinity", "");
        this.intlCurrencySymbol = (String)getField.get("intlCurrencySymbol", "");
        this.setMinusSign(getField.get("minusSign", '-'));
        this.NaN = (String)getField.get("NaN", "");
        this.setPatternSeparator(getField.get("patternSeparator", ';'));
        this.setPercent(getField.get("percent", '%'));
        this.setPerMill(getField.get("perMill", '\u2030'));
        this.setZeroDigit(getField.get("zeroDigit", '0'));
        if (getField.get("serialVersionOnStream", 0) == 0) {
            this.setMonetaryDecimalSeparator(this.getDecimalSeparator());
            this.setExponential('E');
        } else {
            this.setMonetaryDecimalSeparator(getField.get("monetarySeparator", '.'));
            this.setExponential(getField.get("exponential", 'E'));
        }
    }
}

