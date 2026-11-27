/*
 * Decompiled with CFR 0.152.
 */
package de.audi.parser.element;

import de.audi.commons.tools.TokenReaderIFC;
import de.audi.parser.ParseException;
import de.audi.parser.element.AbstractElementParser;
import de.audi.parser.element.ElementParserIFC;
import de.audi.tghu.development.model.BIOSCtrlModel;
import de.audi.tghu.development.model.ScreenElementModel;
import java.io.IOException;

public class BiosctrlParser
extends AbstractElementParser
implements ElementParserIFC {
    public ScreenElementModel parseElement(String[] stringArray, TokenReaderIFC tokenReaderIFC) throws ParseException {
        BIOSCtrlModel bIOSCtrlModel = null;
        if (stringArray[0].toLowerCase().equals((Object)"biosctrl")) {
            bIOSCtrlModel = new BIOSCtrlModel();
            try {
                String[] stringArray2;
                while (tokenReaderIFC.ready()) {
                    stringArray2 = tokenReaderIFC.readTokens();
                    if (!(stringArray2.length <= 0)) {
                        if (stringArray2[0].toLowerCase().equals((Object)"value")) {
                            int n;
                            long l;
                            if (stringArray2.length != 5) {
                                throw new ParseException((String)"BiosCtrl: wrong number of arguments for value");
                            }
                            try {
                                n = Integer.decode((String)stringArray2[3]).intValue();
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"BiosCtrl: NAMESPACE not a number");
                            }
                            try {
                                l = Long.decode((String)stringArray2[4]).longValue();
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"BiosCtrl: KEY not a number");
                            }
                            if (stringArray2[1].equals((Object)"int")) {
                                bIOSCtrlModel.setValueInt((int)this.getDataSource((String)stringArray2[2]), (int)n, (long)l);
                            }
                            if (stringArray2[1].equals((Object)"String")) {
                                bIOSCtrlModel.setValueString((int)this.getDataSource((String)stringArray2[2]), (int)n, (long)l);
                            }
                            continue;
                        }
                        if (stringArray2[0].equals((Object)"label")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException((String)"BiosCtrl: wrong number of arguments for LABEL");
                            }
                            bIOSCtrlModel.setLabel((String)stringArray2[1]);
                            continue;
                        }
                        if (stringArray2[0].equals((Object)"entry")) {
                            bIOSCtrlModel.addEntry((String)stringArray2[1], (String)stringArray2[2]);
                            continue;
                        }
                        if (stringArray2[0].equals((Object)"poll")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException((String)("BiosCtrl: wrong number of arguments for POLL: " + stringArray2.length));
                            }
                            try {
                                bIOSCtrlModel.setRefreshInterval((int)Integer.decode((String)stringArray2[1]).intValue());
                                continue;
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"BiosCtrl: POLL not a number", (int)1);
                            }
                        }
                        if (stringArray2[0].equals((Object)"format")) {
                            if (stringArray2.length != 3) {
                                throw new ParseException((String)("BiosCtrl: wrong number of arguments for FORMAT: " + stringArray2.length));
                            }
                            try {
                                bIOSCtrlModel.setFormat((double)Double.parseDouble((String)stringArray2[1]), (String)stringArray2[2]);
                                continue;
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"BiosCtrl: FORMAT not a number", (int)2);
                            }
                        }
                        tokenReaderIFC.setReReadLastLine();
                        break;
                    }
                }
            }
            catch (IOException iOException) {
                throw new ParseException((String)"Could not read the next TokenLine!");
            }
            if (!bIOSCtrlModel.areRequiredFieldsSet()) {
                throw new ParseException((String)"BIOSCTRL: invalid number of parameters");
            }
        } else {
            throw new ParseException((String)"Wrong parser used: BiosctrlParser!");
        }
        return bIOSCtrlModel;
    }
}

