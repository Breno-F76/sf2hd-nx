// SF2HD v31 STAGE 3D: un escenario de pelea dibujado con una malla en vez de con las capas del juego. Lo que el nucleo necesita saber y lo que
// entrega. El nucleo NO conoce ningun escenario: la descripcion la lee el adaptador de sf2hd/stage3d/<nombre>/escena.json (FORMATO-STAGE3D.txt) y la
// malla la pinta la tarjeta (../sf2hd_stage3d_gpu.h) debajo de los luchadores. Solo presentacion y SIN ESTADO: todo sale del cuadro.
#pragma once
#include <cstdint>
#include <string>
#include <utility>
#include <vector>
#include "sf2hd_stage3d_en.h"

namespace sf2hd {

struct stage3d_config {
	std::string scene;                       // escena 2D a la que sustituye (campo "scene" de su scene.json)
	bool over = false;                       // algo se pinta encima del cuadro ya iluminado (el sol): aux tiene que separar el marcador del escenario
	struct cross_shade { std::string id; float cx = 0, foot = 0, hw = 0, hh = 0, a = 0, dx = 0, dy = 0, wa = 0; std::vector<std::pair<float, float>> wheels; } cross[2];      // sombra en el piso de los OBJ que cruzan (comienzo de su id), en cada round
	bool dry2 = false;                       // en el segundo round el suelo ya esta seco: sin gotas ni ondas al pisar
	bool second = false; float rest[3] = { 1, 1, 1 }; std::vector<std::string> gone;      // segundo round con otra hora del dia: color de los OBJ que se quedan encima y cuales (comienzo de su id) no salen en el
	int rain_round = -1;                     // round en el que llueve (1 = el segundo; -1 = nunca; -2 = siempre)
	float look = 0, look_max = 0;            // "mira": paralaje por la posicion de los jugadores (camara fija): fuerza y tope en columnas
	struct resting { std::string id; int x = 0, y = 0; }; std::vector<resting> slides;      // "pegado": regiones 2D (comienzo de su id) y donde descansan en la pantalla; lo que se corran, se corren los grupos pegados
	stage3d_spots_config spots;              // "en", "fuegos" y "tinta"
	int row = 200;                           // fila nativa cuyo scroll de Scroll2 es la camara
	std::uint32_t loose = 0;                 // filas de paleta cuyos OBJ sin dibujo propio se quitan (los que se quedan, a medio salir de pantalla)
	float keep_row = 0;                      // fila nativa donde pisan los que se quedan, para su reflejo en el agua (0 = sin reflejo)
	bool zone = true; std::vector<std::uint8_t> zone_mask; int zone_w = 0, zone_h = 0;      // sombra de zona y contraluz de los luchadores (luz.json "zona_sombra"): se usa o no, y su mascara si no vale la del piso 2D
	std::vector<std::string> keep;           // OBJ de escena que se siguen dibujando encima (comienzo de su id)
	std::vector<std::string> conds;          // como mucho 64: comienzos de id de region u OBJ de escena; bit k = el juego lo ensena en este cuadro
	std::vector<std::pair<float, float>> cond_x;      // de cada uno, columnas de mundo entre las que tiene que estar su centro (first > second: en cualquier parte)
	// Objetos del escenario que el juego guarda en su RAM aunque no los ensene (las cajas de Guile): "id" se ve mientras exista uno con ese dibujo, este o no en pantalla.
	struct object { std::string id; std::uint32_t at = 0, step = 0; int count = 0; std::vector<std::uint32_t> draws; }; std::vector<object> objects;      // tabla de RAM (direccion, tamano, cuantos) y punteros a su dibujo (+0x1A); solo lectura
	std::vector<std::uint32_t> counters;     // como mucho 8: direcciones de RAM (un byte) que mueven franjas
	// suelo con agua: nivel, y altura del piso en la linea de los pies cada line_dx unidades de X desde line_x0 (para saber si un pie pisa agua)
	bool water = false; float level = 0, center = 0, line_x0 = 0, line_dx = 4, splash = 0; std::vector<float> line;
	float depth_at(float x) const { const float u = (x - line_x0) / line_dx; if (!water || u < 0 || u >= float(line.size()) - 1) return -9; const int k = int(u); return level - (line[k] + (line[k + 1] - line[k]) * (u - k)); }      // > 0: hay agua
};
struct stage3d_ring { float x, y, r, f; };               // onda en un charco: centro (unidades del escenario), radio y fuerza
struct stage3d_light { float x, y, i, r, g, b, reach; };      // px HD de pantalla, intensidad y color, los mismos que iluminan a los luchadores
struct stage3d_frame {
	bool on = false, lit = false;            // lit: la luz esta encendida en este cuadro (alta o media)
	const stage3d_config *config = nullptr;
	float slide[4][2] = {}; int slid = 0;    // "pegado": cuanto se corrio cada region en este cuadro (columnas y filas nativas, abajo positivo) y cuales estan a la vista
	float look = 0;                          // columnas que se corre el punto de vista sin mover el plano de los luchadores
	float cam = 0, dy = 0;                   // scroll de la fila de la camara; temblor vertical (filas nativas, abajo positivo)
	int level = 15;                          // brillo CPS1 de la escena (fundidos)
	std::uint8_t counter[8] = {}, tick = 0; bool rain = false, second = false;      // second: es el segundo round y el escenario tiene otra hora para el. tick: contador de cuadros 0xFF82F9; rain: en este cuadro llueve
	float body[2][7] = {};                   // con lluvia, cada luchador: esta, eje x y altura (px HD, de su posicion en la RAM) y su caja en el lienzo
	struct drop { float x, y, nx, age, r; } drops[64]; int ndrops = 0;      // salpicaduras en lo que mira al cielo de los luchadores: sitio (px HD), inclinacion del contorno, edad 0..1 y un numero al azar
	float time = 0;                          // segundos de round para lo que se mueve solo (frame_source::stage3d_time)
	std::uint64_t conds = 0;
	int nlights = 0; stage3d_light lights[16]; stage3d_spots spots;      // spots: los sprites que se dibujan como malla
	int nrings = 0; stage3d_ring rings[6];
};

}
