/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.StringUtility;
import de.audi.tghu.hmi.view.combi.CombiSignConverter;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;

public class CombiStringUtility
extends StringUtility {
    public CombiStringUtility(HMITerminalImpl hMITerminalImpl) {
        super(hMITerminalImpl);
    }

    public void abbreviateText(String string, TextElement textElement, int n) {
        throw new UnsupportedOperationException("CombiStringUtility#abbreviateText() is not supported!");
    }

    public String[] wrapText(String string, Font font, int n, int n2) {
        throw new UnsupportedOperationException("CombiStringUtility#wrapText() is not supported!");
    }

    protected void replaceChoiceIndex(int n) {
        String string = CombiSignConverter.convertSign(n);
        this.strBuffer.append(string);
    }
}

