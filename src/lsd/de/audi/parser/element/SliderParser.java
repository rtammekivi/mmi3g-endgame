/*
 * Decompiled with CFR 0.152.
 */
package de.audi.parser.element;

import de.audi.commons.tools.TokenReaderIFC;
import de.audi.parser.ParseException;
import de.audi.parser.element.AbstractElementParser;
import de.audi.parser.element.ElementParserIFC;
import de.audi.tghu.development.model.ScreenElementModel;
import de.audi.tghu.development.model.SliderModel;
import java.io.IOException;

public class SliderParser
extends AbstractElementParser
implements ElementParserIFC {
    public ScreenElementModel parseElement(String[] stringArray, TokenReaderIFC tokenReaderIFC) throws ParseException {
        SliderModel sliderModel = null;
        long l;
        int n;
        long l2;
        long l3;
        int n2;
        int n3;
        if (stringArray[0].toLowerCase().equals((Object)"slider")) {
            sliderModel = new SliderModel();
            l = 0L;
            n = 0;
            l2 = 0L;
            l3 = 0L;
            n2 = 0;
            n3 = -1;
            try {
                String[] stringArray2;
                while (tokenReaderIFC.ready()) {
                    stringArray2 = tokenReaderIFC.readTokens();
                    if (!(stringArray2.length <= 0)) {
                        if (stringArray2[0].toLowerCase().equals((Object)"value")) {
                            if (stringArray2.length != 6) {
                                throw new ParseException((String)"SLIDER: wrong number of arguments for value");
                            }
                            n3 = this.getDataSource((String)stringArray2[1]);
                            try {
                                n2 = Integer.decode((String)stringArray2[2]).intValue();
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"SLIDER: NAMESPACE not a number", (int)2);
                            }
                            try {
                                l = Long.decode((String)stringArray2[3]).longValue();
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"SLIDER: KEY not a number", (int)3);
                            }
                            try {
                                l3 = Long.decode((String)stringArray2[4]).longValue();
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"SLIDER: MIN not a number", (int)4);
                            }
                            try {
                                l2 = Long.decode((String)stringArray2[5]).longValue();
                                continue;
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"SLIDER: MAX not a number", (int)5);
                            }
                        }
                        if (stringArray2[0].equals((Object)"label")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException((String)"SLIDER: wrong number of arguments for LABEL");
                            }
                            sliderModel.setLabel((String)stringArray2[1]);
                            continue;
                        }
                        if (stringArray2[0].equals((Object)"poll")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException((String)"SLIDER: wrong number of arguments for POLL");
                            }
                            try {
                                sliderModel.setRefreshInterval((int)Integer.decode((String)stringArray2[1]).intValue());
                                continue;
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"SLIDER: POLL not a number", (int)1);
                            }
                        }
                        if (stringArray2[0].toLowerCase().equals((Object)"limits")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException((String)"SLIDER: wrong number of arguments for LIMITS");
                            }
                            if (stringArray2[1].toLowerCase().equals((Object)"keys")) {
                                n = 1;
                                continue;
                            }
                            if (stringArray2[1].equals((Object)"absolute")) {
                                n = 0;
                                continue;
                            }
                            throw new ParseException((String)"SLIDER: wrong parameter for LIMITS expected: keys/absolute", (int)1);
                        }
                        tokenReaderIFC.setReReadLastLine();
                        break;
                    }
                }
            }
            catch (IOException iOException) {
                throw new ParseException((String)"Could not read the next TokenLine!");
            }
            sliderModel.setValueInt((int)n3, (int)n2, (long)l, (long)l3, (long)l2, (int)n);
            if (!sliderModel.areRequiredFieldsSet()) {
                throw new ParseException((String)"SLIDER: invalid number of parameters");
            }
        } else {
            throw new ParseException((String)"Wrong parser used: SliderParser!");
        }
        return sliderModel;
    }
}

