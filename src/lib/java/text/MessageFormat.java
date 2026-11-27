// 
// Decompiled by Procyon v0.6.0
// 

package java.text;

import java.io.ObjectInputStream;
import java.io.IOException;
import java.io.ObjectOutputStream;
import java.util.Date;
import java.util.Arrays;
import com.ibm.oti.util.Msg;
import java.util.Vector;
import java.io.ObjectStreamField;
import java.util.Locale;

public class MessageFormat extends Format
{
    private static final long serialVersionUID = 6479157306784022952L;
    private Locale locale;
    private transient String[] strings;
    private int[] argumentNumbers;
    private Format[] formats;
    private int maxOffset;
    private transient int maxArgumentIndex;
    private static final ObjectStreamField[] serialPersistentFields;
    
    static {
        final ObjectStreamField[] serialPersistentFields2 = new ObjectStreamField[6];
        final int n = 0;
        final String s = "argumentNumbers";
        Class clazz$0 = int[].class;
        serialPersistentFields2[n] = new ObjectStreamField(s, clazz$0);
        final int n2 = 1;
        final String s2 = "formats";
        Class clazz$2 = java.text.Format[].class;
        serialPersistentFields2[n2] = new ObjectStreamField(s2, clazz$2);
        final int n3 = 2;
        final String s3 = "locale";
        Class clazz$3 = java.util.Locale.class;
        serialPersistentFields2[n3] = new ObjectStreamField(s3, clazz$3);
        serialPersistentFields2[3] = new ObjectStreamField("maxOffset", Integer.TYPE);
        final int n4 = 4;
        final String s4 = "offsets";
        Class clazz$4 = int[].class;
        serialPersistentFields2[n4] = new ObjectStreamField(s4, clazz$4);
        final int n5 = 5;
        final String s5 = "pattern";
        Class clazz$5 = java.lang.String.class;
        serialPersistentFields2[n5] = new ObjectStreamField(s5, clazz$5);
        serialPersistentFields = serialPersistentFields2;
    }
    
    public MessageFormat(final String s) {
        this.locale = Locale.getDefault();
        this.applyPattern(s);
    }
    
    public void applyPattern(final String s) {
        final int length = s.length();
        final StringBuffer sb = new StringBuffer();
        final ParsePosition parsePosition = new ParsePosition(0);
        final Vector vector = new Vector();
        int n = 0;
        int[] argumentNumbers = new int[10];
        int maxArgumentIndex = -1;
        final Vector vector2 = new Vector();
        while (parsePosition.getIndex() < length) {
            Label_0190: {
                if (Format.upTo(s, parsePosition, sb, '{')) {
                    int index = parsePosition.getIndex();
                    if (index < length) {
                        final byte b = (byte)Character.digit(s.charAt(index++), 10);
                        if (b != -1) {
                            parsePosition.setIndex(index);
                            vector2.addElement(this.parseVariable(s, parsePosition));
                            if (n >= argumentNumbers.length) {
                                final int[] array = new int[argumentNumbers.length << 1];
                                System.arraycopy(argumentNumbers, 0, array, 0, argumentNumbers.length);
                                argumentNumbers = array;
                            }
                            if ((argumentNumbers[n++] = b) > maxArgumentIndex) {
                                maxArgumentIndex = b;
                            }
                            break Label_0190;
                        }
                    }
                    throw new IllegalArgumentException(Msg.getString("K001d"));
                }
            }
            vector.addElement(sb.toString());
            sb.setLength(0);
        }
        this.strings = new String[vector.size()];
        for (int i = 0; i < vector.size(); ++i) {
            this.strings[i] = (String)vector.elementAt(i);
        }
        this.argumentNumbers = argumentNumbers;
        this.formats = new Format[n];
        for (int j = 0; j < n; ++j) {
            this.formats[j] = (Format)vector2.elementAt(j);
        }
        this.maxOffset = n - 1;
        this.maxArgumentIndex = maxArgumentIndex;
    }
    
