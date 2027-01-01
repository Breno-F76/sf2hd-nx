// SF2HD v31: RECORDATORIO del primer round, dibujo. Se incluye una sola vez desde vid_directx9.cpp, tras sf2hd_versus_draw.h (usa sus ayudantes). Este archivo es UTF-8 con BOM.
struct Sf2hdConsejo { int cual; float t, fin; }; const Sf2hdConsejo* Sf2hdConsejoGet();
#include "sf2hd_pausa_ui.h"
static struct { ID3DXFont* f; int h; IDirect3DStateBlock9* st; } sfCo = {};
static void SfConsejoRelease() { RELEASE(sfCo.f) RELEASE(sfCo.st) sfCo.h = 0; }
static const wchar_t* const kSfConsejo[4][SF_LENGUAS] = {		// es en pt fr it de ja zh-tw ko
	{ L"Pulsa Alt+F11 para cambiar el modo de video", L"Press Alt+F11 to change the video mode", L"Pressione Alt+F11 para mudar o modo de vídeo", L"Appuyez sur Alt+F11 pour changer de mode vidéo", L"Premi Alt+F11 per cambiare la modalità video", L"Alt+F11 drücken, um den Videomodus zu wechseln", L"Alt+F11 で画面モードを切り替え", L"按 Alt+F11 切換畫面模式", L"Alt+F11로 화면 모드 변경" },
	{ L"Pulsa Alt+F12 para ver las opciones gráficas", L"Press Alt+F12 for the graphics options", L"Pressione Alt+F12 para ver as opções gráficas", L"Appuyez sur Alt+F12 pour les options graphiques", L"Premi Alt+F12 per le opzioni grafiche", L"Alt+F12 drücken für die Grafikoptionen", L"Alt+F12 でグラフィック設定", L"按 Alt+F12 開啟圖像選項", L"Alt+F12로 그래픽 옵션 열기" },
	{ L"Mantén START %d segundos para abrir el menú", L"Hold START for %d seconds to open the menu", L"Segure START por %d segundos para abrir o menu", L"Maintenez START %d secondes pour ouvrir le menu", L"Tieni premuto START per %d secondi per aprire il menu", L"START %d Sekunden halten, um das Menü zu öffnen", L"START を %d 秒長押しでメニュー", L"按住 START %d 秒開啟選單", L"START를 %d초 동안 누르면 메뉴 열기" },
	{ L"Creado por user C.", L"Created by user C.", L"Criado por user C.", L"Créé par user C.", L"Creato da user C.", L"Erstellt von user C.", L"制作：user C.", L"製作：user C.", L"제작: user C." } };
static const wchar_t* const kSfConsejoUno[SF_LENGUAS] = { L"Mantén START 1 segundo para abrir el menú", L"Hold START for 1 second to open the menu", L"Segure START por 1 segundo para abrir o menu", L"Maintenez START 1 seconde pour ouvrir le menu", L"Tieni premuto START per 1 secondo per aprire il menu", L"START 1 Sekunde halten, um das Menü zu öffnen", L"START を 1 秒長押しでメニュー", L"按住 START 1 秒開啟選單", L"START를 1초 동안 누르면 메뉴 열기" };		// sin red: un segundo
static void SfConsejoDraw()
{
	const Sf2hdConsejo* c = Sf2hdConsejoGet(); if (!c || Sf2hdPausaGetUi()->modo) return;
	static int entreno = -1; if (entreno < 0) entreno = GetEnvironmentVariableA("SF2HD_TRAINING", NULL, 0) ? 1 : 0; if (entreno) return;		// el entrenamiento ya tiene su leyenda abajo
	float a = min(1.0f, c->t / 0.5f); if (c->fin > 0) a = min(a, 1.0f - c->fin); if (a <= 0) return; a *= a * (3 - 2 * a);
	RECT box; GetClientRect(hVidWnd, &box); const int W = box.right - box.left, H = box.bottom - box.top; if (W <= 0 || H <= 0) return;
	if (sfCo.h != H) {
		RELEASE(sfCo.f) if (!sfLoad.fontsAdded) { sfLoad.fontsAdded = true; AddFontResourceExA("sf2hd/lanzador/fuentes/BarlowCondensed-SemiBold.ttf", FR_PRIVATE, 0); AddFontResourceExA("sf2hd/lanzador/fuentes/BarlowCondensed-ExtraBoldItalic.ttf", FR_PRIVATE, 0); }
		int px = MulDiv(42, H, 1080); if (px < 14) px = 14; D3DXCreateFontW(pD3DDevice, px, 0, FW_SEMIBOLD, 1, FALSE, DEFAULT_CHARSET, OUT_TT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, SfFuente(L"Barlow Condensed SemiBold"), &sfCo.f); sfCo.h = H;
	}
	if (!sfCo.f || (!sfCo.st && FAILED(pD3DDevice->CreateStateBlock(D3DSBT_ALL, &sfCo.st)))) { sfCo.st = NULL; return; }
	wchar_t s[160]; const wchar_t* t = kSfConsejo[c->cual][SfIdioma()]; if (c->cual == 2) _snwprintf(s, 159, kNetGame ? t : kSfConsejoUno[SfIdioma()], 2); else _snwprintf(s, 159, c->cual == 3 ? L"%s  \x00b7  YouTube @sonidodescriptivo4560" : L"%s", t); s[159] = 0;
	sfCo.st->Capture(); pD3DDevice->SetPixelShader(NULL); pD3DDevice->SetVertexShader(NULL); pD3DDevice->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE); pD3DDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
	const float u = H / 1080.0f, y0 = H - 68 * u, y1 = H - 12 * u, d = max(1.0f, 2 * u); static const float o[5][2] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 }, { 1.2f, 1.6f } };
	for (int i = 0; i < 5; ++i) SfVsText(sfCo.f, s, o[i][0] * d, y0 + o[i][1] * d, W + o[i][0] * d, y1 + o[i][1] * d, DT_CENTER | DT_VCENTER, SfVsCol(a * 0.42f, 6, 8, 14));		// sombra suave: se lee sobre cualquier piso
	SfVsText(sfCo.f, s, 0, y0, float(W), y1, DT_CENTER | DT_VCENTER, VS_HUESO(a * 0.88f));
	sfCo.st->Apply();
}
