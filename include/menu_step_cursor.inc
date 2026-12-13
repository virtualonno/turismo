    if (buttons & dec_mask) {
        if (sound >= 0) {
            menu_play_sfx(sound);
        }
        value--;
        if (value < 0) {
            if (wrap != 0) {
                value = count - 1;
            } else {
                value = 0;
            }
        }
    }
    if (buttons & inc_mask) {
        if (sound >= 0) {
            menu_play_sfx(sound);
        }
        value++;
        if (value >= count) {
            if (wrap != 0) {
                value = 0;
            } else {
                value = count - 1;
            }
        }
    }
    return value;
