// SF2HD v31, MODO 2D: agua animada sobre el fondo dibujado (sf2hd/efectos-2d/agua.json y agua.hlsl). El nucleo solo dice detras de que orden va cada
// una y donde cae su ancla en este cuadro; la pinta la tarjeta (../sf2hd_agua_gpu.h). Funcion pura del cuadro: scroll y contador de la ROM, sin estado.
#pragma once
#include <string>

namespace sf2hd {

struct agua_def { std::string scene, region, ancla; float u = 0, v = 0; };      // region: principio de su id; ancla: id de la region cuyo texel (u, v) es el origen de coordenadas
struct agua_cmd { unsigned cmd; int cual; float x, y, s3x, s3y, cuadro; };      // despues de la orden cmd; x, y = ancla en px HD de pantalla; s3 = scroll de la capa 3 en px nativos; cuadro = 0xFF82F9 (0..255)

}
// Lo que lee el pintor de cada entrada de agua.json (la rellena sf2hd_modo2d.h)
struct Sf2hdAgua { std::string tecnica, mapa, mascara; int caja[4]; int mezcla; float k[13][4]; };      // caja: px HD desde el ancla; mezcla 0 = sustituye, 1 = vapor (alfa, en lineal), 2 = suma (en lineal)
