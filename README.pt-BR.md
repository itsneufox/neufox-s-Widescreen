# neufox's Widescreen

[English](README.md) | Português (Brasil)

[![open.mp](https://img.shields.io/badge/open.mp-✔-green.svg)](https://www.open.mp/)
[![SA-MP](https://img.shields.io/badge/SA--MP-✔-green.svg)](https://www.sa-mp.mp/)
[![GTA SA](https://img.shields.io/badge/GTA_SA-1.0_US_%7C_EU-blue.svg)](#requisitos)
[![License](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Build](https://github.com/itsneufox/neufox-s-Widescreen/actions/workflows/build.yml/badge.svg)](https://github.com/itsneufox/neufox-s-Widescreen/actions/workflows/build.yml)

**Um widescreen fix bem feito para GTA San Andreas.** Qualquer formato de tela, um HUD que mantém
o formato, radar redondo, menus e mapa que cabem na tela, e nada quebrado no SA-MP: textdraws, chat
e tudo o que o servidor desenha ficam exatamente onde o servidor colocou.

Dá para mudar tudo dentro do jogo, com o jogo ainda visível atrás do menu enquanto você ajusta.

<table>
  <tr>
    <td><img src="docs/images/ws_off.jpg" alt="Grove Street no jogo original em 16:9: a imagem é cortada e ampliada, o HUD fica esticado e o radar vira uma oval achatada" width="420"></td>
    <td><img src="docs/images/ws_on.jpg" alt="O mesmo lugar com o neufox's Widescreen: mais da rua dos lados, HUD nas proporções originais e radar redondo" width="420"></td>
  </tr>
  <tr>
    <td align="center">Original</td>
    <td align="center">neufox's Widescreen</td>
  </tr>
</table>

## Por quê?

O GTA San Andreas foi feito para 4:3. Numa tela larga ele estica o HUD e todos os menus para os
lados, e corta o topo e a base da imagem 3D em vez de mostrar mais nas laterais.

Durante anos a resposta foi o Widescreen Fix do ThirteenAG. As versões mais novas dele empurram os
textdraws do SA-MP para a direita, quebrando as interfaces que os servidores fizeram com eles
([WidescreenFixesPack#2269](https://github.com/ThirteenAG/WidescreenFixesPack/issues/2269)).
A resposta lá foi:

> SAMP is not supported and was never supported.

Ele também virou uma reforma geral do jogo: menus, gráficos, câmera, limitador de FPS e mais,
tudo junto com a parte de widescreen.

O neufox's Widescreen é só isso, feito para funcionar com SA-MP e open.mp desde o começo. Ele
corrige apenas o que o próprio jogo desenha para 4:3 (HUD, menus, mapa, telas de carregamento e
barras das cutscenes) e deixa tudo o que o servidor desenha exatamente como estava. Nada mais no
seu jogo muda.

## Funcionalidades

### A imagem

Telas largas mostram mais nas laterais em vez de perder o topo e a base (Hor+). A proporção vem da
sua janela, então 16:9, 16:10, 21:9 e 32:9 funcionam sem mexer em nada. O campo de visão tem um
controle de 0.5x a 2x, e as cutscenes mantêm o próprio enquadramento.

Tudo que depende da imagem acompanha: a mira, para onde você realmente atira, o culling e o céu. A
água para de sumir e reaparecer nas bordas, e as luzes e o sol continuam redondos.

### O HUD

Cada parte do HUD mantém o formato original e a distância da borda. O radar é um círculo de
verdade (o original é uma oval levemente larga, até em 4:3), e o ícone da arma mantém o formato da
imagem em vez de ficar mais alto que largo.

O HUD inteiro, o radar e a mira têm cada um o seu controle de tamanho, e dá para mover e
redimensionar partes soltas, como radar, dinheiro, nível de procurado, timers e legendas. Em
ultrawide você pode manter o HUD dentro de uma área 4:3, 16:10, 16:9 ou 21:9.

### Menus e telas

Os menus são desenhados em proporção 4:3, com títulos e imagens nas bordas da tela e o mouse no
lugar certo. O mapa do menu de pausa ocupa a tela toda e mostra mais de San Andreas. Telas de
carregamento e fundos mantêm o próprio formato, então mods com artes widescreen ficam certos, e os
vídeos de abertura tocam sem esticar (ou você pula eles).

As barras das cutscenes podem ser as originais, desligadas, ou com barras laterais no enquadramento
original exato, com um deslize opcional. Se quiser, o texto dos menus e do HUD também pode ganhar
um contorno suave e redondo no lugar da sombra com borda serrilhada.

Também tem um contador de FPS, desenhado como o resto do HUD. Vem desligado. Dá para escolher o
canto, a fonte (Pricedown, como o dinheiro e o relógio, ou outra fonte do jogo), a cor, o texto, o
tamanho e a posição.

### SA-MP e open.mp

Até 16:9, os textdraws não são tocados. Só o HUD e os menus do próprio jogo são corrigidos. Em
telas mais largas, os textdraws mantêm o formato 16:9, painel por painel, ou ficam dentro de uma
área 16:9. Os cliques acompanham, e dá para desligar.

O `/hudscalefix` é detectado e tratado, então tanto faz deixar ligado ou desligado. Também funciona
junto com a página de menu do próprio open.mp. E se você já tiver outro widescreen fix instalado, o
mod avisa qual arquivo remover em vez de corrigir tudo duas vezes.

<table>
  <tr>
    <td><img src="docs/images/settings.jpg" alt="A página Widescreen Settings no menu de pausa, com o jogo rodando atrás" width="420"></td>
    <td><img src="docs/images/map.jpg" alt="O mapa do menu de pausa ocupando toda a largura de uma tela 16:9" width="420"></td>
  </tr>
  <tr>
    <td align="center">Widescreen Settings, com o jogo ao vivo atrás</td>
    <td align="center">O mapa, usando a tela toda</td>
  </tr>
</table>

## Requisitos

- GTA San Andreas **1.0 US ou EU**.
- Um ASI loader, como o Silent's ASI Loader ou o modloader.

## Instalação

1. Baixe o `neufoxWidescreen-vX.X.X.X.zip` na [página de releases](../../releases).
2. Copie `neufoxWidescreen.asi` e `neufoxWidescreen.ini` para a pasta do **GTA San Andreas**
   (ou para `scripts\`, ou para uma pasta dentro de `modloader\`).
3. Remova qualquer outro widescreen fix.

Se o `.ini` não existir, ele é criado na primeira vez que o jogo abre.

## Uso

### No jogo

*Options > Display Setup > Advanced > Widescreen Settings* abre uma lista de categorias
como a página Options do jogo:

| Categoria | Opções |
| --- | --- |
| General | Widescreen liga/desliga, proporção, contorno do texto, textdraws, prévia ao vivo, pular a abertura |
| Camera | Imagem mais larga (Hor+), campo de visão, coronas redondas, correção da água |
| HUD | Tamanho, largura e altura do HUD, área do HUD, tamanho do radar, radar redondo, tamanho da mira, ícone da arma quadrado |
| HUD Parts | Tamanho e posição de cada parte do HUD |
| Menus | Layout e área dos menus, mapa largo, fundos, telas de carregamento, vídeos de abertura |
| Cutscenes | Barras das cutscenes, tamanho, deslize |
| FPS Counter | Liga/desliga, posição, fonte, cor, texto, tamanho, deslocamento |

Cada página tem o próprio Restore Defaults. Nas páginas Camera, HUD, HUD Parts e FPS Counter o jogo continua
rodando atrás do menu, então você vê cada mudança na hora.

### No `neufoxWidescreen.ini`

Tudo acima, e mais. Cada opção tem um comentário. Salve o
arquivo e a mudança vale com o jogo aberto.

### Problemas

Coloque `Log = 1` em `[Debug]` e abra o jogo. O `neufoxWidescreen.log` lista o que foi aplicado,
o que foi pulado e por quê. Anexe ele quando [reportar um problema](../../issues).

## Compilação

Precisa do toolchain MinGW-w64 i686 (`g++-mingw-w64-i686` no Debian/Ubuntu).

```bash
make                      # build/neufoxWidescreen.asi
make dist VERSION=v1.0.0  # build/neufoxWidescreen.zip
```

As releases são feitas pelo GitHub Actions: *[Actions > Release](../../actions/workflows/release.yml) >
Run workflow*, informe a versão (por exemplo `1.0.0`) e o tipo de release. As versões seguem
`MAJOR.MINOR.PATCH.BUILD`, com o número de commits como número do build:

| Tipo de release | Tag |
| --- | --- |
| stable | `v1.0.0.123` |
| release-candidate | `v1.0.0.123-rc` |
| beta | `v1.0.0.123-beta` |

A versão fica gravada no `.asi` e aparece no topo do log.

<details>
<summary><b>Como funciona</b></summary>

O jogo monta todo o 2D numa tela de 640x448 e estica isso por cima da janela. Em vez de mexer nas
centenas de lugares que calculam esse esticamento, o mod abre um *escopo* em volta de cada função
que desenha o HUD e os menus. Tudo o que é desenhado ali dentro passa por uma transformação (uma
correção horizontal em volta de uma âncora: uma borda, o centro ou o ponto da mira), aplicada
onde o RenderWare recebe os vértices. O que é desenhado fora de um escopo (SA-MP, CLEO, outros
mods) não é tocado.

- `src/scope.cpp`, `src/thunks.S`: detours que abrem e fecham um escopo, qualquer que seja a convenção de chamada.
- `src/im2d.cpp`: transforma sprites, retângulos e os polígonos do radar.
- `src/font.cpp`: transforma o texto quando ele entra na fila.
- `src/hud.cpp`, `src/frontend.cpp`: as partes do HUD, menus, telas de carregamento e o mapa largo.
- `src/camera.cpp`: proporção, Hor+, frustum, mira, sprites e céu.
- `src/menu.cpp`: a página Widescreen Settings no jogo e a prévia ao vivo.
- `src/water.cpp`, `src/cutscene.cpp`, `src/video.cpp`: culling da água, barras das cutscenes, vídeos de abertura.
- `src/region.cpp`: suporte ao 1.0 EU (os endereços são escritos para o 1.0 US e traduzidos).

Cada patch confere os bytes originais primeiro. Se outro mod ou outra versão do jogo mudou esses
bytes, aquele patch é pulado e registrado no log.

</details>

## Créditos

- **Edgyaf** e **EvilShadeZ**: testes e ideias.
- **iAmir** e **beczy**: ajuda com o suporte ao 1.0 EU.

## Licença

Este projeto está licenciado sob a Licença MIT. Veja [LICENSE](LICENSE).
