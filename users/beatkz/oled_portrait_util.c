#ifdef OLED_ENABLE

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
  if (is_keyboard_master()){
    return OLED_ROTATION_270;  // flips the display 90 degrees if master
  } else{
    return OLED_ROTATION_180;  // flips the display 180 degrees if offhand
  }
  return rotation;
}

static char to_1x(uint8_t x) {
    x &= 0x0f;
    return x < 10 ? x + '0' : x + 'a' - 10;
}

void oled_write_layer_state(void){
    // Host Keyboard Layer Status
    oled_write_P(PSTR("Layer"), false);
    for (uint8_t i = 1; i < 6; i++) {
        oled_write_char((layer_state_is(i) ? to_1x(i) : '-'), false);
    }
}

void oled_write_host_led_state(void) {
    const led_t led_state = host_keyboard_led_state();
    oled_write_P(PSTR("Locks"), false);
    oled_write_P(led_state.num_lock ? PSTR("N ") : PSTR("- "), false);
    oled_write_P(led_state.caps_lock ? PSTR("C ") : PSTR("- "), false);
    oled_write_ln_P(led_state.scroll_lock ? PSTR("S") : PSTR("-"), false);
}

// 音階テーブル (PROGMEMに保持)
// マイナス側：Gb, G, Ab, A, Bb, B
// 基準   ：C
// プラス側 ：C#, D, D#, E, F, F#
static const char transpose_names[13][4] PROGMEM = {
    "Gb", "G ", "Ab", "A ", "Bb", "B ",
    "C ",
    "C#", "D ", "D#", "E ", "F ", "F#"
};

static void render_midi_status(void) {
#ifdef MIDI_ADVANCED
    char buf[8];

    bool is_accent = (get_mods() & MOD_MASK_SHIFT) || (get_oneshot_mods() & MOD_MASK_SHIFT);

    // --- Octave ---
    oled_write_P(PSTR("O:"), false);
    itoa(midi_config.octave - 2, buf, 10);
    oled_write(buf, false);
    oled_write_P(PSTR("\n"), false);

    // --- Transposition (修正した音階テーブル適用) ---
    oled_write_P(PSTR("T:"), false);

    // transpose (-6 ~ +6) を配列インデックス (0 ~ 12) に変換
    int8_t tr = midi_config.transpose;
    if (tr < -6) tr = -6;
    if (tr > 6)  tr = 6;
    uint8_t idx = tr + 6;

    // テーブルから音名を出力
    oled_write_P(transpose_names[idx], false);
    oled_write_P(PSTR("\n"), false);

    // --- Velocity ---
    oled_write_P(PSTR("V:"), false);
    itoa(midi_config.velocity, buf, 10);
    oled_write(buf, false);
    oled_write_P(PSTR("\n"), false);

    // --- Accent Indicator ---
    if (is_accent) {
        oled_write_P(PSTR("ACC!\n"), true);
    } else {
        oled_write_P(PSTR("    \n"), false);
    }

#else
    oled_write_P(PSTR("MIDI\nOFF\n"), false);
#endif
}

static unsigned int type_count = 0;
void count_type(void) {
    type_count++;
}

void oled_write_type_count_portrait(void) {
    static char type_count_str[5];
    oled_write_P(PSTR("Types"), false);
    itoa(type_count, type_count_str, 10);
    oled_write_ln(type_count_str, false);
}

bool oled_task_user(void) {
    oled_write_layer_state();
    oled_write_host_led_state();
    render_midi_status();
    oled_write_type_count_portrait();
    return false;
}
#endif // OLED_ENABLE

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
#ifdef OLED_ENABLE
    if (record->event.pressed) {
        count_type();
    }
#endif
    return true;
}