    public Object clone() {
        final MessageFormat messageFormat = (MessageFormat)super.clone();
        final Format[] formats = new Format[this.formats.length];
        int length = this.formats.length;
        while (--length >= 0) {
            if (this.formats[length] != null) {
                formats[length] = (Format)this.formats[length].clone();
            }
        }
        messageFormat.formats = formats;
        return messageFormat;
    }
    
    public boolean equals(final Object o) {
        if (this == o) {
            return true;
        }
        if (!(o instanceof MessageFormat)) {
            return false;
        }
        final MessageFormat messageFormat = (MessageFormat)o;
        if (this.maxOffset != messageFormat.maxOffset) {
            return false;
        }
        for (int i = 0; i <= this.maxOffset; ++i) {
            if (this.argumentNumbers[i] != messageFormat.argumentNumbers[i]) {
                return false;
            }
        }
        return this.locale.equals(messageFormat.locale) && Arrays.equals(this.strings, messageFormat.strings) && Arrays.equals(this.formats, messageFormat.formats);
    }
    
    public final StringBuffer format(final Object[] array, final StringBuffer sb, final FieldPosition fieldPosition) {
        return this.formatImpl(array, sb, fieldPosition, null);
    }
    
    private StringBuffer formatImpl(final Object[] array, final StringBuffer sb, final FieldPosition fieldPosition, final Vector vector) {
        final FieldPosition fieldPosition2 = new FieldPosition(0);
        for (int i = 0; i <= this.maxOffset; ++i) {
            sb.append(this.strings[i]);
            sb.length();
            if (array != null && this.argumentNumbers[i] < array.length) {
                final Object o = array[this.argumentNumbers[i]];
                Format format = this.formats[i];
                if (format == null || o == null) {
                    if (o instanceof Number) {
                        format = NumberFormat.getInstance();
                    }
                    else {
                        if (!(o instanceof Date)) {
                            sb.append(o);
                            continue;
                        }
                        format = DateFormat.getInstance();
                    }
                }
                if (format instanceof ChoiceFormat) {
                    final MessageFormat messageFormat = new MessageFormat(format.format(o));
                    messageFormat.setLocale(this.locale);
                    messageFormat.format(array, sb, fieldPosition2);
                }
                else {
                    format.format(o, sb, fieldPosition2);
                }
            }
            else {
                sb.append('{');
                sb.append(this.argumentNumbers[i]);
                sb.append('}');
            }
        }
        if (this.maxOffset + 1 < this.strings.length) {
            sb.append(this.strings[this.maxOffset + 1]);
        }
        return sb;
    }
    
    public final StringBuffer format(final Object o, final StringBuffer sb, final FieldPosition fieldPosition) {
        return this.format((Object[])o, sb, fieldPosition);
    }
    
    public static String format(final String s, final Object[] array) {
        return new MessageFormat(s).format(array);
    }
    
    public Format[] getFormats() {
        return (Format[])this.formats.clone();
    }
    
    private static NumberFormat getIntegerInstance(final Locale locale) {
        final NumberFormat instance = NumberFormat.getInstance(locale);
        instance.setMaximumFractionDigits(0);
        instance.setParseIntegerOnly(true);
        return instance;
    }
    
    public Locale getLocale() {
        return this.locale;
    }
    
    public int hashCode() {
        int n = 0;
        for (int i = 0; i <= this.maxOffset; ++i) {
            n += this.argumentNumbers[i] + this.strings[i].hashCode();
            if (this.formats[i] != null) {
                n += this.formats[i].hashCode();
            }
        }
        if (this.maxOffset + 1 < this.strings.length) {
            n += this.strings[this.maxOffset + 1].hashCode();
        }
        return n + this.locale.hashCode();
    }
    
    public Object[] parse(final String s) throws ParseException {
        final ParsePosition parsePosition = new ParsePosition(0);
        final Object[] parse = this.parse(s, parsePosition);
        if (parsePosition.getErrorIndex() != -1 || parsePosition.getIndex() == 0) {
            throw new ParseException(null, parsePosition.getErrorIndex());
        }
        return parse;
    }
    
