// ---- SF2HD: idiomas de los textos propios que se ven en pantalla (es en pt fr it de ja zh-tw ko). SOLO PRESENTACION: no toca la emulacion (en
// GGPO cada jugador puede ver su idioma). Se lee una vez: sf2hd\lanzador\lanzador.ini, [lanzador] idioma=auto|es|en|pt|fr|it|de|ja|zh-tw|ko
// (lo escribe SF2HD.exe). Falta, auto u otro valor = idioma de Windows; si no es uno de los nueve, ingles. El registro sf2hd.log
// sigue en espanol. Incluir despues de <windows.h>. Este archivo es UTF-8 con BOM.
#ifndef SF2HD_IDIOMA_H
#define SF2HD_IDIOMA_H
#include <wchar.h>
enum SfLengua { SF_ES, SF_EN, SF_PT, SF_FR, SF_IT, SF_DE, SF_JA, SF_ZH, SF_KO, SF_LENGUAS };
enum SfTxt { SFT_CARGA_INICIO, SFT_CARGA_LUZ, SFT_CARGA_CATALOGO, SFT_CARGA_PANTALLAS, SFT_CARGA_TEXTURAS, SFT_CARGA_LISTO, SFT_VENTANA_CARGANDO, SFT_ETIQUETA_VERSUS, SFT_ETIQUETA_DEBUG, SFT_MENU_TITULO, SFT_MENU_PERSONAJES, SFT_MENU_FONDOS, SFT_MENU_LUZ, SFT_MENU_ORIGINALES, SFT_MENU_ALTA, SFT_MENU_MEDIA, SFT_MENU_APAGADA, SFT_MENU_FALTA_FONDOS, SFT_MENU_SIN_LUZ, SFT_MENU_TECLAS, SFT_VS_ELIGE, SFT_VS_ALEATORIO, SFT_VS_REINICIAR, SFT_VS_VOLVER, SFT_VS_AYUDA, SFT_VS_PREGUNTA_REINICIO, SFT_VS_PREGUNTA_SALIR, SFT_VS_AVISO_REINICIO, SFT_VS_AVISO_SALIR, SFT_VS_NO, SFT_VS_SI, SFT_VS_J1, SFT_VS_J2, SFT_AVISO_PAUSA, SFT_AVISO_VELOCIDAD, SFT_AVISO_DX9ALT, SFT_AVISO_HD_ON, SFT_AVISO_HD_OFF, SFT_VISTA_ORIGINAL, SFT_ETIQUETA_BONUS, SFT_BONUS_AUTO, SFT_BONUS_BARRILES, SFT_BONUS_TAMBORES, SFT_TR_SALIR, SFT_TR_SALIR_VER, SFT_TR_OTRA, SFT_PA_TITULO, SFT_PA_TITULO_RED, SFT_PA_SIGUE, SFT_PA_CONTINUAR, SFT_PA_PANTALLA, SFT_PA_VELOCIDAD, SFT_PA_NORMAL, SFT_PA_CONTROLES, SFT_PA_SALIR_MENU, SFT_PA_SALIR_JUEGO, SFT_PA_PREG_MENU, SFT_PA_PREG_JUEGO, SFT_PA_AVISO, SFT_PA_AVISO_RED, SFT_PA_PULSA, SFT_PA_ELEGIR, SFT_PA_ACEPTAR, SFT_PA_CAMBIAR, SFT_PA_VOLVER, SFT_PA_CERRAR, SFT_PA_CANCELAR, SFT_PA_PIE_MANDO, SFT_PA_J1, SFT_PA_J2, SFT_PA_NADA, SFT_PA_MANDO, SFT_PA_PALANCA, SFT_PA_CRUCETA, SFT_PA_EJE, SFT_PA_BOTON, SFT_PA_TECLA, SFT_PA_NUM, SFT_PA_ACCION, SFT_PA_ACCION_1, SFT_PA_ACCION_2, SFT_PA_ACCION_3, SFT_PA_ACCION_4, SFT_PA_ACCION_5, SFT_PA_ACCION_6, SFT_PA_ACCION_7, SFT_PA_ACCION_8, SFT_PA_ACCION_9, SFT_PA_ACCION_10, SFT_PA_ACCION_11, SFT_PA_TECLAS, SFT_PA_TECLAS_1, SFT_PA_TECLAS_2, SFT_PA_TECLAS_3, SFT_PA_TECLAS_4, SFT_PA_TECLAS_5, SFT_PA_TECLAS_6, SFT_PA_TECLAS_7, SFT_PA_TECLAS_8, SFT_PA_TECLAS_9, SFT_PA_TECLAS_10, SFT_PA_TECLAS_11, SFT_PA_TECLAS_12, SFT_PA_TECLAS_13, SFT_PA_TECLAS_14, SFT_PA_TECLAS_15, SFT_PA_TECLAS_16, SFT_PA_TECLAS_17, SFT_PA_TECLAS_18, SFT_PA_TECLAS_19, SFT_PA_TECLAS_20, SFT_PA_TECLAS_21, SFT_PA_TECLAS_22, SFT_PA_TECLAS_23, SFT_PA_TECLAS_24, SFT_N };

