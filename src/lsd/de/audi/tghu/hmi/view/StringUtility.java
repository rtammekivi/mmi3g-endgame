/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.modelaccess.HMIModelGUI;
import de.audi.atip.hmi.modelaccess.LabelModelGUI;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Alignment;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;
import java.util.ArrayList;
import fi.hybrid.hwg.Drawable;

public class StringUtility
implements Alignment {
    private static final int TEXT_FADE_OUT_LENGTH = 45;
    public static final int ABBREVIATE_ELLIPSIS = 0;
    public static final int ABBREVIATE_FADING = 1;
    private static final char REPLACE_TOKEN = '%';
    public static final char AUTO_COUNT_TOKEN = 'I';
    private static final char AUTO_COUNT_ZERO = '0';
    private static final char AUTO_COUNT_ONE = '1';
    private static final char AUTO_COUNT_ZERO_ZERO = '2';
    private static final char AUTO_COUNT_ZERO_ONE = '3';
    private static final int MAX_CHARS = 256;
    private static final char ELLIPSIS = '\u2026';
    public static final char EMPTY_SPACE = ' ';
    public static final char HYPHEN = '-';
    public static final char COMMA = ',';
    public static final char SLASH = '/';
    public static final char BACKSLASH = '\\';
    public static final char DOT = '.';
    public static final char COLON = ':';
    public static final char SEMICOLON = ';';
    public static final char UNDERLINE = '_';
    public static final char NEW_LINE = '\n';
    public static final char CARRIAGE_RETURN = '\r';
    public static final char CONDENSED_CHAR_OFFSET = '\ue000';
    public static final char NULL_CHAR = '\u0000';
    protected StringBuffer strBuffer = new StringBuffer(128);
    private TextElement workingTextElement;
    private final char[] currentString = new char[257];
    private HMITerminalImpl terminal;
    private int abbreviationMode = 0;

    protected StringUtility(HMITerminalImpl hMITerminalImpl) {
        this.terminal = hMITerminalImpl;
    }

    private void abbreviateTextEllipsis(String string, TextElement textElement, int n) {
        if (textElement.getWidth() <= n) {
            return;
        }
        int n2 = string.length();
        if (n2 < 256) {
            string.getChars(0, n2, this.currentString, 0);
        } else {
            string.getChars(0, 256, this.currentString, 0);
            n2 = 256;
        }
        int n3 = textElement.getFont().charWidth('\u2026');
        int n4;
        int n5 = n4 = n2;
        int n6 = 0;
        int n7 = 0;
        int n8 = 0;
        for (int i = 0; i < 50; ++i) {
            textElement.setString(this.currentString, 0, n4);
            if (textElement.getWidth() + n3 <= n) {
                n7 = n4;
            } else {
                n5 = n4;
            }
            n4 = (n5 + n7) / 2;
            if (n7 == n8 && n5 == n6) {
                n4 = n7;
                break;
            }
            n6 = n5;
            n8 = n7;
        }
        this.currentString[n4++] = 8230;
        textElement.setString(this.currentString, 0, n4);
    }

    public void abbreviateText(String string, TextElement textElement, int n) {
        if (this.abbreviationMode == 1) {
            this.abbreviateTextFading(string, textElement, n);
        } else if (this.abbreviationMode == 0) {
            this.abbreviateTextEllipsis(string, textElement, n);
        } else {
            AbstractWidget.logChannel.log(10000, "StringUtility#abbreviateText unknown abbreviation mode, abbreviate with ellipsis");
            this.abbreviateTextEllipsis(string, textElement, n);
        }
    }

    private void abbreviateTextFading(String string, TextElement textElement, int n) {
        if (textElement.getWidth() <= n) {
            textElement.enableFade(false);
            return;
        }
        textElement.enableFade(true);
        if (n < 45) {
            textElement.setFadeOutRamp(0, n);
        } else {
            textElement.setFadeOutRamp(n - 45, 45);
        }
    }

    public int getStringWidth(String string, Font font) {
        return this.getWorkingTextElement(string, font).getWidth();
    }

    public String processTextReplacement(String string, HMIService hMIService, int[] nArray, int n) {
        return this.processTextReplacement(string, hMIService, nArray, null, n);
    }

    public String processTextReplacement(String string, HMIService hMIService, int[] nArray) {
        return this.processTextReplacement(string, hMIService, nArray, null, 0);
    }

    public String processTextReplacement(String string, HMIService hMIService, int[] nArray, int[] nArray2, int n) {
        if (string == null) {
            return string;
        }
        int n2 = string.indexOf(37);
        if (n2 < 0) {
            return string;
        }
        this.strBuffer.delete(0, this.strBuffer.length());
        int n3 = 0;
        int n4 = 0;
        HMIModelGUI hMIModelGUI = null;
        char c;
        for (int i = 0; i < 100; ++i) {
            if (n2 == -1) {
                this.strBuffer.append(string.substring(n3, string.length()));
                break;
            }
            this.strBuffer.append(string.substring(n3, n2));
            if (++n2 >= string.length()) {
                AbstractWidget.logChannel.log(10000, "TokenReplacer#processString There's no replacement index set");
                break;
            }
            c = string.charAt(n2);
            if (c == 'I') {
                if (++n2 >= string.length()) {
                    AbstractWidget.logChannel.log(10000, "TokenReplacer#processString Error: There's no auto replacement type set");
                    break;
                }
                switch (string.charAt(n2)) {
                    case '0': {
                        this.strBuffer.append(n);
                        break;
                    }
                    case '1': {
                        this.strBuffer.append(n + 1);
                        break;
                    }
                    case '2': {
                        if (n < 10) {
                            this.strBuffer.append('0');
                        }
                        this.strBuffer.append(n);
                        break;
                    }
                    case '3': {
                        if (n < 10) {
                            this.strBuffer.append('0');
                        }
                        this.strBuffer.append(n + 1);
                        break;
                    }
                    default: {
                        AbstractWidget.logChannel.log(10000, "Default: %1", string.charAt(n2));
                        break;
                    }
                }
            } else if (Character.isDigit(c)) {
                if (hMIService == null || nArray == null) {
                    AbstractWidget.logChannel.log(10000, "TokenReplacer#processString There's no hmiService: %1 or model %2 present", (Object)hMIService, (Object)nArray);
                    break;
                }
                n4 = Integer.parseInt(string.substring(n2, n2 + 1));
                if (0 <= n4 - 1 && n4 - 1 < nArray.length) {
                    hMIModelGUI = hMIService.getModel(nArray[n4 - 1]);
                } else {
                    AbstractWidget.logChannel.log(10000, "TokenReplacer#processString There's no model for placeholder with index: %1 present", (long)(n4 - 1));
                }
                if (hMIModelGUI != null) {
                    switch (hMIModelGUI.getModelType()) {
                        case 3: {
                            this.strBuffer.append(((LabelModelGUI)((Object)hMIModelGUI)).getText());
                            break;
                        }
                        case 2: {
                            int n5 = ((ChoiceModelGUI)hMIModelGUI).getValue();
                            if (nArray2 != null) {
                                if (0 <= n5 && n5 < nArray2.length) {
                                    String string2 = hMIService.getText(nArray2[n5]);
                                    if (string2 != null) {
                                        this.strBuffer.append(string2);
                                    }
                                    else {
                                        AbstractWidget.logChannel.log(100000, "StringUtility#processTextReplacement mapped choice model. textID is: %1 replacementText is null", (long)nArray2[n5]);
                                        this.strBuffer.append(' ');
                                    }
                                }
                                else {
                                    AbstractWidget.logChannel.log(100000, "StringUtility#processTextReplacement mapped choice model. index: %1 is out of range: 0..%2", (long)n5, (long)nArray2.length);
                                    this.strBuffer.append(' ');
                                }
                            }
                            else {
                                this.replaceChoiceIndex(n5);
                            }
                            break;
                        }
                        case 5: {
                            this.strBuffer.append(((RangeModelGUI)hMIModelGUI).getValue());
                            break;
                        }
                        case 4: {
                            AbstractWidget.logChannel.log(10000, "TokenReplacer#processString - ListModel not supported at this time");
                            break;
                        }
                        default: {
                            AbstractWidget.logChannel.log(10000, "TokenReplacer#processString default part...");
                            break;
                        }
                    }
                }
            } else {
                this.strBuffer.append('%');
                this.strBuffer.append(c);
            }
            n3 = n2 + 1;
            n2 = string.indexOf(37, n3);
        }
        return this.strBuffer.toString();
    }

    public ArrayList wrapOnLineBreak(final String s, final char c) {
        final ArrayList list = new ArrayList();
        if (s.indexOf(c) == -1) {
            list.add(s);
        }
        else {
            int n = 0;
            int i = s.indexOf(c, n);
            final boolean b = c == '\n';
            while (i != -1) {
                if (n == i) {
                    list.add("");
                }
                else {
                    String substring = null;
                    int n2 = i;
                    char ch;
                    if (b && i - n > 0 && (ch = s.charAt(i - 1)) == '\r') {
                        n2 = i - 1;
                    }
                    substring = s.substring(n, n2);
                    list.add(substring);
                }
                for (n = i + 1; n < s.length() && s.charAt(n) == ' '; ++n) {}
                if (n < s.length()) {
                    i = s.indexOf(c, n);
                } else {
                    break;
                }
            }
            if (n < s.length()) {
                list.add(s.substring(n));
            }
        }
        return list;
    }

    public String[] wrapText(String string, Font font, int n, int n2) {
        if (!this.checkParameters(string, font, n, n2)) {
            return new String[]{"Text could not be wrapped"};
        }
        this.workingTextElement = this.getWorkingTextElement(string, font);
        ArrayList arrayList = this.wrapOnLineBreak(string, '\n');
        int n3 = 0;
        this.wrapLine(arrayList, n3, n, n2);
        ++n3;
        while (n3 < arrayList.size()) {
            this.wrapLine(arrayList, n3, n2, n2);
            ++n3;
        }
        return (String[])(Object)arrayList.toArray(new String[arrayList.size()]);
    }

    private TextElement getWorkingTextElement(String string, Font font) {
        if (this.workingTextElement == null) {
            this.workingTextElement = this.terminal.getHWGManager().getTextElement(font, string, -16777216);
        } else {
            if (this.workingTextElement.getFont() != font) {
                this.workingTextElement.setFont(font);
            }
            this.workingTextElement.setString(string);
        }
        return this.workingTextElement;
    }

    private int getLastFittingPosition(char[] cArray, int n) {
        int n2 = -1;
        int n3 = cArray.length / 2;
        int n4 = cArray.length;
        while (n3 > n2 && n3 < cArray.length) {
            this.workingTextElement.setString(cArray, 0, n3 + 1);
            if (this.workingTextElement.getWidth() > n) {
                n4 = n3;
                if (n3 - n2 > 1) {
                    n3 -= (n3 - n2) / 2;
                    continue;
                }
                --n3;
                continue;
            }
            n2 = n3;
            if (n4 - n3 > 1) {
                n3 += (n4 - n3) / 2;
                continue;
            }
            ++n3;
        }
        return n2;
    }

    private int getWrapPosition(char[] cArray, int n) {
        for (int i = n; i > -1; --i) {
            switch (cArray[i]) {
                case ' ': {
                    return i;
                }
                case '-': {
                    return i;
                }
                case ',': {
                    return i;
                }
                case '/': {
                    return i;
                }
                case '\\': {
                    return i;
                }
                case '.': {
                    return i;
                }
                case ':': {
                    return i;
                }
                case ';': {
                    return i;
                }
            }
        }
        if (cArray.length > 0 && cArray.length == n + 1) {
            return n;
        }
        return -1;
    }

    private boolean checkParameters(String string, Font font, int n, int n2) {
        if (string == null) {
            AbstractWidget.logChannel.log(10000, "StringUtility#wrapText text is null");
            return false;
        }
        if (font == null) {
            AbstractWidget.logChannel.log(10000, "StringUtility#wrapText font is null");
            return false;
        }
        if (n < 0) {
            AbstractWidget.logChannel.log(10000, "StringUtility#wrapText width for first row < 0");
            return false;
        }
        return true;
    }

    private void wrapLine(ArrayList arrayList, int n, int n2, int n3) {
        char[] cArray = ((String)arrayList.get(n)).toCharArray();
        this.workingTextElement.setString(cArray, 0, cArray.length);
        if (cArray.length == 0 || this.workingTextElement.getWidth() <= n2) {
            return;
        }
        int n4 = this.getLastFittingPosition(cArray, n2);
        if (n4 == -1) {
            if (n2 == n3) {
                AbstractWidget.logChannel.log(10000, "StringUtility#wrapLine not enough space to show one character of text: %1", (Object)cArray);
            } else {
                arrayList.add(n, "");
            }
        } else {
            int n5 = this.getWrapPosition(cArray, n4);
            if (n5 == -1) {
                int n6 = this.getLastFittingPosition(cArray, n3);
                int n7 = this.getWrapPosition(cArray, n6);
                if (n7 == -1) {
                    arrayList.remove(n);
                    arrayList.add(n, String.valueOf(cArray, 0, n4 + 1));
                    arrayList.add(n + 1, String.valueOf(cArray, n4 + 1, cArray.length - n4 - 1));
                } else {
                    arrayList.add(n, "");
                }
            } else {
                int n8;
                arrayList.remove(n);
                for (n8 = n5; n8 > -1 && cArray[n8] == ' '; --n8) {
                }
                if (n8 == -1) {
                    arrayList.add(n, "");
                } else {
                    arrayList.add(n, String.valueOf(cArray, 0, n8 + 1));
                }
                arrayList.add(n + 1, String.valueOf(cArray, n5 + 1, cArray.length - n5 - 1));
            }
        }
    }

    protected void replaceChoiceIndex(int n) {
        this.strBuffer.append(n);
    }

    protected void clear() {
        if (this.workingTextElement != null) {
            this.terminal.getHWGManager().destroyDrawable(this.workingTextElement);
            this.workingTextElement = null;
        }
    }

    public int calculateBaselineY(int n, Font font, int n2) {
        int n3 = 0;
        switch (n2) {
            case 4: {
                n3 = font.getAscent();
                break;
            }
            case 5: {
                int n4 = this.terminal.getLayout().getMappedFontSize(font.getSize(), 0);
                n3 = (int)((float)(n + n4) / 2.0f + 0.5f);
                break;
            }
            case 6: {
                n3 = n - font.getDescent();
                break;
            }
            default: {
                n3 = font.getAscent();
            }
        }
        return n3;
    }

    public void setAbbreviationMode(int n) {
        this.abbreviationMode = n;
    }

    public static void replaceByCondensed(StringBuffer stringBuffer) {
        int n = stringBuffer.length();
        for (int i = 0; i < n; ++i) {
            char c = stringBuffer.charAt(i);
            if ((c = (char)(c + 57344)) > '\uffff') {
                c = '\u0000';
            }
            stringBuffer.setCharAt(i, c);
        }
    }
}

