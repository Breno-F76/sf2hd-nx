// Lo escribe prog/pasos_tabla.py a partir de los dibujos HD de las caminatas: en que registro del guion apoya un pie y a cuantos px HD del centro del cuerpo (+ = hacia delante).
#pragma once
namespace sf2hd { namespace fx {
struct paso_t { unsigned first; int n, k; struct { int reg, dx; } a[2]; };      // primer registro del guion (24 bytes por registro), registros, apoyos
const paso_t PASOS[] = {
	{ 0x04dd30u, 6, 1, { { 0, -78 } } },      // personaje 0, atras
	{ 0x04dc9cu, 6, 1, { { 1, 56 } } },      // personaje 0, adelante
	{ 0x05aa1au, 8, 1, { { 1, -156 } } },      // personaje 2, atras
	{ 0x05a956u, 8, 1, { { 7, 164 } } },      // personaje 2, adelante
	{ 0x060ff4u, 5, 1, { { 4, -144 } } },      // personaje 3, atras
	{ 0x060f78u, 5, 1, { { 0, 15 } } },      // personaje 3, adelante
	{ 0x0679d8u, 6, 1, { { 0, -79 } } },      // personaje 4, atras
	{ 0x067944u, 6, 1, { { 1, 58 } } },      // personaje 4, adelante
	{ 0x06d462u, 12, 2, { { 0, -96 }, { 6, -108 } } },      // personaje 5, atras
	{ 0x06d33eu, 12, 2, { { 0, 106 }, { 6, 94 } } },      // personaje 5, adelante
	{ 0x074228u, 6, 1, { { 3, -81 } } },      // personaje 6, atras
	{ 0x074194u, 6, 1, { { 0, 140 } } },      // personaje 6, adelante
	{ 0x07b6a4u, 12, 2, { { 1, -150 }, { 7, -116 } } },      // personaje 7, atras
	{ 0x07b580u, 12, 2, { { 2, 123 }, { 7, 116 } } },      // personaje 7, adelante
	{ 0x081d62u, 4, 1, { { 3, -166 } } },      // personaje 8, atras
	{ 0x081cfeu, 4, 1, { { 3, 180 } } },      // personaje 8, adelante
	{ 0x086f84u, 6, 1, { { 0, 110 } } },      // personaje 9, adelante
	{ 0x08aec4u, 7, 1, { { 1, 106 } } },      // personaje 10, adelante
	{ 0x08f97cu, 6, 1, { { 4, 137 } } },      // personaje 11, adelante
};
} }
