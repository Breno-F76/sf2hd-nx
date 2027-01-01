// SF2HD CONTADOR DE COMBOS (idea de un jugador; pedido de user, 31-dic-2026). SOLO PRESENTACION: lee la RAM y no escribe nada.
// La cuenta parte de la del entrenamiento de Ulgrot (combat_stats.lua): si baja la vida del rival mientras no puede moverse, es un golpe mas; cuando vuelve a
// poder, el combo se acabo. Aqui ademas: los dos jugadores, no cuenta lo que entra por encima de la guardia (reaccion 6 u 8) ni los agarres (estado 20), y
// el rotulo sale en cuanto el rival toca el suelo, se recupera o pierde la pelea. Si cae mareado y le siguen pegando, la cuenta sigue: no pudo defenderse.
// El anfitrion llama a apuntar_combo() en CADA cuadro emulado, tambien en los que el rollback recalcula. Hay una casilla por cuadro de juego (contador 0xFF82F9)
// y cada una sale solo de la anterior y de la RAM: al volver atras se reescriben y un golpe que no llego a existir desaparece de la cuenta.
#pragma once
#include <cstdint>

namespace sf2hd { namespace fx {

struct combo { std::int16_t vida = 0, y = 0, dano = 0, rdano = 0; std::uint8_t st = 0, n = 0, visto = 0, rn = 0, edad = 250; bool vivo = false, aire = false; };      // rn, rdano, edad: el rotulo
struct combos { struct casilla { bool hay = false; combo c[2]; } h[256]; std::uint8_t F = 0; bool hay = false; };
template <class R8> void apuntar_combo(R8 &&r8, combos &N) {
	auto r16 = [&](std::uint32_t a) { return (int(r8(a)) << 8) | int(r8(a + 1)); };
	const bool pelea = r16(0xff8000u) == 2 && r16(0xff8004u) == 4 && r16(0xff8008u) >= 8 && !r8(0xff82d6u) && r8(0xff864fu) < 12 && r8(0xff894fu) < 12;      // ni demostracion ni bonus
	const std::uint8_t F = std::uint8_t(r8(0xff82f9u)); const int salto = std::int8_t(F - N.F);
	if (!pelea || !N.hay || salto > 1 || salto < -40) for (auto &q : N.h) q.hay = false;      // otro momento de la partida
	N.F = F; N.hay = pelea; if (!pelea) return;
	const combos::casilla &a = N.h[std::uint8_t(F - 1)]; combos::casilla q; q.hay = true;
	for (int j = 0; j < 2; ++j) {      // j = quien pega; v = el otro
		const std::uint32_t v = j ? 0xff83beu : 0xff86beu; combo c = a.hay ? a.c[j] : combo(); const int antes = c.vida, vida = std::int16_t(r16(v + 0x2a)), y = std::int16_t(r16(v + 0x0a)), st = r8(v + 3), re = r8(v + 0x4b);
		const bool guardia = re == 6 || re == 8, golpe = a.hay && vida < antes && antes >= 0 && !guardia && st != 20 && c.st != 20;
		if (c.edad < 250) ++c.edad;
		if (golpe) { if (!c.vivo) c.n = c.visto = 0, c.dano = 0; if (c.n < 99) ++c.n; c.dano = std::int16_t(c.dano + antes - (vida > 0 ? vida : 0)); c.vivo = true; c.aire = false; }
		if (c.vivo) {
			const bool cae = c.aire && y <= 40, ko = vida < 0, libre = !golpe && ((st != 14 && st != 18) || (st == 14 && guardia));
			if ((cae || ko || libre) && c.n >= 2 && c.n > c.visto) { c.rn = c.visto = c.n; c.rdano = c.dano; c.edad = 0; }
			c.aire = y > 40; if (libre || ko) c.vivo = false;
		}
		c.vida = std::int16_t(vida); c.y = std::int16_t(y); c.st = std::uint8_t(st); q.c[j] = c;
	}
	N.h[F] = q; }

} }
