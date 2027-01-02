package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import fi.hybrid.a2dg.SolidPaint;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.util.Arrays;
import java.util.Hashtable;
import java.util.Properties;
import java.util.Vector;

/**
 * The HMI's themes (research/THEME.md): the original look and one for each directory in DIRECTORY, picked in SETUP MMI
 * and read once at start. The screens keep the stock paint values; text and graphics are mapped to the theme's when a
 * widget asks RedrawContext for them.
 */
public class Theme {
    public static final int TEXT = 0xFFD3D8E0;
    public static final int TEXT_SECONDARY = 0xFF98A1AE;
    public static final int TEXT_DISABLED = 0xFF626A76;
    public static final int TEXT_UNAVAILABLE = 0xFF464C56;
    public static final int LIGHT_BG = 0xFFEEF1F5;

    public static final int MEDIA = 0;
    public static final int CAR = 1;
    public static final int NAVI = 2;
    public static final int PHONE = 3;
    private static final String[] ACCENT_KEYS = new String[]{"media", "car", "navigation", "phone"};

    private static final String DIRECTORY = "/mnt/efs-system/lsd/themes/";
    private static final String CHOICE_FILE = "/HBpersistence/theme";
    private static final String ORIGINAL = "original";

    /** Bitmaps in the theme's images/HMISystemEvolution, each followed by those of the other accents. */
    public static final int BITMAP_BACKGROUND = 8640;
    public static final int BITMAP_ROW = 8644;
    /** The lit keys of the rails, in the order of KEYS. */
    public static final int BITMAP_KEY = 8648;
    public static final int BITMAP_BAND_SCALE = 8656;
    public static final int BITMAP_BAND_POINTER = 8657;

    private static final String[] KEYS = new String[]{"HMINavi", "HMIInfo", "HMICar", "HMISettings", "HMITuner", "HMIMedia", "HMIAddressBook", "HMIPhone"};
    private static final int KEYS_PER_CORNER = 2;
    private static final int KEY_HEIGHT = 86;
    /** How much further in than stock the soft key labels are: the trim round the display covers its edge. tools/theme.py has it for the lamps. */
    private static final int SOFT_KEY_INSET = 8;
    private static final Hashtable paints = new Hashtable();
    private static int lastKey = -1;
    private static final Vector ids = new Vector();
    private static final Vector names = new Vector();
    private static int current = 0;
    private static boolean light = false;
    private static String images;
    private static String font;
    private static int[] accents;

    /** For the 800x480 display; the 3G Basic shares these classes and stays stock. */
    public static void enable() {
        if (ids.isEmpty()) {
            Theme.find();
            current = Theme.pick(Theme.readChoice());
            if (current > 0) {
                Theme.load((String)ids.elementAt(current));
            }
        }
    }

    private static void find() {
        ids.addElement(ORIGINAL);
        names.addElement("Original");
        String[] stringArray = new File(DIRECTORY).list();
        if (stringArray == null) {
            return;
        }
        Arrays.sort(stringArray);
        for (int i = 0; i < stringArray.length; ++i) {
            Properties properties = Theme.read(stringArray[i]);
            if (properties != null) {
                ids.addElement(stringArray[i]);
                names.addElement(properties.getProperty("name", stringArray[i]));
            }
        }
    }

    /** The chosen theme, else the original look: a newer firmware may lack the theme that was chosen. */
    private static int pick(String string) {
        return Math.max(0, ids.indexOf(string));
    }

    private static void load(String string) {
        Properties properties = Theme.read(string);
        light = "light".equals(properties.getProperty("style"));
        accents = Theme.parseAccents(properties);
        font = properties.getProperty("font");
        images = DIRECTORY + string + "/images/";
    }

    /** A theme's properties, null when it is not one the HMI can show. */
    private static Properties read(String string) {
        Properties properties = new Properties();
        InputStream inputStream = null;
        try {
            inputStream = new FileInputStream(DIRECTORY + string + "/theme.properties");
            properties.load(inputStream);
            Theme.parseAccents(properties);
            return properties;
        }
        catch (Exception exception) {
            AbstractWidget.logChannel.log(10000, "Theme#read %1 is not a theme: %2", (Object)string, (Object)exception);
            return null;
        }
        finally {
            Theme.close(inputStream);
        }
    }