// sf2hd\lanzador\lanzador.ini junto al ejecutable, seccion [lanzador].
inline void SfAjuste(const wchar_t* clave, const wchar_t* falta, wchar_t* v, int n)
{
	wchar_t p[MAX_PATH] = L""; GetModuleFileNameW(NULL, p, MAX_PATH);
	wchar_t* barra = wcsrchr(p, L'\\'); if (barra) barra[1] = 0;
	wchar_t ini[MAX_PATH + 64]; _snwprintf(ini, MAX_PATH + 63, L"%ssf2hd\\lanzador\\lanzador.ini", p); ini[MAX_PATH + 63] = 0;
	GetPrivateProfileStringW(L"lanzador", clave, falta, v, n, ini);
}

// Registro de diagnostico sf2hd.log: solo con debug=1 en lanzador.ini o con la variable SF2HD_DEBUG_LOG=1 (pruebas). Se lee una vez
// (estatica local: segura entre el hilo del emulador y el de carga). Sin ello el archivo ni se crea ni se toca.
inline bool SfLeerRegistro()
{
	char e[4] = ""; if (GetEnvironmentVariableA("SF2HD_DEBUG_LOG", e, 4) == 1 && e[0] == '1') return true;
	wchar_t v[8] = L""; SfAjuste(L"debug", L"0", v, 8); return wcscmp(v, L"1") == 0;
}
inline bool SfRegistroActivo() { static const bool activo = SfLeerRegistro(); return activo; }

inline int SfLeerIdioma()
{
	wchar_t v[16] = L""; SfAjuste(L"idioma", L"auto", v, 16);
	static const wchar_t* codigo[SF_LENGUAS] = { L"es", L"en", L"pt", L"fr", L"it", L"de", L"ja", L"zh-tw", L"ko" };
	for (int i = 0; i < SF_LENGUAS; ++i) if (_wcsicmp(v, codigo[i]) == 0) return i;
	switch (PRIMARYLANGID(GetUserDefaultUILanguage())) {
		case LANG_SPANISH: return SF_ES; case LANG_PORTUGUESE: return SF_PT; case LANG_FRENCH: return SF_FR;
		case LANG_ITALIAN: return SF_IT; case LANG_GERMAN: return SF_DE; case LANG_JAPANESE: return SF_JA; case LANG_KOREAN: return SF_KO;
		case LANG_CHINESE: { const LANGID l = GetUserDefaultUILanguage(); if (l == 0x0404 || l == 0x0C04 || l == 0x1404 || l == 0x7C04) return SF_ZH; break; }		// solo tradicional
	}
	return SF_EN;
}
inline int SfIdioma() { static const int lengua = SfLeerIdioma(); return lengua; }

