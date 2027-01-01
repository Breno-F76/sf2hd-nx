// ---- SF2HD: MENU DE PAUSA, lo que ve el dibujo (sf2hd_pausa_draw.h). Lo rellena sf2hd_pausa.h. Solo presentacion.
#ifndef SF2HD_PAUSA_UI_H
#define SF2HD_PAUSA_UI_H
struct Sf2hdPausaUi {
	int modo;					// 0 cerrado, 1 menu, 2 controles, 3 confirmar la salida
	int previo;					// START se esta manteniendo: el dibujo va preparando sus letras
	int red;					// partida en red: panel chico a un lado y la pelea sigue
	int sel;					// menu: 0 continuar, 1 pantalla, 2 controles, 3 salir, 4 velocidad
	int vel;					// velocidad del juego 0..5; -1 = aqui no se puede cambiar (en red, entrenamiento) y su fila no sale
	int vista;					// 0 4:3, 1 16:9, 2 original
	int alMenu;					// el juego lo abrio SF2HD.exe: se vuelve a su menu
	int si;						// confirmacion: 1 = si
	int cols, col, fila;		// controles: jugadores que se ensenan y casilla elegida
	int quien, mando;			// jugador que lo abrio; 1 = su START es un boton de mando
	int espera;					// 1 = esperando la tecla nueva de esa casilla
	unsigned ahora, tAbre, tEspera, tCambio;	// milisegundos
	int cambio[2];				// ultimas casillas cambiadas (jugador * 12 + accion), -1 ninguna
	wchar_t nombre[2][12][40];	// tecla o boton de cada accion, ya traducido
};
static inline int Sf2hdPausaFilas(const Sf2hdPausaUi* u) { return u->vel >= 0 ? 5 : 4; }
static inline int Sf2hdPausaFila(const Sf2hdPausaUi* u, int i) { static const int f[2][5] = { { 0, 1, 2, 3, 3 }, { 0, 1, 4, 2, 3 } }; return f[u->vel >= 0 ? 1 : 0][i]; }		// que opcion va en cada fila
const Sf2hdPausaUi* Sf2hdPausaGetUi();
const wchar_t* Sf2hdPausaBoton(int k);		// nombre del boton asignado a una accion (7 patada debil: aceptar, 8 patada media: volver): del mando si alguno de los dos lo usa
int Sf2hdPausaCongelada();		// 1 = la emulacion esta detenida por este menu (nunca en red)
#endif
