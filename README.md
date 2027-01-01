# Street Fighter II' Champion Edition HD — Nintendo Switch (`sf2hd-nx`)

Port nativo para **Nintendo Switch (Horizon OS / Atmosphère)** do projeto **SF2HD (`v1.0.7`)** (*Street Fighter II' Champion Edition in HD*), desenvolvido por **Breno**.

> **Aviso Legal:** Este repositório contém **apenas código-fonte e scripts de compilação**. Nenhuma ROM de arcade (`sf2ce.zip`) ou asset gráfico/sonoro protegido por direitos autorais é distribuído aqui.

---

## Principais Recursos (`v1.0.7`)

- **Novo Placar HD + Contador de Combos (`v1.0.7`):** retratos dos lutadores, nomes estilizados, relógio, gemas de rounds, banners animados `ROUND / FINAL ROUND / FIGHT!` com brilho aditivo e placas de `X HIT COMBO` + `DAMAGE` em tempo real (batching OpenGL 4.5 em 1 draw call).
- **Velocidade da Luta (`100%` a `150%`):** 6 níveis de velocidade (estilo Hyper Fighting) para Modo Arcade e Versus Local sem alterar o tom do áudio nem o ritmo da música MP3.
- **Globo 3D + Seleção Colmeia Otimizada (`v1.0.7`):** anel de 4 VBOs streaming + batching de malhas de bustos/bandeiras (96→4 draw calls) e seleção aleatória `?` rápida (20 saltos/s).
- **Seleção de Cenário no Modo Treino (Ulgrot):** atualizada com os scripts `v1.0.7` + todos os 1.248 novos assets HD (incluindo `stage3d/` já empacotado no `romfs:/` para futuras atualizações OTA!).

- **Launcher Estilo PC + Carregamento Sob Demanda:** abre instantaneamente (< 1s) no menu com arte oficial, fontes `Barlow Condensed` e configuração completa antes de carregar a engine.
- **Pipeline OpenGL 4.5 em Hardware (`switch-mesa` / `EGL`):**
  - Compositor `1536×896` (4× HD) com VBO persistente mapeado, anel de 4 buffers e batching de draw calls.
  - **29 shaders GLSL 330 Core** (iluminação dinâmica dos 12 cenários + bônus do carro + partículas de impacto) pré-compilados na tela de carregamento com **cache binário no SD (`shader_cache/`)**.
  - Perfis gráficos livres: **Padrão Switch** (Luz `MÉDIA` 720p), **Máximo / Overclock** (1536×896 + Luz `ALTA` com reflexos planares no piso) e **Economia de Bateria** (HD sem luz dinâmica), além de **16:9 Widescreen**, **4:3 HD** e **Original Arcade 1992**.
- **Globo Terrestre 3D + Seleção Colmeia `v1.0.6` + Aleatório (`?`):**
  - Terra em 3D com cubemaps DXT1/DXT5, nuvens giratórias, bandeiras tremulando, rota animada e avião 3D com rastros de condensação.
  - Grade hexagonal (Colmeia) de 13 casas com bustos VERSUS em alta resolução e casa `?` (*Esquerda no Ken* ou *Direita no Bison*).
- **Modos de Jogo Completos:**
  - **Arcade Solo (1P / 2P Clássico)** com dificuldade da CPU de 1 a 8 e *Free Play*.
  - **Versus Local 2P** com seletor de cenário, placar e revanche instantânea.
  - **Modo Treino (Ulgrot)** com **Lua 5.1 embarcado** (hitboxes, frame data, gravação de ações e Combo Trials).
- **Trilha Sonora HD Remasterizada:** 29 faixas `.mp3` decodificadas via `dr_mp3` em 48 kHz estéreo com aceleração no round decisivo, alternável para o som arcade original (YM2151 + OKI MSM6295).
- **Controles Flexíveis:** layouts **Clássico Arcade**, **Moderno** e **Remapeamento Livre** de todos os 6 botões + macros 3P/3K; menu de pausa em jogo via **`L3 + R3`**.
- **Suporte Nativo a `romfs:/` + Atualizador OTA:**
  - Funciona tanto via `.nro` em `sdmc:/switch/sf2hd/` quanto empacotado em **`.NSP` / `.NSZ` nativo** com `romfs:/` (via `hacbrewpack` + `nicoboss/nsz`, sem limite de 2 GB e com overrides externos no SD).
  - Atualizador OTA em português integrado no menu (`libcurl` + `zlib`).

---

## Como Instalar (via `.nro`)

1. Copie `sf2hd.nro` para `sdmc:/switch/sf2hd/sf2hd.nro`.
2. Copie a pasta oficial `sf2hd/` da versão **SF2HD v1.0.6** para `sdmc:/switch/sf2hd/sf2hd/`.
3. Coloque a ROM `sf2ce.zip` (*World 920513*, CRC `s92e_23b.8f = 0AAA1A3A`) em `sdmc:/switch/sf2hd/roms/sf2ce.zip`.
4. Abra pelo Homebrew Menu (em modo **Title Override** — segurando `R` ao abrir um jogo — para ter acesso total à RAM do Switch).

> **Instalação via `.NSZ` nativo:** instale o pacote gerado por `scripts/package_nsz.py` via DBI / Sphaira / Tinfoil. Todos os assets são lidos diretamente de `romfs:/`, enquanto configurações, overrides e `shader_cache/` ficam em `sdmc:/switch/sf2hd/`.

---

## Como Compilar (devkitPro / devkitA64)

### Pré-requisitos
- **devkitPro** com `devkitA64`, `libnx`, `switch-sdl2`, `switch-mesa`, `switch-libdrm_nouveau`, `switch-curl`, `switch-zlib` e `switch-tools` (`elf2nro`, `elf2nso`, `nacptool`, `npdmtool`).
- **Python 3.10+** (e `Pillow` se for regenerar o ícone).

### Compilar `.nro`
```bash
python build_switch.py
```
Saída: `build_nx/switch/sf2hd/sf2hd.nro` e `build_nx/sf2hd.elf`.

### Empacotar `.NSZ` nativo com `romfs:/` (Opcional)
Requer `hacbrewpack`, `nsz` (`nicoboss/nsz`), `prod.keys`, assets oficiais da `v1.0.7` e sua própria ROM `sf2ce.zip`:
```bash
python scripts/package_nsz.py
```

---

## Créditos

- **Port Nintendo Switch:** [Breno](https://github.com/Breno-F76)
- **SF2HD (Projeto Base PC v1.0.6):** **Alex Cruz** (`youtube.com/@sonidodescriptivo4560`)
- **Modo Treino (Lua):** **Ulgrot**
- **Emulador Base:** **FinalBurn Neo** (`fightcade-fbneo`, licença não-comercial)
- **Jogo Original:** *Street Fighter II': Champion Edition* © **Capcom**