inline const wchar_t* SfT(SfTxt id)
{
	static const wchar_t* const tabla[SFT_N][SF_LENGUAS] = {		// es, en, pt, fr, it, de, ja, zh-tw, ko
		{ L"Iniciando el emulador", L"Starting the emulator", L"Iniciando o emulador", L"Démarrage de l’émulateur", L"Avvio dell’emulatore", L"Emulator wird gestartet", L"エミュレーターを起動中", L"正在啟動模擬器", L"에뮬레이터 시작 중" },
		{ L"Preparando la iluminación", L"Preparing the lighting", L"Preparando a iluminação", L"Préparation de l’éclairage", L"Preparazione delle luci", L"Beleuchtung vorbereiten", L"ライティングを準備中", L"正在準備光影效果", L"조명 준비 중" },
		{ L"Leyendo el catálogo de arte HD", L"Reading the HD art catalog", L"Lendo o catálogo de arte HD", L"Lecture du catalogue HD", L"Lettura del catalogo HD", L"HD-Grafikkatalog lesen", L"HDアート一覧を読み込み中", L"正在讀取 HD 素材目錄", L"HD 아트 목록 읽는 중" },
		{ L"Registrando el arte de las pantallas", L"Registering the screen art", L"Registrando a arte das telas", L"Préparation des écrans HD", L"Registrazione delle schermate", L"Bildschirmgrafiken erfassen", L"画面アートを登録中", L"正在登錄畫面素材", L"화면 아트 등록 중" },
		{ L"Cargando sombreadores y texturas de luz", L"Loading shaders and light textures", L"Carregando shaders e texturas de luz", L"Chargement des shaders et des lumières", L"Caricamento di shader e luci", L"Shader und Lichttexturen laden", L"シェーダーと光テクスチャを読み込み中", L"正在載入著色器與光影材質", L"셰이더와 조명 텍스처 불러오는 중" },
		{ L"Listo", L"Ready", L"Pronto", L"Prêt", L"Pronto", L"Fertig", L"完了", L"就緒", L"준비 완료" },
		{ L"SF2HD: cargando arte HD...", L"SF2HD: loading HD art...", L"SF2HD: carregando arte HD...", L"SF2HD : chargement HD...", L"SF2HD: caricamento HD...", L"SF2HD: HD-Grafik wird geladen...", L"SF2HD: HDアートを読み込み中...", L"SF2HD: 正在載入 HD 素材...", L"SF2HD: HD 아트 불러오는 중..." },
		{ L"VERSUS LOCAL", L"LOCAL VERSUS", L"VERSUS LOCAL", L"VERSUS LOCAL", L"VERSUS LOCALE", L"LOKALES VERSUS", L"ローカル対戦", L"本機對戰", L"로컬 대전" },
		{ L"MODO DEBUG  ·  ESCENARIO FORZADO: %s", L"DEBUG MODE  ·  FORCED STAGE: %s", L"MODO DEBUG  ·  CENÁRIO FORÇADO: %s", L"MODE DEBUG  ·  DÉCOR FORCÉ : %s", L"MODALITÀ DEBUG  ·  SCENARIO FORZATO: %s", L"DEBUG-MODUS  ·  FESTE STAGE: %s", L"デバッグモード  ·  ステージ固定: %s", L"除錯模式  ·  指定場地：%s", L"디버그 모드  ·  고정 스테이지: %s" },
		{ L"OPCIONES HD", L"HD OPTIONS", L"OPÇÕES HD", L"OPTIONS HD", L"OPZIONI HD", L"HD-OPTIONEN", L"HDオプション", L"HD 選項", L"HD 옵션" },
		{ L"Personajes", L"Characters", L"Personagens", L"Personnages", L"Personaggi", L"Figuren", L"キャラクター", L"角色", L"캐릭터" },
		{ L"Fondos", L"Stages", L"Cenários", L"Décors", L"Fondali", L"Hintergründe", L"背景", L"場地", L"스테이지" },
		{ L"Modo", L"Mode", L"Modo", L"Mode", L"Modalità", L"Modus", L"モード", L"模式", L"모드" },
		{ L"ORIGINALES", L"ORIGINAL", L"ORIGINAIS", L"ORIGINAUX", L"ORIGINALI", L"ORIGINAL", L"オリジナル", L"原版", L"오리지널" },
		{ L"ALTA", L"HIGH", L"ALTA", L"ÉLEVÉ", L"ALTA", L"HOCH", L"高", L"高", L"높음" },
		{ L"MEDIA", L"MEDIUM", L"MÉDIA", L"MOYEN", L"MEDIA", L"MITTEL", L"中", L"中", L"중간" },
		{ L"APAGADA", L"OFF", L"DESLIGADA", L"DÉSACTIVÉ", L"SPENTA", L"AUS", L"オフ", L"關閉", L"끔" },
		{ L"El modo 3D necesita fondos HD", L"3D mode requires HD stages", L"O modo 3D precisa de cenários HD", L"Le mode 3D nécessite les décors HD", L"La modalità 3D richiede i fondali HD", L"Der 3D-Modus braucht HD-Hintergründe", L"3DモードにはHD背景が必要です", L"3D 模式需要 HD 場地", L"3D 모드에는 HD 스테이지가 필요합니다" },
		{ L"El modo 3D necesita la salida DirectX9 Alt", L"3D mode requires DirectX9 Alt output", L"O modo 3D precisa da saída DirectX9 Alt", L"Le mode 3D nécessite la sortie DirectX9 Alt", L"La modalità 3D richiede l’uscita DirectX9 Alt", L"Der 3D-Modus erfordert die Ausgabe DirectX9 Alt", L"3DモードにはDirectX9 Alt出力が必要です", L"3D 模式需要 DirectX9 Alt 輸出", L"3D 모드에는 DirectX9 Alt 출력이 필요합니다" },
		{ L"↑↓ elegir    ←→ / Intro cambiar    Esc o Alt+F12 cerrar", L"↑↓ select    ←→ / Enter change    Esc or Alt+F12 close", L"↑↓ escolher    ←→ / Enter mudar    Esc ou Alt+F12 fechar", L"↑↓ choisir    ←→ / Entrée modifier    Échap ou Alt+F12 fermer", L"↑↓ scegliere    ←→ / Invio cambiare    Esc o Alt+F12 chiudere", L"↑↓ wählen    ←→ / Enter ändern    Esc / Alt+F12 schließen", L"↑↓ 選択    ←→ / Enter 変更    Esc / Alt+F12 閉じる", L"↑↓ 選擇    ←→ / Enter 變更    Esc / Alt+F12 關閉", L"↑↓ 선택    ←→ / Enter 변경    Esc / Alt+F12 닫기" },
		{ L"ELIGE ESCENARIO", L"CHOOSE A STAGE", L"ESCOLHA O CENÁRIO", L"CHOISISSEZ LE DÉCOR", L"SCEGLI LO SCENARIO", L"STAGE WÄHLEN", L"ステージセレクト", L"選擇場地", L"스테이지 선택" },
		{ L"ALEATORIO", L"RANDOM", L"ALEATÓRIO", L"ALÉATOIRE", L"CASUALE", L"ZUFALL", L"ランダム", L"隨機", L"랜덤" },
		{ L"REINICIAR CONTADOR", L"RESET SCORE", L"ZERAR PLACAR", L"REMETTRE À ZÉRO", L"AZZERA PUNTEGGIO", L"ZÄHLER ZURÜCKSETZEN", L"スコアをリセット", L"重設勝場數", L"승수 초기화" },
		{ L"VOLVER AL MENÚ", L"BACK TO MENU", L"VOLTAR AO MENU", L"RETOUR AU MENU", L"TORNA AL MENU", L"ZUM MENÜ", L"メニューに戻る", L"返回選單", L"메뉴로 돌아가기" },
		{ L"Elige cualquiera de los dos jugadores: direcciones para moverse, cualquier botón para aceptar", L"Either player can choose: directions to move, any button to confirm", L"Qualquer jogador escolhe: direcionais para mover, qualquer botão para confirmar", L"L’un ou l’autre choisit : directions pour se déplacer, un bouton pour valider", L"Sceglie uno dei due: direzioni per muoversi, un tasto qualsiasi per confermare", L"Beide können wählen: Richtungen zum Bewegen, beliebige Taste zum Bestätigen", L"どちらのプレイヤーでもOK：方向キーで移動、ボタンで決定", L"任一玩家皆可選擇：方向鍵移動，任意按鈕確認", L"두 플레이어 모두 선택 가능: 방향키로 이동, 아무 버튼으로 확인" },
		{ L"¿REINICIAR EL CONTADOR?", L"RESET THE SCORE?", L"ZERAR O PLACAR?", L"REMETTRE LE SCORE À ZÉRO ?", L"AZZERARE IL PUNTEGGIO?", L"ZÄHLER ZURÜCKSETZEN?", L"スコアをリセットしますか？", L"要重設勝場數嗎？", L"승수를 초기화할까요?" },
		{ L"¿VOLVER AL MENÚ?", L"BACK TO THE MENU?", L"VOLTAR AO MENU?", L"RETOURNER AU MENU ?", L"TORNARE AL MENU?", L"ZURÜCK ZUM MENÜ?", L"メニューに戻りますか？", L"要返回選單嗎？", L"메뉴로 돌아갈까요?" },
		{ L"Ahora va %d – %d. Volverá a 0 – 0.", L"It is %d – %d now. It will go back to 0 – 0.", L"Agora está %d – %d. Voltará para 0 – 0.", L"Score actuel : %d – %d. Il reviendra à 0 – 0.", L"Ora è %d – %d. Tornerà a 0 – 0.", L"Stand %d – %d. Er wird auf 0 – 0 gesetzt.", L"現在 %d – %d。0 – 0 に戻ります。", L"目前 %d – %d，將歸零為 0 – 0。", L"현재 %d – %d입니다. 0 – 0으로 초기화됩니다." },
		{ L"El contador (%d – %d) se pierde al salir.", L"The score (%d – %d) will be lost.", L"O placar (%d – %d) será perdido ao sair.", L"Le score (%d – %d) sera perdu en quittant.", L"Il punteggio (%d – %d) andrà perso.", L"Der Stand (%d – %d) geht dabei verloren.", L"戻るとスコア（%d – %d）は消えます。", L"離開後，勝場數（%d – %d）將會清除。", L"나가면 승수(%d – %d)가 사라집니다." },
		{ L"NO", L"NO", L"NÃO", L"NON", L"NO", L"NEIN", L"いいえ", L"否", L"아니요" },
		{ L"SÍ", L"YES", L"SIM", L"OUI", L"SÌ", L"JA", L"はい", L"是", L"예" },
		{ L"J1", L"P1", L"J1", L"J1", L"G1", L"P1", L"1P", L"1P", L"1P" },
		{ L"J2", L"P2", L"J2", L"J2", L"G2", L"P2", L"2P", L"2P", L"2P" },
		{ L"DEBUG: PAUSA  F6 paso  F4 sigue", L"DEBUG: PAUSE  F6 step  F4 go", L"DEBUG: PAUSA  F6 passo  F4 ir", L"DEBUG : PAUSE  F6 image  F4 ok", L"DEBUG: PAUSA  F6 passo  F4 via", L"DEBUG: PAUSE F6 Bild F4 weiter", L"デバッグ停止 F6コマ送り F4再開", L"除錯暫停  F6 單步  F4 繼續", L"디버그 정지 F6 프레임 F4 계속" },
		{ L"DEBUG: velocidad %d %%", L"DEBUG: speed %d%%", L"DEBUG: velocidade %d%%", L"DEBUG : vitesse %d %%", L"DEBUG: velocità %d%%", L"DEBUG: Tempo %d %%", L"デバッグ：速度 %d%%", L"除錯：速度 %d%%", L"디버그: 속도 %d%%" },
		{ L"HD: usa Video > DirectX9 Alt", L"HD: use Video > DirectX9 Alt", L"HD: use Video > DirectX9 Alt", L"HD : Video > DirectX9 Alt", L"HD: usa Video > DirectX9 Alt", L"HD: Video > DirectX9 Alt wählen", L"HD表示はVideo > DirectX9 Alt", L"HD：請用 Video > DirectX9 Alt", L"HD: Video > DirectX9 Alt 선택" },
		{ L"SF2HD: HD activado", L"SF2HD: HD ON", L"SF2HD: HD ligado", L"SF2HD : HD activé", L"SF2HD: HD attivo", L"SF2HD: HD an", L"SF2HD: HD オン", L"SF2HD: HD 開啟", L"SF2HD: HD 켜짐" },
		{ L"SF2HD: HD apagado (original)", L"SF2HD: HD OFF (original)", L"SF2HD: HD desligado (original)", L"SF2HD : HD coupé (original)", L"SF2HD: HD spento (originale)", L"SF2HD: HD aus (Original)", L"SF2HD: HD オフ（オリジナル）", L"SF2HD: HD 關閉（原版）", L"SF2HD: HD 꺼짐(오리지널)" },
		{ L"ORIGINAL", L"ORIGINAL", L"ORIGINAL", L"ORIGINAL", L"ORIGINALE", L"ORIGINAL", L"ORIGINAL", L"ORIGINAL", L"ORIGINAL" },
		{ L"MODO DEBUG  ·  BONUS: %s", L"DEBUG MODE  ·  BONUS STAGE: %s", L"MODO DEBUG  ·  BÔNUS: %s", L"MODE DEBUG  ·  BONUS : %s", L"MODALITÀ DEBUG  ·  BONUS: %s", L"DEBUG-MODUS  ·  BONUS: %s", L"デバッグモード  ·  ボーナスステージ: %s", L"除錯模式  ·  獎勵關卡：%s", L"디버그 모드  ·  보너스 스테이지: %s" },
		{ L"AUTO", L"CAR", L"CARRO", L"VOITURE", L"AUTO", L"AUTO", L"車", L"拆車", L"자동차" },
		{ L"BARRILES", L"BARRELS", L"BARRIS", L"TONNEAUX", L"BARILI", L"FÄSSER", L"樽", L"擊破木桶", L"나무통" },
		{ L"TAMBORES", L"DRUMS", L"TAMBORES", L"BIDONS", L"FUSTI", L"ÖLFÄSSER", L"ドラム缶", L"燃燒油桶", L"드럼통" },
		{ L"SALIR: ESC dos veces, o EXIT en el menú", L"EXIT: ESC twice, or EXIT in the menu", L"SAIR: ESC duas vezes, ou EXIT no menu", L"QUITTER : ESC deux fois, ou EXIT dans le menu", L"ESCI: ESC due volte, o EXIT nel menu", L"BEENDEN: 2× ESC oder EXIT im Menü", L"終了：ESCを2回、またはメニューのEXIT", L"離開：按兩次 ESC，或選單中的 EXIT", L"종료: ESC 두 번 또는 메뉴의 EXIT" },
		{ L"SALIR: ESC, o mantén COIN 1 s", L"EXIT: ESC, or hold COIN 1 s", L"SAIR: ESC, ou segure COIN 1 s", L"QUITTER : ESC, ou maintenir COIN 1 s", L"ESCI: ESC, o tieni premuto COIN 1 s", L"BEENDEN: ESC oder COIN 1 s halten", L"終了：ESC、またはCOINを1秒長押し", L"離開：按 ESC，或長按 COIN 1 秒", L"종료: ESC 또는 COIN 1초 길게" },
		{ L"Pulsa ESC otra vez para salir al menú", L"Press ESC again to exit to the menu", L"Pressione ESC de novo para sair ao menu", L"Appuyez encore sur ESC pour revenir au menu", L"Premi di nuovo ESC per uscire al menu", L"ESC noch einmal drücken: zurück zum Menü", L"もう一度ESCを押すとメニューに戻ります", L"再按一次 ESC 即可返回選單", L"ESC를 한 번 더 누르면 메뉴로 돌아갑니다" },
		{ L"PAUSA", L"PAUSE", L"PAUSA", L"PAUSE", L"PAUSA", L"PAUSE", L"ポーズ", L"暫停", L"일시 정지" },
		{ L"MENÚ", L"MENU", L"MENU", L"MENU", L"MENU", L"MENÜ", L"メニュー", L"選單", L"메뉴" },
		{ L"En línea: la pelea no se detiene", L"Online: the fight keeps going", L"Online: a luta não para", L"En ligne : le combat continue", L"Online: l’incontro non si ferma", L"Online: Der Kampf läuft weiter", L"オンライン：試合は止まりません", L"連線中：對戰不會暫停", L"온라인: 대전은 멈추지 않습니다" },
		{ L"CONTINUAR", L"RESUME", L"CONTINUAR", L"REPRENDRE", L"RIPRENDI", L"WEITER", L"ゲームに戻る", L"繼續遊戲", L"계속하기" },
		{ L"PANTALLA", L"SCREEN", L"TELA", L"ÉCRAN", L"SCHERMO", L"BILD", L"画面", L"畫面", L"화면" },
		{ L"VELOCIDAD", L"SPEED", L"VELOCIDADE", L"VITESSE", L"VELOCITÀ", L"TEMPO", L"スピード", L"速度", L"속도" },
		{ L"NORMAL", L"NORMAL", L"NORMAL", L"NORMALE", L"NORMALE", L"NORMAL", L"ふつう", L"普通", L"보통" },
		{ L"CONTROLES", L"CONTROLS", L"CONTROLES", L"COMMANDES", L"COMANDI", L"STEUERUNG", L"操作設定", L"操作設定", L"조작 설정" },
		{ L"SALIR AL MENÚ PRINCIPAL", L"EXIT TO MAIN MENU", L"SAIR PARA O MENU PRINCIPAL", L"RETOUR AU MENU PRINCIPAL", L"ESCI AL MENU PRINCIPALE", L"ZUM HAUPTMENÜ", L"メインメニューに戻る", L"返回主選單", L"메인 메뉴로 나가기" },
		{ L"SALIR DEL JUEGO", L"QUIT GAME", L"SAIR DO JOGO", L"QUITTER LE JEU", L"ESCI DAL GIOCO", L"SPIEL BEENDEN", L"ゲームを終了", L"離開遊戲", L"게임 종료" },
		{ L"¿SALIR AL MENÚ PRINCIPAL?", L"EXIT TO THE MAIN MENU?", L"SAIR PARA O MENU PRINCIPAL?", L"REVENIR AU MENU PRINCIPAL ?", L"USCIRE AL MENU PRINCIPALE?", L"ZUM HAUPTMENÜ?", L"メインメニューに戻りますか？", L"要返回主選單嗎？", L"메인 메뉴로 나갈까요?" },
		{ L"¿SALIR DEL JUEGO?", L"QUIT THE GAME?", L"SAIR DO JOGO?", L"QUITTER LE JEU ?", L"USCIRE DAL GIOCO?", L"SPIEL BEENDEN?", L"ゲームを終了しますか？", L"要離開遊戲嗎？", L"게임을 종료할까요?" },
		{ L"La partida en curso se pierde.", L"The current game will be lost.", L"A partida atual será perdida.", L"La partie en cours sera perdue.", L"La partita in corso andrà persa.", L"Das laufende Spiel geht verloren.", L"現在のゲームは失われます。", L"目前的遊戲進度將會遺失。", L"진행 중인 게임은 사라집니다." },
		{ L"Estás en línea: salir es abandonar la partida.", L"You are online: quitting forfeits the match.", L"Você está online: sair é abandonar a partida.", L"Vous êtes en ligne : quitter, c’est abandonner le match.", L"Sei online: uscire significa abbandonare la partita.", L"Du spielst online: Beenden heißt, das Match aufzugeben.", L"オンライン対戦中：終了すると試合放棄になります。", L"正在連線對戰：離開等於放棄比賽。", L"온라인 대전 중: 나가면 경기를 포기하게 됩니다." },
		{ L"PULSA LA TECLA NUEVA", L"PRESS THE NEW KEY", L"APERTE A NOVA TECLA", L"APPUYEZ SUR LA TOUCHE", L"PREMI IL NUOVO TASTO", L"NEUE TASTE DRÜCKEN", L"新しいキーを押す", L"請按下新按鍵", L"새 키를 누르세요" },
		{ L"elegir", L"select", L"escolher", L"choisir", L"scegli", L"wählen", L"選択", L"選擇", L"선택" },
		{ L"aceptar", L"confirm", L"confirmar", L"valider", L"conferma", L"bestätigen", L"決定", L"確認", L"확인" },
		{ L"cambiar", L"change", L"mudar", L"modifier", L"cambia", L"ändern", L"変更", L"變更", L"변경" },
		{ L"volver", L"back", L"voltar", L"retour", L"indietro", L"zurück", L"戻る", L"返回", L"뒤로" },
		{ L"cerrar", L"close", L"fechar", L"fermer", L"chiudi", L"schließen", L"閉じる", L"關閉", L"닫기" },
		{ L"cancelar", L"cancel", L"cancelar", L"annuler", L"annulla", L"abbrechen", L"キャンセル", L"取消", L"취소" },
		{ L"Mando: puño débil acepta · patada débil vuelve · Start cierra", L"Controller: light punch confirms · light kick goes back · Start closes", L"Controle: soco fraco confirma · chute fraco volta · Start fecha", L"Manette : poing faible valide · pied faible revient · Start ferme", L"Controller: pugno leggero conferma · calcio leggero indietro · Start chiude", L"Controller: leichter Schlag bestätigt · leichter Tritt zurück · Start schließt", L"コントローラー：弱パンチで決定・弱キックで戻る・スタートで閉じる", L"搖桿：輕拳確認 · 輕腳返回 · 開始鍵關閉", L"컨트롤러: 약펀치 확인 · 약킥 뒤로 · 스타트 닫기" },
		{ L"JUGADOR 1", L"PLAYER 1", L"JOGADOR 1", L"JOUEUR 1", L"GIOCATORE 1", L"SPIELER 1", L"プレイヤー1", L"玩家 1", L"플레이어 1" },
		{ L"JUGADOR 2", L"PLAYER 2", L"JOGADOR 2", L"JOUEUR 2", L"GIOCATORE 2", L"SPIELER 2", L"プレイヤー2", L"玩家 2", L"플레이어 2" },
		{ L"sin asignar", L"not set", L"sem definir", L"non définie", L"non assegnato", L"nicht belegt", L"未設定", L"未設定", L"미지정" },
		{ L"Mando %s", L"Controller %s", L"Controle %s", L"Manette %s", L"Controller %s", L"Controller %s", L"コントローラー%s", L"搖桿 %s", L"컨트롤러 %s" },
		{ L"Palanca %s", L"Stick %s", L"Analógico %s", L"Stick %s", L"Levetta %s", L"Stick %s", L"スティック%s", L"類比 %s", L"스틱 %s" },
		{ L"Cruceta %s", L"D-pad %s", L"Direcional %s", L"Croix %s", L"Croce %s", L"Steuerkreuz %s", L"十字キー%s", L"十字鍵 %s", L"십자키 %s" },
		{ L"Eje %s", L"Axis %s", L"Eixo %s", L"Axe %s", L"Asse %s", L"Achse %s", L"軸%s", L"軸 %s", L"축 %s" },
		{ L"Botón %s", L"Button %s", L"Botão %s", L"Bouton %s", L"Pulsante %s", L"Knopf %s", L"ボタン%s", L"按鍵 %s", L"버튼 %s" },
		{ L"Tecla %s", L"Key %s", L"Tecla %s", L"Touche %s", L"Tasto %s", L"Taste %s", L"キー%s", L"鍵盤 %s", L"키 %s" },
		{ L"Num %s", L"Num %s", L"Num %s", L"Pavé %s", L"Num %s", L"Num %s", L"テンキー%s", L"數字鍵 %s", L"숫자패드 %s" },
		{ L"Arriba", L"Up", L"Cima", L"Haut", L"Su", L"Hoch", L"上", L"上", L"위" },
		{ L"Abajo", L"Down", L"Baixo", L"Bas", L"Giù", L"Runter", L"下", L"下", L"아래" },
		{ L"Izquierda", L"Left", L"Esquerda", L"Gauche", L"Sinistra", L"Links", L"左", L"左", L"왼쪽" },
		{ L"Derecha", L"Right", L"Direita", L"Droite", L"Destra", L"Rechts", L"右", L"右", L"오른쪽" },
		{ L"Puño débil", L"Light punch", L"Soco fraco", L"Poing faible", L"Pugno leggero", L"Leichter Schlag", L"弱パンチ", L"輕拳", L"약펀치" },
		{ L"Puño medio", L"Medium punch", L"Soco médio", L"Poing moyen", L"Pugno medio", L"Mittlerer Schlag", L"中パンチ", L"中拳", L"중펀치" },
		{ L"Puño fuerte", L"Heavy punch", L"Soco forte", L"Poing fort", L"Pugno forte", L"Harter Schlag", L"強パンチ", L"重拳", L"강펀치" },
		{ L"Patada débil", L"Light kick", L"Chute fraco", L"Pied faible", L"Calcio leggero", L"Leichter Tritt", L"弱キック", L"輕腳", L"약킥" },
		{ L"Patada media", L"Medium kick", L"Chute médio", L"Pied moyen", L"Calcio medio", L"Mittlerer Tritt", L"中キック", L"中腳", L"중킥" },
		{ L"Patada fuerte", L"Heavy kick", L"Chute forte", L"Pied fort", L"Calcio forte", L"Harter Tritt", L"強キック", L"重腳", L"강킥" },
		{ L"Start", L"Start", L"Start", L"Start", L"Start", L"Start", L"スタート", L"開始鍵", L"스타트" },
		{ L"Moneda", L"Coin", L"Ficha", L"Pièce", L"Gettone", L"Münze", L"コイン", L"投幣", L"코인" },
		{ L"Espacio", L"Space", L"Espaço", L"Espace", L"Spazio", L"Leertaste", L"スペース", L"空白鍵", L"스페이스바" },
		{ L"Enter", L"Enter", L"Enter", L"Entrée", L"Invio", L"Eingabe", L"Enter", L"Enter", L"Enter" },
		{ L"Tab", L"Tab", L"Tab", L"Tab", L"Tab", L"Tab", L"Tab", L"Tab", L"Tab" },
		{ L"Retroceso", L"Backspace", L"Backspace", L"Retour arr.", L"Backspace", L"Rücktaste", L"Backspace", L"Backspace", L"Backspace" },
		{ L"Esc", L"Esc", L"Esc", L"Échap", L"Esc", L"Esc", L"Esc", L"Esc", L"Esc" },
		{ L"Mayús izq.", L"Left Shift", L"Shift esq.", L"Maj gauche", L"Maiusc sin.", L"Umschalt links", L"左Shift", L"左 Shift", L"왼쪽 Shift" },
		{ L"Mayús der.", L"Right Shift", L"Shift dir.", L"Maj droite", L"Maiusc des.", L"Umschalt rechts", L"右Shift", L"右 Shift", L"오른쪽 Shift" },
		{ L"Ctrl izq.", L"Left Ctrl", L"Ctrl esq.", L"Ctrl gauche", L"Ctrl sin.", L"Strg links", L"左Ctrl", L"左 Ctrl", L"왼쪽 Ctrl" },
		{ L"Ctrl der.", L"Right Ctrl", L"Ctrl dir.", L"Ctrl droite", L"Ctrl des.", L"Strg rechts", L"右Ctrl", L"右 Ctrl", L"오른쪽 Ctrl" },
		{ L"Alt izq.", L"Left Alt", L"Alt esq.", L"Alt gauche", L"Alt sin.", L"Alt links", L"左Alt", L"左 Alt", L"왼쪽 Alt" },
		{ L"Alt Gr", L"Alt Gr", L"Alt Gr", L"Alt Gr", L"Alt Gr", L"Alt Gr", L"右Alt", L"右 Alt", L"오른쪽 Alt" },
		{ L"Bloq Mayús", L"Caps Lock", L"Caps Lock", L"Verr. maj", L"Bloc Maiusc", L"Feststelltaste", L"CapsLock", L"Caps Lock", L"Caps Lock" },
		{ L"Bloq Num", L"Num Lock", L"Num Lock", L"Verr. num", L"Bloc Num", L"Num-Taste", L"NumLock", L"Num Lock", L"Num Lock" },
		{ L"Bloq Despl", L"Scroll Lock", L"Scroll Lock", L"Arrêt défil.", L"Bloc Scorr", L"Rollen", L"ScrollLock", L"Scroll Lock", L"Scroll Lock" },
		{ L"Insert", L"Insert", L"Insert", L"Inser", L"Ins", L"Einfg", L"Insert", L"Insert", L"Insert" },
		{ L"Supr", L"Delete", L"Delete", L"Suppr", L"Canc", L"Entf", L"Delete", L"Delete", L"Delete" },
		{ L"Inicio", L"Home", L"Home", L"Début", L"Inizio", L"Pos 1", L"Home", L"Home", L"Home" },
		{ L"Fin", L"End", L"End", L"Fin", L"Fine", L"Ende", L"End", L"End", L"End" },
		{ L"Re Pág", L"Page Up", L"Page Up", L"Page préc.", L"Pag Su", L"Bild auf", L"PageUp", L"Page Up", L"Page Up" },
		{ L"Av Pág", L"Page Down", L"Page Down", L"Page suiv.", L"Pag Giù", L"Bild ab", L"PageDown", L"Page Down", L"Page Down" },
		{ L"Windows izq.", L"Left Windows", L"Windows esq.", L"Windows gauche", L"Windows sin.", L"Windows links", L"左Windows", L"左 Windows", L"왼쪽 Windows" },
		{ L"Windows der.", L"Right Windows", L"Windows dir.", L"Windows droite", L"Windows des.", L"Windows rechts", L"右Windows", L"右 Windows", L"오른쪽 Windows" },
		{ L"Menú", L"Menu", L"Menu", L"Menu", L"Menu", L"Menü", L"メニュー", L"選單鍵", L"메뉴 키" },
		{ L"Impr Pant", L"Print Screen", L"Print Screen", L"Impr. écran", L"Stamp", L"Druck", L"PrintScreen", L"Print Screen", L"Print Screen" },
		{ L"Pausa", L"Pause", L"Pause", L"Pause", L"Pausa", L"Pause", L"Pause", L"Pause", L"Pause" },
	};
	return tabla[id][SfIdioma()];
}

