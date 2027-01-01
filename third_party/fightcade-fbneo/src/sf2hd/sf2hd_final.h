#ifndef SF2HD_FINAL_H
#define SF2HD_FINAL_H
// ---- SF2HD: PANTALLAS DE DERROTA Y DE CONTINUE (v30, solo presentacion). Todo sale de la RAM y de la paleta del juego en ese mismo cuadro: aqui no
// se guarda nada de un cuadro a otro, asi que rebobinar en linea, las repeticiones y los estados guardados dan siempre la misma imagen.
struct Sf2hdFinal {
	int scene;				// 0 ninguna (solo ir cargando), 1 la frase del ganador, 2 Continue
	int stage;				// escenario (0..11) donde se peleo
	int win, los;			// personajes (0..11) que ganan y pierden
	int winAlt, losAlt;		// si llevan el traje alterno
	int light;				// fundido del juego: 0 negro .. 15 entero
	int digit, count;		// cuenta del vencido (9..0) y cuadros que le quedan a esa cifra (80..1); digit = -1 si no hay cuenta
	int start;				// cuadros desde que apreto Start (0 = todavia no)
	int over;				// se acabo la cuenta: 1 y, desde que sale GAME OVER, 2..151, un cuadro cada vez (0 = no)
	int coin;				// hay ficha: PUSH START; si no, INSERT COIN
	int both;				// tambien hara falta el Continue: se va cargando
	int wide;				// 1 = la vista elegida es 16:9
};
const Sf2hdFinal* Sf2hdFinalGet();		// NULL si no toca ninguna o el HD no se esta mostrando
#endif
