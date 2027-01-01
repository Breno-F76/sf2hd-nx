// ---- SF2HD: VELOCIDAD DEL JUEGO (pedido de user, 31-dic-2026: para quien viene de Hyper Fighting). Se incluye una sola vez, desde
// burner/win32/run.cpp, tras sf2hd_versus.h y sf2hd_training.h y antes de sf2hd_pausa.h.
// Solo cambia el RITMO REAL al que se emulan los cuadros: cada cuadro es identico al de siempre y no se escribe RAM, estados ni grabaciones.
// Solo durante la pelea y los bonus de JUGAR SOLO y VERSUS LOCAL. En red, mirando una partida, reproduciendo una grabacion, grabando video y en
// el entrenamiento va siempre a 100 %. La portada, la seleccion, VS, Continue y los finales tampoco cambian.
// El sonido no cambia de tono: cada cuadro entrega menos muestras (aud_dsound3.cpp) y la musica MP3 sigue a su tiempo real.
// Se guarda en sf2hd\lanzador\lanzador.ini, velocidad=0..5: lo escriben el menu de pausa y SF2HD.exe.
static const int kVelPct[6] = { 100, 110, 120, 130, 140, 150 };
static int nVelNivel = -1;
int Sf2hdAudVelocidad(int pct);		// aud_dsound3.cpp: 1 = el sonido ya va a ese ritmo
static int VelNivel()
{
	if (nVelNivel < 0) { wchar_t v[8] = L""; SfAjuste(L"velocidad", L"0", v, 8); const char* e = getenv("SF2HD_TEST_VELOCIDAD"); nVelNivel = e && *e ? atoi(e) : _wtoi(v); if (nVelNivel < 0 || nVelNivel > 5) nVelNivel = 0; }
	return nVelNivel;
}
static bool VelPermitida()
{
#ifdef INCLUDE_AVI_RECORDING
	if (nAviStatus) return false;
#endif
	return bDrvOkay && !kNetGame && !kNetSpectator && nReplayStatus != 2 && nAudSelect == 0 && CpsRamFF != NULL && !Sf2hdTrainingOn() && !strcmp(BurnDrvGetTextA(DRV_NAME), "sf2ce");
}
static void VelTick()		// en cada RunIdle, entre dos cuadros
{
	int q = 100; if (VelNivel() > 0 && VelPermitida() && !VsB(0xff82d6) && VsW(0xff8000) == 2 && VsW(0xff8004) == 4 && VsW(0xff8008) >= 8) q = kVelPct[nVelNivel];
	if (q == 100 && nSf2hdVel == 100) return;
	if (!Sf2hdAudVelocidad(q)) { q = 100; Sf2hdAudVelocidad(100); }
	if (q != nSf2hdVel) { nSf2hdVel = q; VsLog("sf2hd velocidad: %d %% desde el cuadro %u", q, (unsigned)nCurrentFrame); }
}