// Las fuentes del proyecto (Barlow Condensed) y Arial no tienen japones, chino ni coreano: en esos idiomas, la primera fuente del sistema que exista.
inline int CALLBACK SfHayFuente(const LOGFONTW*, const TEXTMETRICW*, DWORD, LPARAM hay) { *(int*)hay = 1; return 0; }
inline const wchar_t* SfFuenteAsia()
{
	static const wchar_t* const letras[3][4] = { { L"Yu Gothic UI", L"Meiryo UI", L"Meiryo", L"MS Gothic" }, { L"Microsoft JhengHei UI", L"Microsoft JhengHei", L"PMingLiU", L"Yu Gothic UI" }, { L"Malgun Gothic", L"Gulim", L"Dotum", L"Batang" } };
	const wchar_t* const* cara = letras[SfIdioma() == SF_KO ? 2 : SfIdioma() == SF_ZH ? 1 : 0];
	static int elegida = -1;
	if (elegida < 0) {
		elegida = 3; HDC dc = GetDC(NULL);
		for (int i = 0; dc && i < 4; ++i) { LOGFONTW f = {}; f.lfCharSet = DEFAULT_CHARSET; wcscpy_s(f.lfFaceName, cara[i]); int hay = 0;
			EnumFontFamiliesExW(dc, &f, SfHayFuente, (LPARAM)&hay, 0); if (hay) { elegida = i; break; } }
		if (dc) ReleaseDC(NULL, dc);
	}
	return cara[elegida];
}
inline const wchar_t* SfFuente(const wchar_t* latina) { return SfIdioma() == SF_JA || SfIdioma() == SF_ZH || SfIdioma() == SF_KO ? SfFuenteAsia() : latina; }
#endif
