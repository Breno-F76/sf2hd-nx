// SF2HD: lo que dice el marcador en este cuadro (lo llena sf2hd_marcador.h y lo dibuja sf2hd_marcador_draw.h)
#pragma once
struct Sf2hdMarcador {
	bool on; int ch[2], alt[2]; bool nombre[2]; char pts[2][10], rec[10], ini[6], aviso[2][20]; int reloj; int gana[2];
	int ronda; bool final; int batalla; int escala, cuenta, fase; bool pelea, suma; float luz; };      // ronda: 0 nada, 1.. el numero; pelea: toca FIGHT!; escala y cuenta: por donde va el rotulo (RAM FFD10C, FFD114 y FFD0F9: 2 crece, 4 quieto, 6 la voz dice el numero, 8 se va); suma: esta la cuenta TIME/VITAL/BONUS; luz: el fundido del juego (0 = aun no se ensena)