    public Object[] parse(final String s, final ParsePosition parsePosition) {
        if (s == null) {
            return new Object[0];
        }
        final ParsePosition parsePosition2 = new ParsePosition(0);
        int index = parsePosition.getIndex();
        final Object[] array = new Object[10];
        for (int i = 0; i <= this.maxOffset; ++i) {
            final String s2 = this.strings[i];
            if (!s.startsWith(s2, index)) {
                parsePosition.setErrorIndex(index);
                return null;
            }
            final int errorIndex = index + s2.length();
            final Format format = this.formats[i];
            Object o;
            if (format == null) {
                if (i + 1 < this.strings.length) {
                    final int index2 = s.indexOf(this.strings[i + 1], errorIndex);
                    if (index2 == -1) {
                        parsePosition.setErrorIndex(errorIndex);
                        return null;
                    }
                    o = s.substring(errorIndex, index2);
                    index = index2;
                }
                else {
                    o = s.substring(errorIndex);
                    index = s.length();
                }
            }
            else {
                parsePosition2.setIndex(errorIndex);
                o = format.parseObject(s, parsePosition2);
                if (parsePosition2.getErrorIndex() != -1) {
                    parsePosition.setErrorIndex(errorIndex);
                    return null;
                }
                index = parsePosition2.getIndex();
            }
            array[this.argumentNumbers[i]] = o;
        }
        if (this.maxOffset + 1 < this.strings.length) {
            final String s3 = this.strings[this.maxOffset + 1];
            if (!s.startsWith(s3, index)) {
                parsePosition.setErrorIndex(index);
                return null;
            }
            index += s3.length();
        }
        parsePosition.setIndex(index);
        return array;
    }
    
    public Object parseObject(final String s, final ParsePosition parsePosition) {
        return this.parse(s, parsePosition);
    }
    
    private int match(final String s, final ParsePosition parsePosition, final boolean b, final String[] array) {
        final int length = s.length();
        int index = parsePosition.getIndex();
        int n = -1;
        while (index < length && Character.isWhitespace(s.charAt(index))) {
            ++index;
        }
        int length2 = array.length;
        while (--length2 >= 0) {
            if (s.regionMatches(true, index, array[length2], 0, array[length2].length())) {
                n = length2;
                break;
            }
        }
        if (n == -1) {
            return -1;
        }
        int n2;
        for (n2 = index + array[n].length(); n2 < length && Character.isWhitespace(s.charAt(n2)); ++n2) {}
        if (n2 < length) {
            final char char1 = s.charAt(n2);
            if (char1 == '}' || (!b && char1 == ',')) {
                parsePosition.setIndex(n2 + 1);
                return n;
            }
        }
        return -1;
    }
    
