/*
 * Decompiled with CFR 0.152.
 */
package java.text;

import com.ibm.oti.locale.Locale;
import com.ibm.oti.util.ExtendedResourceBundle;
import com.ibm.oti.util.Msg;
import java.io.IOException;
import java.io.InvalidObjectException;
import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
import java.io.ObjectStreamField;
import java.text.DecimalFormat;
import java.text.DecimalFormatSymbols;
import java.text.FieldPosition;
import java.text.Format;
import java.text.ParseException;
import java.text.ParsePosition;

public abstract class NumberFormat
extends Format {
    private static final long serialVersionUID = -2308460125733713944L;
    public static final int INTEGER_FIELD = 0;
    public static final int FRACTION_FIELD = 1;
    private boolean groupingUsed = true;
    private boolean parseIntegerOnly = false;
    private int maximumIntegerDigits = 40;
    private int minimumIntegerDigits = 1;
    private int maximumFractionDigits = 3;
    private int minimumFractionDigits = 0;
    private static final ObjectStreamField[] serialPersistentFields = new ObjectStreamField[]{new ObjectStreamField("groupingUsed", Boolean.TYPE), new ObjectStreamField("maxFractionDigits", Byte.TYPE), new ObjectStreamField("maximumFractionDigits", Integer.TYPE), new ObjectStreamField("maximumIntegerDigits", Integer.TYPE), new ObjectStreamField("maxIntegerDigits", Byte.TYPE), new ObjectStreamField("minFractionDigits", Byte.TYPE), new ObjectStreamField("minimumFractionDigits", Integer.TYPE), new ObjectStreamField("minimumIntegerDigits", Integer.TYPE), new ObjectStreamField("minIntegerDigits", Byte.TYPE), new ObjectStreamField("parseIntegerOnly", Boolean.TYPE), new ObjectStreamField("serialVersionOnStream", Integer.TYPE)};

    public Object clone() {
        return super.clone();
    }

    public boolean equals(Object object) {
        if (object == this) {
            return true;
        }
        if (!(object instanceof NumberFormat)) {
            return false;
        }
        NumberFormat numberFormat = (NumberFormat)object;
        return this.groupingUsed == numberFormat.groupingUsed && this.parseIntegerOnly == numberFormat.parseIntegerOnly && this.maximumFractionDigits == numberFormat.maximumFractionDigits && this.maximumIntegerDigits == numberFormat.maximumIntegerDigits && this.minimumFractionDigits == numberFormat.minimumFractionDigits && this.minimumIntegerDigits == numberFormat.minimumIntegerDigits;
    }

    public final String format(double d) {
        return this.format(d, new StringBuffer(), new FieldPosition(0)).toString();
    }

    public abstract StringBuffer format(double var1, StringBuffer var3, FieldPosition var4);

    public final String format(long l) {
        return this.format(l, new StringBuffer(), new FieldPosition(0)).toString();
    }

    public abstract StringBuffer format(long var1, StringBuffer var3, FieldPosition var4);

    public final StringBuffer format(Object object, StringBuffer stringBuffer, FieldPosition fieldPosition) {
        if (object instanceof Number) {
            long l;
            double d = ((Number)object).doubleValue();
            if (d == (double)(l = ((Number)object).longValue())) {
                return this.format(l, stringBuffer, fieldPosition);
            }
            return this.format(d, stringBuffer, fieldPosition);
        }
        throw new IllegalArgumentException();
    }

    public static java.util.Locale[] getAvailableLocales() {
        return java.util.Locale.getAvailableLocales();
    }

    public static final NumberFormat getCurrencyInstance() {
        return NumberFormat.getCurrencyInstance(java.util.Locale.getDefault());
    }

    public static NumberFormat getCurrencyInstance(java.util.Locale locale) {
        return NumberFormat.getInstance(locale, Locale.CURRENCY);
    }

    public static final NumberFormat getInstance() {
        return NumberFormat.getNumberInstance();
    }

    public static NumberFormat getInstance(java.util.Locale locale) {
        return NumberFormat.getNumberInstance(locale);
    }

    static NumberFormat getInstance(java.util.Locale locale, Integer n) {
        return new DecimalFormat(NumberFormat.getPattern(locale, n), new DecimalFormatSymbols(locale));
    }

    public int getMaximumFractionDigits() {
        return this.maximumFractionDigits;
    }

    public int getMaximumIntegerDigits() {
        return this.maximumIntegerDigits;
    }

    public int getMinimumFractionDigits() {
        return this.minimumFractionDigits;
    }

    public int getMinimumIntegerDigits() {
        return this.minimumIntegerDigits;
    }

    public static final NumberFormat getNumberInstance() {
        return NumberFormat.getNumberInstance(java.util.Locale.getDefault());
    }

    public static NumberFormat getNumberInstance(java.util.Locale locale) {
        return NumberFormat.getInstance(locale, Locale.NUMBER);
    }

    static String getPattern(java.util.Locale locale, Integer n) {
        ExtendedResourceBundle extendedResourceBundle = (ExtendedResourceBundle)Format.getBundle(locale);
        return (String)extendedResourceBundle.getObject(n);
    }

    public static final NumberFormat getPercentInstance() {
        return NumberFormat.getPercentInstance(java.util.Locale.getDefault());
    }

    public static NumberFormat getPercentInstance(java.util.Locale locale) {
        return NumberFormat.getInstance(locale, Locale.PERCENT);
    }

    public int hashCode() {
        return (this.groupingUsed ? 1231 : 1237) + (this.parseIntegerOnly ? 1231 : 1237) + this.maximumFractionDigits + this.maximumIntegerDigits + this.minimumFractionDigits + this.minimumIntegerDigits;
    }

    public boolean isGroupingUsed() {
        return this.groupingUsed;
    }

    public boolean isParseIntegerOnly() {
        return this.parseIntegerOnly;
    }

    public Number parse(String string) throws ParseException {
        ParsePosition parsePosition = new ParsePosition(0);
        Number number = this.parse(string, parsePosition);
        if (parsePosition.getErrorIndex() != -1 || parsePosition.getIndex() == 0) {
            throw new ParseException(null, parsePosition.getErrorIndex());
        }
        return number;
    }

    public abstract Number parse(String var1, ParsePosition var2);

    public final Object parseObject(String string, ParsePosition parsePosition) {
        return this.parse(string, parsePosition);
    }

    public void setGroupingUsed(boolean bl) {
        this.groupingUsed = bl;
    }

    public void setMaximumFractionDigits(int n) {
        int n2 = this.maximumFractionDigits = n < 0 ? 0 : n;
        if (this.maximumFractionDigits < this.minimumFractionDigits) {
            this.minimumFractionDigits = this.maximumFractionDigits;
        }
    }

    public void setMaximumIntegerDigits(int n) {
        int n2 = this.maximumIntegerDigits = n < 0 ? 0 : n;
        if (this.maximumIntegerDigits < this.minimumIntegerDigits) {
            this.minimumIntegerDigits = this.maximumIntegerDigits;
        }
    }

    public void setMinimumFractionDigits(int n) {
        int n2 = this.minimumFractionDigits = n < 0 ? 0 : n;
        if (this.maximumFractionDigits < this.minimumFractionDigits) {
            this.maximumFractionDigits = this.minimumFractionDigits;
        }
    }

    public void setMinimumIntegerDigits(int n) {
        int n2 = this.minimumIntegerDigits = n < 0 ? 0 : n;
        if (this.maximumIntegerDigits < this.minimumIntegerDigits) {
            this.maximumIntegerDigits = this.minimumIntegerDigits;
        }
    }

    public void setParseIntegerOnly(boolean bl) {
        this.parseIntegerOnly = bl;
    }

    private void writeObject(ObjectOutputStream objectOutputStream) throws IOException {
        ObjectOutputStream.PutField putField = objectOutputStream.putFields();
        putField.put("groupingUsed", this.groupingUsed);
        putField.put("maxFractionDigits", this.maximumFractionDigits < 127 ? (byte)this.maximumFractionDigits : (byte)127);
        putField.put("maximumFractionDigits", this.maximumFractionDigits);
        putField.put("maximumIntegerDigits", this.maximumIntegerDigits);
        putField.put("maxIntegerDigits", this.maximumIntegerDigits < 127 ? (byte)this.maximumIntegerDigits : (byte)127);
        putField.put("minFractionDigits", this.minimumFractionDigits < 127 ? (byte)this.minimumFractionDigits : (byte)127);
        putField.put("minimumFractionDigits", this.minimumFractionDigits);
        putField.put("minimumIntegerDigits", this.minimumIntegerDigits);
        putField.put("minIntegerDigits", this.minimumIntegerDigits < 127 ? (byte)this.minimumIntegerDigits : (byte)127);
        putField.put("parseIntegerOnly", this.parseIntegerOnly);
        putField.put("serialVersionOnStream", 1);
        objectOutputStream.writeFields();
    }

    private void readObject(ObjectInputStream objectInputStream) throws IOException, ClassNotFoundException {
        ObjectInputStream.GetField getField = objectInputStream.readFields();
        this.groupingUsed = getField.get("groupingUsed", true);
        this.parseIntegerOnly = getField.get("parseIntegerOnly", false);
        if (getField.get("serialVersionOnStream", 0) == 0) {
            this.maximumFractionDigits = getField.get("maxFractionDigits", (byte)3);
            this.maximumIntegerDigits = getField.get("maxIntegerDigits", (byte)40);
            this.minimumFractionDigits = getField.get("minFractionDigits", (byte)0);
            this.minimumIntegerDigits = getField.get("minIntegerDigits", (byte)1);
        } else {
            this.maximumFractionDigits = getField.get("maximumFractionDigits", 3);
            this.maximumIntegerDigits = getField.get("maximumIntegerDigits", 40);
            this.minimumFractionDigits = getField.get("minimumFractionDigits", 0);
            this.minimumIntegerDigits = getField.get("minimumIntegerDigits", 1);
        }
        if (this.minimumIntegerDigits > this.maximumIntegerDigits || this.minimumFractionDigits > this.maximumFractionDigits) {
            throw new InvalidObjectException(Msg.getString("K00fa"));
        }
        if (this.minimumIntegerDigits < 0 || this.maximumIntegerDigits < 0 || this.minimumFractionDigits < 0 || this.maximumFractionDigits < 0) {
            throw new InvalidObjectException(Msg.getString("K00fb"));
        }
    }
}

