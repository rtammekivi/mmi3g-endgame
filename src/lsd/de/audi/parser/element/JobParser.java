/*
 * Decompiled with CFR 0.152.
 */
package de.audi.parser.element;

import de.audi.commons.tools.TokenReaderIFC;
import de.audi.parser.ParseException;
import de.audi.parser.element.AbstractElementParser;
import de.audi.parser.element.ElementParserIFC;
import de.audi.tghu.development.model.JobModel;
import de.audi.tghu.development.model.ScreenElementModel;
import java.io.IOException;

public class JobParser
extends AbstractElementParser
implements ElementParserIFC {
    public ScreenElementModel parseElement(String[] stringArray, TokenReaderIFC tokenReaderIFC) throws ParseException {
        JobModel jobModel = null;
        if (stringArray[0].toLowerCase().equals("job")) {
            jobModel = new JobModel();
            try {
                String[] stringArray2;
                while (tokenReaderIFC.ready()) {
                    stringArray2 = tokenReaderIFC.readTokens();
                    if (!(stringArray2.length <= 0)) {
                        if (stringArray2[0].equals("label")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException("Job: wrong number of arguments for LABEL");
                            }
                            jobModel.setLabel(stringArray2[1]);
                            continue;
                        }
                        tokenReaderIFC.setReReadLastLine();
                        break;
                    }
                }
            }
            catch (IOException iOException) {
                throw new ParseException("Could not read the next TokenLine!");
            }
            if (!jobModel.areRequiredFieldsSet()) {
                throw new ParseException("JOB: invalid number of parameters");
            }
        } else {
            throw new ParseException("Wrong parser used: JobParser!");
        }
        return jobModel;
    }
}

