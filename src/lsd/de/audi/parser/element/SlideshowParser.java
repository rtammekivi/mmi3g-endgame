/*
 * Decompiled with CFR 0.152.
 */
package de.audi.parser.element;

import de.audi.commons.tools.TokenReaderIFC;
import de.audi.parser.ParseException;
import de.audi.parser.element.AbstractElementParser;
import de.audi.parser.element.ElementParserIFC;
import de.audi.tghu.development.model.ScreenElementModel;
import de.audi.tghu.development.model.SlideShowModel;
import java.io.IOException;

public class SlideshowParser
extends AbstractElementParser
implements ElementParserIFC {
    public ScreenElementModel parseElement(String[] stringArray, TokenReaderIFC tokenReaderIFC) throws ParseException {
        SlideShowModel slideShowModel = null;
        if (stringArray[0].equalsIgnoreCase("slideShow")) {
            slideShowModel = new SlideShowModel();
            try {
                String[] stringArray2;
                while (tokenReaderIFC.ready()) {
                    stringArray2 = tokenReaderIFC.readTokens();
                    if (!(stringArray2.length <= 0)) {
                        if (stringArray2[0].equals("label")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException("SLIDESHOW: wrong number of arguments for LABEL");
                            }
                            slideShowModel.setLabel(stringArray2[1]);
                            continue;
                        }
                        tokenReaderIFC.setReReadLastLine();
                        break;
                    }
                }
            }
            catch (IOException iOException) {
                throw new ParseException("SLIDESHOW: Could not read the next TokenLine!");
            }
            if (!slideShowModel.areRequiredFieldsSet()) {
                throw new ParseException("SLIDESHOW: invalid number of parameters");
            }
        } else {
            throw new ParseException("Wrong parser used: SlideshowParser!");
        }
        return slideShowModel;
    }
}

