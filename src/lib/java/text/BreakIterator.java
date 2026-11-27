// 
// Decompiled by Procyon v0.6.0
// 

package java.text;

import com.ibm.oti.util.Msg;
import java.util.MissingResourceException;
import java.io.IOException;
import java.net.URL;
import java.util.ResourceBundle;
import java.util.Locale;
import java.lang.ref.SoftReference;

public abstract class BreakIterator implements Cloneable
{
    public static final int DONE = -1;
    private static final int CHARACTER_INDEX = 0;
    private static final int WORD_INDEX = 1;
    private static final int LINE_INDEX = 2;
    private static final int SENTENCE_INDEX = 3;
    private static final SoftReference[] iterCache;
    
    static {
        iterCache = new SoftReference[4];
    }
    
    protected BreakIterator() {
    }
    
    public Object clone() {
        try {
            return super.clone();
        }
        catch (final CloneNotSupportedException ex) {
            throw new InternalError();
        }
    }
    
    public abstract int first();
    
    public abstract int last();
    
    public abstract int next(final int p0);
    
    public abstract int next();
    
    public abstract int previous();
    
    public abstract int following(final int p0);
    
    public int preceding(final int n) {
        int n2;
        for (n2 = this.following(n); n2 >= n && n2 != -1; n2 = this.previous()) {}
        return n2;
    }
    
    public boolean isBoundary(final int n) {
        return n == 0 || this.following(n - 1) == n;
    }
    
    public abstract int current();
    
    public abstract CharacterIterator getText();
    
    public void setText(final String s) {
        this.setText(new StringCharacterIterator(s));
    }
    
    public abstract void setText(final CharacterIterator p0);
    
    public static BreakIterator getWordInstance() {
        return getWordInstance(Locale.getDefault());
    }
    
    public static BreakIterator getWordInstance(final Locale locale) {
        return getBreakInstance(locale, 1, "WordBreakRules", "WordBreakDictionary");
    }
    
    public static BreakIterator getLineInstance() {
        return getLineInstance(Locale.getDefault());
    }
    
    public static BreakIterator getLineInstance(final Locale locale) {
        return getBreakInstance(locale, 2, "LineBreakRules", "LineBreakDictionary");
    }
    
    public static BreakIterator getCharacterInstance() {
        return getCharacterInstance(Locale.getDefault());
    }
    
    public static BreakIterator getCharacterInstance(final Locale locale) {
        return getBreakInstance(locale, 0, "CharacterBreakRules", "CharacterBreakDictionary");
    }
    
    public static BreakIterator getSentenceInstance() {
        return getSentenceInstance(Locale.getDefault());
    }
    
    public static BreakIterator getSentenceInstance(final Locale locale) {
        return getBreakInstance(locale, 3, "SentenceBreakRules", "SentenceBreakDictionary");
    }
    
    private static BreakIterator getBreakInstance(final Locale locale, final int n, final String s, final String s2) {
        if (BreakIterator.iterCache[n] != null) {
            final BreakIteratorCache breakIteratorCache = (BreakIteratorCache)BreakIterator.iterCache[n].get();
            if (breakIteratorCache != null && breakIteratorCache.getLocale().equals(locale)) {
                return breakIteratorCache.createBreakInstance();
            }
        }
        final BreakIterator breakInstance = createBreakInstance(locale, n, s, s2);
        BreakIterator.iterCache[n] = new SoftReference(new BreakIteratorCache(locale, breakInstance));
        return breakInstance;
    }
    
    private static BreakIterator createBreakInstance(final Locale locale, final int n, final String s, final String s2) {
        final ResourceBundle bundle = ResourceBundle.getBundle("com.ibm.oti.text.resources.BreakIteratorRules", locale);
        final String[] stringArray = bundle.getStringArray("BreakIteratorClasses");
        final String string = bundle.getString(s);
        if (stringArray[n].equals("RuleBasedBreakIterator")) {
            return new RuleBasedBreakIterator(string);
        }
        if (stringArray[n].equals("DictionaryBasedBreakIterator")) {
            try {
                return new DictionaryBasedBreakIterator(string, ((URL)bundle.getObject(s2)).openStream());
            }
            catch (final IOException ex) {}
            catch (final MissingResourceException ex2) {}
            return new RuleBasedBreakIterator(string);
        }
        throw new IllegalArgumentException(Msg.getString("K000f", stringArray[n]));
    }
    
    public static synchronized Locale[] getAvailableLocales() {
        return Locale.getAvailableLocales();
    }
    
    private static final class BreakIteratorCache
    {
        private BreakIterator iter;
        private Locale where;
        
        BreakIteratorCache(final Locale where, final BreakIterator breakIterator) {
            this.where = where;
            this.iter = (BreakIterator)breakIterator.clone();
        }
        
        Locale getLocale() {
            return this.where;
        }
        
        BreakIterator createBreakInstance() {
            return (BreakIterator)this.iter.clone();
        }
    }
}