    private Format parseVariable(final String s, final ParsePosition parsePosition) {
        final int length = s.length();
        int index = parsePosition.getIndex();
        if (index < length) {
            final char char1 = s.charAt(index++);
            if (char1 == '}' || char1 == ',') {
                parsePosition.setIndex(index);
                if (char1 == '}') {
                    return null;
                }
                final int match = this.match(s, parsePosition, false, new String[] { "time", "date", "number", "choice" });
                if (match == -1) {
                    throw new IllegalArgumentException(Msg.getString("K001f"));
                }
                final StringBuffer sb = new StringBuffer();
                final char char2 = s.charAt(parsePosition.getIndex() - 1);
                switch (match) {
                    case 0:
                    case 1: {
                        if (char2 == '}') {
                            return (match == 1) ? DateFormat.getDateInstance(2, this.locale) : DateFormat.getTimeInstance(2, this.locale);
                        }
                        int match2 = this.match(s, parsePosition, true, new String[] { "full", "long", "medium", "short" });
                        if (match2 == -1) {
                            Format.upToWithQuotes(s, parsePosition, sb, '}', '{');
                            return new SimpleDateFormat(sb.toString(), this.locale);
                        }
                        switch (match2) {
                            case 0: {
                                match2 = 0;
                                break;
                            }
                            case 1: {
                                match2 = 1;
                                break;
                            }
                            case 2: {
                                match2 = 2;
                                break;
                            }
                            case 3: {
                                match2 = 3;
                                break;
                            }
                        }
                        return (match == 1) ? DateFormat.getDateInstance(match2, this.locale) : DateFormat.getTimeInstance(match2, this.locale);
                    }
                    case 2: {
                        if (char2 == '}') {
                            return NumberFormat.getInstance();
                        }
                        final int match3 = this.match(s, parsePosition, true, new String[] { "currency", "percent", "integer" });
                        if (match3 == -1) {
                            Format.upToWithQuotes(s, parsePosition, sb, '}', '{');
                            return new DecimalFormat(sb.toString(), new DecimalFormatSymbols(this.locale));
                        }
                        switch (match3) {
                            case 0: {
                                return NumberFormat.getCurrencyInstance(this.locale);
                            }
                            case 1: {
                                return NumberFormat.getPercentInstance(this.locale);
                            }
                            default: {
                                return getIntegerInstance(this.locale);
                            }
                        }
                    }
                    default: {
                        try {
                            Format.upToWithQuotes(s, parsePosition, sb, '}', '{');
                        }
                        catch (final IllegalArgumentException ex) {}
                        return new ChoiceFormat(sb.toString());
                    }
                }
            }
        }
        throw new IllegalArgumentException(Msg.getString("K001e"));
    }
    
    public void setFormat(final int n, final Format format) {
        this.formats[n] = format;
    }
    
    public void setFormats(final Format[] array) {
        this.formats = (Format[])array.clone();
    }
    
    public void setLocale(final Locale locale) {
        this.locale = locale;
        for (int i = 0; i <= this.maxOffset; ++i) {
            final Format format = this.formats[i];
            if (format instanceof DecimalFormat) {
                this.formats[i] = new DecimalFormat(((DecimalFormat)format).toPattern(), new DecimalFormatSymbols(locale));
            }
            else if (format instanceof SimpleDateFormat) {
                this.formats[i] = new SimpleDateFormat(((SimpleDateFormat)format).toPattern(), locale);
            }
        }
    }
    
    private String decodeDecimalFormat(final StringBuffer sb, final Format format) {
        sb.append(",number");
        if (!format.equals(NumberFormat.getNumberInstance(this.locale))) {
            if (format.equals(getIntegerInstance(this.locale))) {
                sb.append(",integer");
            }
            else if (format.equals(NumberFormat.getCurrencyInstance(this.locale))) {
                sb.append(",currency");
            }
            else {
                if (!format.equals(NumberFormat.getPercentInstance(this.locale))) {
                    sb.append(',');
                    return ((DecimalFormat)format).toPattern();
                }
                sb.append(",percent");
            }
        }
        return null;
    }
    
    private String decodeSimpleDateFormat(final StringBuffer sb, final Format format) {
        if (format.equals(DateFormat.getTimeInstance(2, this.locale))) {
            sb.append(",time");
        }
        else if (format.equals(DateFormat.getDateInstance(2, this.locale))) {
            sb.append(",date");
        }
        else if (format.equals(DateFormat.getTimeInstance(3, this.locale))) {
            sb.append(",time,short");
        }
        else if (format.equals(DateFormat.getDateInstance(3, this.locale))) {
            sb.append(",date,short");
        }
        else if (format.equals(DateFormat.getTimeInstance(1, this.locale))) {
            sb.append(",time,long");
        }
        else if (format.equals(DateFormat.getDateInstance(1, this.locale))) {
            sb.append(",date,long");
        }
        else if (format.equals(DateFormat.getTimeInstance(0, this.locale))) {
            sb.append(",time,full");
        }
        else {
            if (!format.equals(DateFormat.getDateInstance(0, this.locale))) {
                sb.append(",date,");
                return ((SimpleDateFormat)format).toPattern();
            }
            sb.append(",date,full");
        }
        return null;
    }
    
