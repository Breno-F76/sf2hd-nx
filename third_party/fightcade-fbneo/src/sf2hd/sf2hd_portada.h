#ifndef SF2HD_PORTADA_H
#define SF2HD_PORTADA_H
// ---- SF2HD: PORTADA EN 16:9 (v31, solo presentacion). La entrada del juego (calle, golpe, palomas, edificio, letrero) es una pelicula nuestra de 12,5 s que se pinta encima
// de la ventana mientras el juego, por debajo, sigue con la suya. El juego manda en los tiempos: que cuadro de la pelicula toca sale de su RAM y de su reloj.
// Archivos: sf2hd/portada/portada.mp4 (H.264, 1920x1080, 24 por segundo) y publico.mp3. Si faltan, o Windows no puede leerlos, queda la entrada de siempre.
struct Sf2hdPortada {
	int fase;		// 0 nada, 1 ir abriendo la pelicula (faltan un par de segundos), 2 en pantalla
	float t;		// segundos de la pelicula
	int calle;		// 1 = el juego ya esta en su entrada (aunque a la pelicula le falten unos cuadros): se tapa en negro
	int wide;		// 1 = la vista elegida es 16:9
};
const Sf2hdPortada* Sf2hdPortadaGet();		// NULL si el HD no esta mostrandose
// lectura (sf2hd_portada_video.h, dentro de sf2hd_music.cpp, que ya usa Media Foundation)
void Sf2hdPortadaAbre(); void Sf2hdPortadaCierra(); bool Sf2hdPortadaFallo();
int Sf2hdPortadaCuadro(int want, int have, unsigned char* y, int ypitch, unsigned char* uv, int uvpitch);		// copia el cuadro mas nuevo que no pase de want; -1 si no hay uno distinto de have
int Sf2hdPortadaHay(int want, int have);		// lo mismo, solo pregunta
bool Sf2hdPortadaLista();		// ya hay algun cuadro descomprimido
void Sf2hdPortadaSuena(bool on, float t);
enum { SF_PORTADA_W = 1920, SF_PORTADA_H = 1080, SF_PORTADA_FPS = 24 };
#endif
