// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view;

import de.audi.atip.i18n.Language;
import de.audi.atip.i18n.I18NTarget;
import java.util.HashMap;
import java.io.File;
import java.io.FileReader;
import java.io.IOException;
import java.io.FileNotFoundException;
import de.audi.tghu.hmi.view.AbstractSpellerCharacterSet2;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.CharSet;
import de.audi.tghu.hmi.view.ISpellerController;
import de.audi.tghu.hmi.view.ISpellerControllerEurope;

public abstract class AbstractSpellerCharacterSetEurope extends AbstractSpellerCharacterSet2
{
    private static final String COUNTRY_CONFIG_NAME = "SCSCountry.map";
    private static final int INDEX_UC_LETTERS = 1;
    private static final int INDEX_SC_LETTERS = 2;
    protected boolean[] enabled;
    protected char[] currentCharacters;
    protected static final boolean[] matchFoundOnSet;
    protected static final boolean[][] enabledInSet;
    protected int[] currentMatchedSets;
    protected static HashMap countrySpecificCharSets;
    protected static String countryFileContent;
    protected static CharSet defaultUCCharSet;
    protected static CharSet defaultSCCharSet;
    private static String currentLanguageUCPath;
    private static int currentUCLanguage;
    private static String currentLanguageLCPath;
    private static int currentLCLanguage;
    private static String currentLanguageSCLPath;
    private static int currentSCLLanguage;
    private static String currentLanguageSCSPath;
    private static int currentSCSLanguage;
    
    public AbstractSpellerCharacterSetEurope() {
        this.enabled = null;
        this.currentCharacters = null;
        this.currentMatchedSets = null;
    }
    
    public void setController(final ISpellerControllerEurope spellerController) {
        super.spellerController = spellerController;
    }
    
    public int getLength() {
        return this.currentCharacters.length;
    }
    
    public boolean isPositionEnabled(int n) {
        return this.charSetDisabled ? false : this.enabled[n];
    }
    
    public int keyPressed(final int n) {
        final byte b = super.characterSet.getFlags()[n];
        if (b != 0) {
            return b;
        }
        return this.currentCharacters[n];
    }
    
    public int keyReleased(int n) {
        byte by = this.characterSet.getFlags()[n];
        if (by != 0) {
            switch (by) {
                case 1: {
                    return 0;
                }
                case 2: {
                    return 1;
                }
                case 4: {
                    return 2;
                }
                case 8: {
                    return 3;
                }
                case 16: {
                    return 4;
                }
                case 32: {
                    return 5;
                }
                case 64: {
                    return 6;
                }
                case -128: {
                    return 7;
                }
            }
            return this.currentCharacters[n];
        }
        return this.currentCharacters[n];
    }
    
    public void enableAll() {
        for (int i = 0; i < AbstractSpellerCharacterSetEurope.enabledInSet.length; ++i) {
            final boolean[] array = AbstractSpellerCharacterSetEurope.enabledInSet[i];
            for (int j = 0; j < array.length; ++j) {
                array[j] = true;
            }
        }
    }
    