    public String toPattern() {
        final StringBuffer sb = new StringBuffer();
        for (int i = 0; i <= this.maxOffset; ++i) {
            this.appendQuoted(sb, this.strings[i]);
            sb.append('{');
            sb.append(this.argumentNumbers[i]);
            final Format format = this.formats[i];
            String s = null;
            if (format instanceof ChoiceFormat) {
                sb.append(",choice,");
                s = ((ChoiceFormat)format).toPattern();
            }
            else if (format instanceof DecimalFormat) {
                s = this.decodeDecimalFormat(sb, format);
            }
            else if (format instanceof SimpleDateFormat) {
                s = this.decodeSimpleDateFormat(sb, format);
            }
            else if (format != null) {
                throw new IllegalArgumentException(Msg.getString("K0020"));
            }
            if (s != null) {
                boolean b = false;
                int j = 0;
                final int length = s.length();
                int n = 0;
                while (j < length) {
                    char char1 = s.charAt(j++);
                    if (char1 == '\'') {
                        b = !b;
                    }
                    if (!b) {
                        if (char1 == '{') {
                            ++n;
                        }
                        if (char1 == '}') {
                            if (n > 0) {
                                --n;
                            }
                            else {
                                sb.append("'}");
                                char1 = '\'';
                            }
                        }
                    }
                    sb.append(char1);
                }
            }
            sb.append('}');
        }
        if (this.maxOffset + 1 < this.strings.length) {
            this.appendQuoted(sb, this.strings[this.maxOffset + 1]);
        }
        return sb.toString();
    }
    
    private void appendQuoted(final StringBuffer sb, final String s) {
        for (int length = s.length(), i = 0; i < length; ++i) {
            final char char1 = s.charAt(i);
            if (char1 == '{' || char1 == '}') {
                sb.append('\'');
                sb.append(char1);
                sb.append('\'');
            }
            else {
                sb.append(char1);
            }
        }
    }
    
    private void writeObject(final ObjectOutputStream objectOutputStream) throws IOException {
        final ObjectOutputStream.PutField putFields = objectOutputStream.putFields();
        putFields.put("argumentNumbers", this.argumentNumbers);
        putFields.put("formats", this.formats);
        putFields.put("locale", this.locale);
        putFields.put("maxOffset", this.maxOffset);
        int n = 0;
        final int[] array = new int[this.maxOffset + 1];
        final StringBuffer sb = new StringBuffer();
        for (int i = 0; i <= this.maxOffset; ++i) {
            n += this.strings[i].length();
            array[i] = n;
            sb.append(this.strings[i]);
        }
        if (this.maxOffset + 1 < this.strings.length) {
            sb.append(this.strings[this.maxOffset + 1]);
        }
        putFields.put("offsets", array);
        putFields.put("pattern", sb.toString());
        objectOutputStream.writeFields();
    }
    
    private void readObject(final ObjectInputStream objectInputStream) throws IOException, ClassNotFoundException {
        final ObjectInputStream.GetField fields = objectInputStream.readFields();
        this.argumentNumbers = (int[])fields.get("argumentNumbers", null);
        this.formats = (Format[])fields.get("formats", null);
        this.locale = (Locale)fields.get("locale", null);
        this.maxOffset = fields.get("maxOffset", 0);
        final int[] array = (int[])fields.get("offsets", null);
        final String s = (String)fields.get("pattern", null);
        int n;
        if (this.maxOffset < 0) {
            n = ((s.length() > 0) ? 1 : 0);
        }
        else {
            n = this.maxOffset + ((array[this.maxOffset] == s.length()) ? 1 : 2);
        }
        this.strings = new String[n];
        int n2 = 0;
        for (int i = 0; i <= this.maxOffset; ++i) {
            this.strings[i] = s.substring(n2, array[i]);
            n2 = array[i];
        }
        if (this.maxOffset + 1 < this.strings.length) {
            final String[] strings = this.strings;
            strings[strings.length - 1] = s.substring(n2, s.length());
        }
    }
}
