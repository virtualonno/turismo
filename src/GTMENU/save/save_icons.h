#ifndef GTMENU_SAVE_ICONS_H
#define GTMENU_SAVE_ICONS_H

/* Three compressed save icon streams, each expanding to a
 * 16-colour CLUT and three 16x16 four-bit frames. */
struct SaveIcons {
    unsigned char game[336];
    unsigned char replay[312];
    unsigned char setting[388];
};

extern struct SaveIcons k_gtmenu_mc_save_icon_data;

#endif