    private static int[] parseAccents(Properties properties) {
        int[] nArray = new int[ACCENT_KEYS.length];
        for (int i = 0; i < nArray.length; ++i) {
            nArray[i] = 0xFF000000 | Integer.parseInt(properties.getProperty(ACCENT_KEYS[i]), 16);
        }
        return nArray;
    }

    private static String readChoice() {
        InputStream inputStream = null;
        try {
            inputStream = new FileInputStream(CHOICE_FILE);
            byte[] byArray = new byte[64];
            int n = inputStream.read(byArray);
            return n < 0 ? "" : new String(byArray, 0, n).trim();
        }
        catch (IOException iOException) {
            return "";
        }
        finally {
            Theme.close(inputStream);
        }
    }

    private static void close(InputStream inputStream) {
        if (inputStream != null) {
            try {
                inputStream.close();
            }
            catch (IOException iOException) {}
        }
    }

    /** The themes to choose from; the first is the original look. */
    public static int getCount() {
        return names.size();
    }

    public static String getName(int n) {
        return (String)names.elementAt(n);
    }

    /** The theme the HMI started with. */
    public static int getCurrent() {
        return current;
    }

    /** Stores the theme for the next start; false when it could not be stored. */
    public static boolean choose(int n) {
        if (n < 0 || n >= ids.size()) {
            return false;
        }
        FileOutputStream fileOutputStream = null;
        try {
            fileOutputStream = new FileOutputStream(CHOICE_FILE);
            fileOutputStream.write(((String)ids.elementAt(n)).getBytes());
            return true;
        }
        catch (IOException iOException) {
            AbstractWidget.logChannel.log(10000, "Theme#choose %1 failed", (Object)CHOICE_FILE);
            return false;
        }
        finally {
            if (fileOutputStream != null) {
                try {
                    fileOutputStream.close();
                }
                catch (IOException iOException) {}
            }
        }
    }

    public static boolean isEnabled() {
        return current > 0 && !light;
    }

    public static boolean isLight() {
        return light;
    }

    /** The font of the theme, or the stock one. */
    public static String font(String stock) {
        return font == null ? stock : font;
    }

    /** The file of an image: the theme's if it has one, else the stock one. */
    public static String image(String root, String string) {
        if (images != null && new File(images + string).exists()) {
            return images + string;
        }
        return root + string;
    }

    /** MEDIA, CAR, NAVI or PHONE for a stock accent or its dimmed soft key shade, -1 for any other colour. */
    public static int section(int stock) {
        switch (stock) {
            case -37376:
            case -5603231: {
                return MEDIA;
            }
            case -65536:
            case -6068120: {
                return CAR;
            }
            case -13657089:
            case -9004872: {
                return NAVI;
            }
            case -15532544:
            case -16711936:
            case -9962982:
            case -9006489: {
                return PHONE;
            }
        }
        return -1;
    }

    private static boolean isDimmed(int stock) {
        return stock == -5603231 || stock == -6068120 || stock == -9004872 || stock == -9006489;
    }

    public static int graphics(int stock) {
        if (light) {
            return Theme.lightColor(stock);
        }
        if (!Theme.isEnabled()) {
            return stock;
        }
        int n = Theme.section(stock);
        if (n >= 0) {
            return accents[n];
        }
        return Theme.neutral(stock);
    }

    /** Text is neutral; only a highlighted soft key (state 3) keeps the accent. */
    public static int text(int state, int stock) {
        if (light) {
            return Theme.lightColor(stock);
        }
        if (!Theme.isEnabled()) {
            return stock;
        }
        if (Theme.section(stock) < 0) {
            return Theme.neutral(stock);
        }
        if (Theme.isDimmed(stock)) {
            return TEXT_SECONDARY;
        }
        return state == 3 ? Theme.graphics(stock) : TEXT;
    }