    public boolean[] processMatching(String string, int[] nArray) {
        if (string != null) {
            int n = string.length();
            ISpellerController.spellerLogCh.log(10000000, "AbstractSpellerCharacterSetEurope#processMatching number of valid characters in match speller model: %1", (long)n);
            this.currentMatchedSets = nArray;
            if (0 < n && n < 128) {
                this.disableAll(false);
                string.getChars(0, n, AbstractSpellerCharacterSet2.validCharsArr, 0);
                char[] cArray;
                boolean[] blArray = null;
                for (int i = 0; i < nArray.length; ++i) {
                    AbstractSpellerCharacterSetEurope.matchFoundOnSet[i] = false;
                    switch (nArray[i]) {
                        default: {
                            AbstractWidget.logChannel.log(10000, "AbstractSpellerCharacterSet#processMatching unknwon set index: %1 errors may occur", (long)i);
                        }
                        case 1: {
                            cArray = this.getUpperCaseCS().getCharacters();
                            blArray = enabledInSet[0];
                            break;
                        }
                        case 2: {
                            cArray = this.getLowerCaseCS().getCharacters();
                            blArray = enabledInSet[0];
                            break;
                        }
                        case 32: {
                            cArray = this.getDigitsSmallCS().getCharacters();
                            blArray = enabledInSet[1];
                            break;
                        }
                        case 64: {
                            cArray = this.getDigitsSmallMailboxCS().getCharacters();
                            blArray = enabledInSet[1];
                            break;
                        }
                        case 16: {
                            cArray = this.getDigitsLargeCS().getCharacters();
                            blArray = enabledInSet[2];
                            break;
                        }
                        case 4: {
                            cArray = this.getSpecialCharacterLargeCS().getCharacters();
                            blArray = enabledInSet[3];
                            break;
                        }
                        case 8: {
                            cArray = this.getSpecialCharacterSmallCS().getCharacters();
                            blArray = enabledInSet[3];
                        }
                    }
                    int n2;
                    for (n2 = 0; n2 < blArray.length; ++n2) {
                        blArray[n2] = false;
                    }
                    for (n2 = 0; n2 < n; ++n2) {
                        char c = AbstractSpellerCharacterSet2.validCharsArr[n2];
                        for (int j = 0; j < cArray.length; ++j) {
                            if (c == cArray[j]) {
                                blArray[j] = true;
                                AbstractSpellerCharacterSetEurope.matchFoundOnSet[i] = true;
                            }
                        }
                    }
                }
            } else {
                this.foundNothing();
            }
        } else {
            this.foundNothing();
        }
        return matchFoundOnSet;
    }
    
    private void foundNothing() {
        for (int i = 0; i < AbstractSpellerCharacterSetEurope.matchFoundOnSet.length; ++i) {
            AbstractSpellerCharacterSetEurope.matchFoundOnSet[i] = false;
        }
        this.disableAll(true);
    }
    
