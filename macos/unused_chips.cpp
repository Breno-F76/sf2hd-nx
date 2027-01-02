// Chips that this CPS-1 game does not have. The Switch linker discards the code that
// refers to them; other linkers want the symbols to exist.
int z80pio_irq_state() { return 0; }
int z80pio_irq_ack() { return 0; }
void z80pio_irq_reti() {}
void z80pio_exit() {}
void z80pio_reset() {}
void z80pio_scan(int) {}
void cps2_decrypt_game_data() {}