    /** Adapts stock dark-mode ARGB colours for crisp readability on LIGHT_BG. */
    public static int lightColor(int argb) {
        if (!light) {
            return argb;
        }
        int a = (argb >>> 24) & 0xFF;
        if (a == 0) {
            return argb;
        }
        int r = (argb >>> 16) & 0xFF;
        int g = (argb >>> 8) & 0xFF;
        int b = argb & 0xFF;

        int max = Math.max(r, Math.max(g, b));
        int min = Math.min(r, Math.min(g, b));
        int chroma = max - min;

        if (chroma <= 24) {
            int lum = (r * 77 + g * 150 + b * 29) >> 8;
            if (lum >= 200) {
                return (a << 24) | 0x141820;
            }
            if (lum <= 24) {
                return (a << 24) | 0x141820;
            }
            int mapped = 116 + ((200 - lum) * 32) / 176;
            if (mapped < 96) {
                mapped = 96;
            }
            if (mapped > 152) {
                mapped = 152;
            }
            return (a << 24) | (mapped << 16) | (mapped << 8) | Math.min(255, mapped + 8);
        }

        int nr = r;
        int ng = g;
        int nb = b;
        if (r >= g && r >= b) {
            if (g > 75 && b < 80) {
                nr = (r * 76) / 100;
                ng = (g * 62) / 100;
                nb = (b * 55) / 100;
            } else if (chroma < 90) {
                nr = (r * 76) / 100;
                ng = (g * 66) / 100;
                nb = (b * 68) / 100;
            } else {
                nr = (r * 78) / 100;
                ng = (g * 45) / 100;
                nb = Math.max(nb, 22);
            }
        } else if (g >= r && g >= b) {
            nr = (r * 55) / 100;
            ng = (g * 54) / 100;
            nb = (b * 60) / 100;
        } else {
            nr = (r * 60) / 100;
            ng = (g * 62) / 100;
            nb = (b * 76) / 100;
        }
        if (nr < 0) nr = 0; else if (nr > 255) nr = 255;
        if (ng < 0) ng = 0; else if (ng > 255) ng = 255;
        if (nb < 0) nb = 0; else if (nb > 255) nb = 255;
        return (a << 24) | (nr << 16) | (ng << 8) | nb;
    }

    private static int neutral(int stock) {
        switch (stock) {
            case -8355712: {
                return TEXT_DISABLED;
            }
            case -11513776: {
                return TEXT_UNAVAILABLE;
            }
        }
        return stock;
    }

    public static SolidPaint graphics(SolidPaint stock) {
        int n = stock.getColor();
        int n2 = Theme.graphics(n);
        if (n2 == n) {
            return stock;
        }
        Integer key = new Integer(n2);
        SolidPaint solidPaint = (SolidPaint)paints.get(key);
        if (solidPaint == null) {
            solidPaint = new SolidPaint(n2);
            paints.put(key, solidPaint);
        }
        return solidPaint;
    }

    /** Index in KEYS of the control panel key that opens this screen's application, -1 for none. The sound screens belong to the one they were opened from. */
    public static int key(AbstractScreenFactory screenFactory) {
        String string = screenFactory == null ? null : screenFactory.getName();
        if (string != null) {
            for (int i = 0; i < KEYS.length; ++i) {
                if (string.startsWith(KEYS[i])) {
                    lastKey = i;
                    return i;
                }
            }
            if (string.startsWith("HMITone")) {
                return lastKey;
            }
        }
        return -1;
    }

    /** Corner (0 NW, 1 SW, 2 NE, 3 SE) whose soft key bitmap draws the key. */
    public static int corner(int key) {
        return key / KEYS_PER_CORNER;
    }

    /** Where a label starts; only the soft keys' labels are 208x50. */
    public static int softKeyLabelX(int x, int width, int height) {
        if (!Theme.isEnabled() || width != 208 || height != 50) {
            return x;
        }
        return x < 400 ? x + SOFT_KEY_INSET : x - SOFT_KEY_INSET;
    }

    public static int keyY(int key) {
        return key % KEYS_PER_CORNER * KEY_HEIGHT + (key / KEYS_PER_CORNER % 2 == 0 ? 21 : 0);
    }
}