    public void setCharSet(final int type) {
        switch (type) {
            case 1: {
                super.characterSet = this.getUpperCaseCS();
                this.enabled = AbstractSpellerCharacterSetEurope.enabledInSet[0];
                break;
            }
            case 2: {
                super.characterSet = this.getLowerCaseCS();
                this.enabled = AbstractSpellerCharacterSetEurope.enabledInSet[0];
                break;
            }
            case 32: {
                super.characterSet = this.getDigitsSmallCS();
                this.enabled = AbstractSpellerCharacterSetEurope.enabledInSet[1];
                break;
            }
            case 64: {
                super.characterSet = this.getDigitsSmallMailboxCS();
                this.enabled = AbstractSpellerCharacterSetEurope.enabledInSet[1];
                break;
            }
            case 16: {
                super.characterSet = this.getDigitsLargeCS();
                this.enabled = AbstractSpellerCharacterSetEurope.enabledInSet[2];
                break;
            }
            case 4: {
                super.characterSet = this.getSpecialCharacterLargeCS();
                this.enabled = AbstractSpellerCharacterSetEurope.enabledInSet[3];
                break;
            }
            case 8: {
                super.characterSet = this.getSpecialCharacterSmallCS();
                this.enabled = AbstractSpellerCharacterSetEurope.enabledInSet[3];
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "AbstractSpellerCharacterSet#setCharSet charset: %1 not supported", super.characterSet);
                break;
            }
        }
        if (super.characterSet != null) {
            super.characterSet.setType(type);
            this.currentCharacters = super.characterSet.getCharacters();
        }
        else {
            AbstractWidget.logChannel.log(10000, "AbstractSpellerCharacterSet#setCharSet character set is null ");
        }
    }
    
    private CharSet getUpperCaseCS() {
        if (super.countryAbbreviation != null) {
            return getCountrySpecificCharacterSet(super.countryAbbreviation, 1);
        }
        if (0 <= super.language && super.language < I18NTarget.LANGUAGES.length) {
            if (AbstractSpellerCharacterSetEurope.currentUCLanguage != super.language) {
                final Language language = I18NTarget.LANGUAGES[super.language];
                if (language != null) {
                    AbstractSpellerCharacterSetEurope.currentLanguageUCPath = AbstractSpellerCharacterSet2.charSetPath + language.getCode() + "_UCL.scs";
                    AbstractSpellerCharacterSetEurope.currentUCLanguage = super.language;
                }
            }
            return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSetEurope.currentLanguageUCPath);
        }
        ISpellerController.spellerLogCh.log(10000, "AbstractSpellerCharacterSetEurope#getUpperCaseCS cannot determine characterSet for language with index: %1 - taking default language", super.language);
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "UCLDefault.scs");
    }
    
    private CharSet getLowerCaseCS() {
        if (super.countryAbbreviation != null) {
            return getCountrySpecificCharacterSet(super.countryAbbreviation, 1);
        }
        if (0 <= super.language && super.language < I18NTarget.LANGUAGES.length) {
            if (AbstractSpellerCharacterSetEurope.currentLCLanguage != super.language) {
                final Language language = I18NTarget.LANGUAGES[super.language];
                if (language != null) {
                    AbstractSpellerCharacterSetEurope.currentLanguageLCPath = AbstractSpellerCharacterSet2.charSetPath + language.getCode() + "_LCL.scs";
                    AbstractSpellerCharacterSetEurope.currentLCLanguage = super.language;
                }
            }
            return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSetEurope.currentLanguageLCPath);
        }
        ISpellerController.spellerLogCh.log(10000, "AbstractSpellerCharacterSetEurope#getLowerCaseCS cannot determine characterSet for language with index: %1 - taking default language", super.language);
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "LCLDefault.scs");
    }
    
    private CharSet getDigitsSmallCS() {
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "DSDefault.scs");
    }
    
    private CharSet getDigitsSmallMailboxCS() {
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "DSMailboxDefault.scs");
    }
    
    private CharSet getDigitsLargeCS() {
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "DLDefault.scs");
    }
    
    private CharSet getSpecialCharacterLargeCS() {
        if (super.countryAbbreviation != null) {
            return getCountrySpecificCharacterSet(super.countryAbbreviation, 2);
        }
        if (0 <= super.language && super.language < I18NTarget.LANGUAGES.length) {
            if (AbstractSpellerCharacterSetEurope.currentSCLLanguage != super.language) {
                final Language language = I18NTarget.LANGUAGES[super.language];
                if (language != null) {
                    AbstractSpellerCharacterSetEurope.currentLanguageSCLPath = AbstractSpellerCharacterSet2.charSetPath + language.getCode() + "_SCL.scs";
                    AbstractSpellerCharacterSetEurope.currentSCLLanguage = super.language;
                }
            }
            return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSetEurope.currentLanguageSCLPath);
        }
        ISpellerController.spellerLogCh.log(10000, "AbstractSpellerCharacterSetEurope#getSpecialCharacterLargeCS cannot determine characterSet for language with index: %1 - taking default language", super.language);
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "SCLDefault.scs");
    }
    
    private CharSet getSpecialCharacterSmallCS() {
        if (super.countryAbbreviation != null) {
            return getCountrySpecificCharacterSet(super.countryAbbreviation, 2);
        }
        if (0 <= super.language && super.language < I18NTarget.LANGUAGES.length) {
            if (AbstractSpellerCharacterSetEurope.currentSCSLanguage != super.language) {
                final Language language = I18NTarget.LANGUAGES[super.language];
                if (language != null) {
                    AbstractSpellerCharacterSetEurope.currentLanguageSCSPath = AbstractSpellerCharacterSet2.charSetPath + language.getCode() + "_SCS.scs";
                    AbstractSpellerCharacterSetEurope.currentSCSLanguage = super.language;
                }
            }
            return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSetEurope.currentLanguageSCSPath);
        }
        ISpellerController.spellerLogCh.log(10000, "AbstractSpellerCharacterSetEurope#getSpecialCharacterSmallCS cannot determine characterSet for language with index: %1 - taking default language", super.language);
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "SCSDefault.scs");
    }
    
    public boolean isMatchOnSet(final int n) {
        for (int i = 0; i < this.currentMatchedSets.length; ++i) {
            if (this.currentMatchedSets[i] == n) {
                return AbstractSpellerCharacterSetEurope.matchFoundOnSet[i];
            }
        }
        return false;
    }
    
    private static CharSet getCountrySpecificCharacterSet(final String s, final int n) {
        final String string = s + n;
        CharSet set = (CharSet)AbstractSpellerCharacterSet2.loadedCharSets.get(string);
        if (set == null) {
            String fileName = determineFileName(s, n);
            if (fileName == null) {
                ISpellerController.spellerLogCh.log(100000, "AbstractSpellerCharacterSetEurope#getCountrySpecificCharacterSet characterSet for country: %1 cannot be found - trying to load character set for GB as default instead", s);
                fileName = determineFileName("GB", n);
            }
            if (fileName != null) {
                final byte[] scsFile = AbstractSpellerCharacterSet2.readSCSFile(fileName);
                if (scsFile != null) {
                    set = AbstractSpellerCharacterSet2.decodeSCSStream(scsFile);
                    set.setFileName(fileName);
                }
                if (set != null && AbstractSpellerCharacterSet2.charSetCacheActive) {
                    AbstractSpellerCharacterSet2.loadedCharSets.put(string, set);
                }
            }
            else {
                ISpellerController.spellerLogCh.log(10000, "AbstractSpellerCharacterSetEurope#getCountrySpecificCharacterSet characterSet for country: %1 and GB cannot be found - returning default sets (A-Z) instead", s);
                set = getDefaultCharacterSet(n);
            }
        }
        return set;
    }
    
    private static CharSet getDefaultCharacterSet(final int n) {
        CharSet set = null;
        switch (n) {
            default: {
                ISpellerController.spellerLogCh.log(10000, "AbstractSpellerCharacterSet#getDefaultCharacterSet invalid index: %1 only 1 and 2 permitted", n);
            }
            case 1: {
                if (AbstractSpellerCharacterSetEurope.defaultUCCharSet == null) {
                    AbstractSpellerCharacterSetEurope.defaultUCCharSet = new CharSet(new char[] { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z' }, new int[] { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, new int[] { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, new float[] { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, new byte[] { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 });
                }
                set = AbstractSpellerCharacterSetEurope.defaultUCCharSet;
                break;
            }
            case 2: {
                if (AbstractSpellerCharacterSetEurope.defaultSCCharSet == null) {
                    AbstractSpellerCharacterSetEurope.defaultSCCharSet = new CharSet(new char[] { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z' }, new int[] { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, new int[] { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, new float[] { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, new byte[] { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 });
                }
                set = AbstractSpellerCharacterSetEurope.defaultSCCharSet;
                break;
            }
        }
        return set;
    }
    
    private static String determineFileName(final String s, final int n) {
        if (AbstractSpellerCharacterSetEurope.countryFileContent == null) {
            AbstractSpellerCharacterSetEurope.countryFileContent = loadCountryConfigFile();
        }
        String substring = null;
        if (AbstractSpellerCharacterSetEurope.countryFileContent != null) {
            final String key = ':' + s + ',';
            final int index = AbstractSpellerCharacterSetEurope.countryFileContent.indexOf(key);
            if (index != -1) {
                int index2 = index;
                int i = 1;
                while (i < 3) {
                    index2 = AbstractSpellerCharacterSetEurope.countryFileContent.indexOf(44, index2);
                    ++index2;
                    if (n == i) {
                        int index3 = AbstractSpellerCharacterSetEurope.countryFileContent.indexOf(44, index2);
                        final int index4 = AbstractSpellerCharacterSetEurope.countryFileContent.indexOf(58, index2);
                        if (index3 == -1) {
                            index3 = index4;
                        }
                        if (index4 == -1) {
                            ISpellerController.spellerLogCh.log(10000, "AbstractSpellerCharacterSetEurope#determineFileName file format corrupt - no colon found at end - taking default characterSet");
                            break;
                        }
                        final int end = (index3 < index4) ? index3 : index4;
                        substring = AbstractSpellerCharacterSetEurope.countryFileContent.substring(index2, end);
                        break;
                    }
                    else {
                        ++i;
                    }
                }
            }
        }
        if (substring == null) {
            return null;
        }
        return AbstractSpellerCharacterSet2.charSetPath + substring + ".scs";
    }
    
    private static String loadCountryConfigFile() {
        File file = new File(AbstractSpellerCharacterSet2.charSetPath, COUNTRY_CONFIG_NAME);
        char[] cArray = null;
        if (file.exists()) {
            long l = file.length();
            FileReader fileReader = null;
            try {
                fileReader = new FileReader(file);
                cArray = new char[(int)l];
                int n = 0;
                int i = 0;
                while (n != -1) {
                    if (i >= cArray.length) {
                        break;
                    }
                    n = fileReader.read(cArray, i, cArray.length - i);
                    i += n;
                }
            }
            catch (FileNotFoundException fileNotFoundException) {
                ISpellerController.spellerLogCh.log(1000, "AbstractSpellerCharacterSetEurope#loadCountryConfigFile file not found - returning default character set", (Throwable)fileNotFoundException);
                cArray = new char[]{'\u0000'};
            }
            catch (IOException iOException) {
                ISpellerController.spellerLogCh.log(1000, "AbstractSpellerCharacterSetEurope#loadCountryConfigFile io exception occured while reading - returning default character set", (Throwable)iOException);
                cArray = new char[]{'\u0000'};
            }
            finally {
                try {
                    if (fileReader != null) {
                        fileReader.close();
                    }
                }
                catch (IOException iOException) {
                    ISpellerController.spellerLogCh.log(1000, iOException);
                }
            }
            return new String(cArray);
        }
        ISpellerController.spellerLogCh.log(10000, "AbstractSpellerCharacterSetEurope#loadCountryConfigFile file: %1 cannot be found at: %2 - returning null", (Object)COUNTRY_CONFIG_NAME, (Object)"");
        return null;
    }
    
    protected int getCurrentVisState(final int n) {
        int n2 = 2;
        if (!super.charSetDisabled && super.spellerController.getLocked() != 2 && this.enabled[n]) {
            if (n == super.highlightedPosition) {
                n2 = 3;
            }
            else {
                n2 = 1;
            }
        }
        return n2;
    }
    
    static {
        matchFoundOnSet = new boolean[4];
        enabledInSet = new boolean[4][35];
        AbstractSpellerCharacterSetEurope.countrySpecificCharSets = new HashMap();
        AbstractSpellerCharacterSetEurope.countryFileContent = null;
        AbstractSpellerCharacterSetEurope.defaultUCCharSet = null;
        AbstractSpellerCharacterSetEurope.defaultSCCharSet = null;
        AbstractSpellerCharacterSetEurope.currentLanguageUCPath = "";
        AbstractSpellerCharacterSetEurope.currentUCLanguage = -1;
        AbstractSpellerCharacterSetEurope.currentLanguageLCPath = "";
        AbstractSpellerCharacterSetEurope.currentLCLanguage = -1;
        AbstractSpellerCharacterSetEurope.currentLanguageSCLPath = "";
        AbstractSpellerCharacterSetEurope.currentSCLLanguage = -1;
        AbstractSpellerCharacterSetEurope.currentLanguageSCSPath = "";
        AbstractSpellerCharacterSetEurope.currentSCSLanguage = -1;
    }

    public abstract void disableAll(boolean var1);
}
