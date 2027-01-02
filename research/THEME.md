# Themes

The 800x480 HMI (3G High) has a theme selector: SETUP > Settings > MMI 3G endgame > Theme. `Original` is the stock look, and each
directory under `src/theme/` is one more entry. The choice is kept in `/HBpersistence/theme` (the directory's name) and read once when
the HMI starts, so it applies after a restart of the MMI. Without a choice, or when the firmware no longer has the chosen theme,
the HMI starts with `Original`. The 3G Basic shares most of the classes and stays stock (`Theme.enable()` is only called for the
High's terminal).

With a theme the HMI has a dark background lit in the section's colour, key rails instead of the knob's metal surround, one plate behind
the focused row instead of the arc with the ball and a row of keys instead of the function wheel. Nearly everything goes through the
widgets its 1100 or so screens share; only the tuning, media control and Bluetooth playing screens are laid out anew. All of it is
behind `Theme.isEnabled()`: with `Original` the stock code runs, with the stock images and font.

## Making a theme

A theme has the layout above with its own colours, and if it wants its own font and images. `src/theme/modern/` is the example;
`make fw hnav-eu` packs every directory it finds, and the HMI lists them by itself.

| In `src/theme/<id>/` | What |
|---|---|
| `theme.properties` | `name` (1 to 20 characters, shown in the selector) and the section colours `media`, `car`, `navigation`, `phone` as `RRGGBB`; all required. Optional `style=light` keeps the stock layout and font in light colours (in-memory PNG adaptation, no extra images in flash) |
| `font.ttf` | Optional, with `font=` its family name in `theme.properties`. TrueType outlines; `font.weight` (450) picks the weight of a variable font, `font.scale` (1) its size. Without it the theme has the stock font |
| `images/<module>/<id>.png` | Optional; replaces the image of that id, for instance `images/HMISystemEvolution/8640.png` for the media background. `<module>` is a directory of `lsd/images`, the size should be the stock image's |

`<id>` is made of `a-z`, `0-9`, `_` and `-`. The build stops with the reason when something is wrong in the directory. A theme's licence files
may be in it too. efs-system is a 20 MB flash partition with room for about three themes: `modern` takes 1 MB, and each further one up to 0.9 MB, as
files that are the same in several themes are stored once and linked. The build stops when they do not fit. On the unit a theme is `/mnt/efs-system/lsd/themes/<id>/`, and its font is next to the stock fonts in
`/mnt/ifs-root/java/resources`.

To go back without the menu: `echo original > /HBpersistence/theme` in a shell on the unit ([`DEBUGGING.md`](../DEBUGGING.md)), then restart.

## Design of the modern theme

- Text is neutral (`Theme.TEXT`, secondary, disabled); the accent marks only what is selected, lit or a control. Each
  section keeps a colour of its own, as in the stock HMI: media amber, car red, navigation blue, phone green.
- The rails are the control panel: NAV, INFO, CAR, SETUP left and RADIO, MEDIA, NAME, TEL right, with the key of the
  current application lit. Right-hand drive cars have the two groups swapped on the panel; the rails do not follow yet.
- A call shows one handset. Stock draws two, each up or down, and a line between them (38005 to 38008).
- The bar next to each soft key label is the key's lamp: dim when the key does something, lit while its menu is open.

## Where things are

| What | Where |
|---|---|
| Finding, reading and choosing themes, bitmap ids, which key an application has | `src/lsd/de/audi/tghu/hmi/view/Theme.java` |
| The row in the menu | `SettingsScreenEndgame`, `ThemeTexts`, `AppSettings` (model 110209) |
| Theme image or stock image | `Theme.image`, called by `ImageLoader` |
| Stock paints to theme colours | `RedrawContext`: `getColor` is for text, `getPaint` and `getAccent` for graphics |
| Background | `HWGManager.updateBackground`; none while the display context has a map, video or browser behind the HMI, and none on screens without the frame: display off and sleep must stay black |
| Focused row, scroll arrows | `CursorBarWidgetEvolution` |
| Rails, soft key lamps | `SoftKeyWidgetEvolution`, positions in `LayoutEvolution` |
| Function keys | `AbstractFunctionWheelWidget.layoutRow` places the screens' wheel buttons in a row; clockwise becomes left to right |
| FM scale | `BandScaleWidget` |
| Bluetooth playing screen | `NowPlayingWidget`, with `TrackProgressWidget` there and in its control menu |
| Bitmaps and font | `tools/theme.py`, run by `tools/pack_fw.sh` |

`tools/theme.py files` works on the stock images while the card is packed, so no Audi artwork is in the repo: it moves
the four stock accent hues to the theme's in every image, draws the chrome anew by id (`chrome()`), adds
8640 to 8657 to `HMISystemEvolution` and writes only the images that differ from the stock ones. Road signs, photos and warning symbols
keep the stock image (`KEEP`). Greyscale images are left alone, as the HMI loads some of them as masks.

`tools/theme.py font` makes the HMI's font from `font.ttf` (for the modern theme Sofia Sans Semi Condensed, SIL OFL, `src/theme/modern/OFL.txt`):
the stock font's line metrics, and its private characters (U+E000 voice mail, U+E030 to E03F climate digits and units)
composed from the font's own glyphs. The stock file stays, as the map engine and the browser
load it by path. The rail and key outlines are Lucide's (ISC, `src/theme/LICENSE-lucide.txt`).

## Notes

- US units pick another stock font (`FontLoader`, country variants 1 to 3 and 10 to 12), Asian ones their own; both keep it.
- The open combo box shows its background outside the frame in the emulator, as stock does there: QEMU does not apply
  the composite's mask.
- Tested in the emulator with the EU card. A test build showed the screens by id (1130 of them). With `Original` they are the same, pixel for
  pixel, as those of a build without themes, except for a clock, counters, and a few pixels at the edge of combo boxes that also
  differ between two runs of that build. The climate pop-ins (about 30 ids from 60080 to 60113) cannot be shown by id and were not compared.
  With a theme, used by hand: radio, iPod and Bluetooth playback, a call, directory, Car and Setup, parking with sensors, voice control, volume
  pop-up, and an Android Auto session with `aa-phone`. Not seen: a map picture (no navigation data there), DVD video, a camera picture.
- Tested on a car: Q5 8R, 3G High EU, head unit 8T1 035 666 E. Seen there: a map with a route, Bluetooth playback, a call, directory, the Car menu,
  the seat heating pop-up and the parking sensors. The trim round its display covers about 4 pixels at the right edge, so the soft key labels
  and lamps are 8 pixels further in than stock (`Theme.SOFT_KEY_INSET`, `INSET` in `tools/theme.py`); that change and the single handset
  of the call screens have only run in the emulator.
- The selector was tested with two more themes, a stored theme that does not exist, an empty choice and an unreadable `theme.properties`:
  the HMI starts with `Original` and leaves the broken theme out of the list.
- The US and Chinese sources were only compiled, against the EU class library (it lacks one class that the Chinese `HWGManager` uses); their
  cards were not built with the selector.
- The background is one more 800x480 layer for the NV18 to draw.
