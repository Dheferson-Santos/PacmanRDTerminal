<div align="center">

<!-- Animação do título em amarelo (SVG compatível com GitHub) -->
<img src="https://readme-typing-svg.demolab.com?font=JetBrains+Mono&weight=800&size=38&duration=3200&pause=1400&color=FACC15&center=true&vCenter=true&repeat=true&width=640&height=70&lines=PacmanRDTerminal;PAC-MAN+IN+C+%7C+CLI" alt="PacmanRDTerminal" />

<p>Clone de Pac-Man em C puro para terminal Windows, com HUD em ASCII/UTF-8, cores ANSI e movimentação em tempo real.</p>

![C](https://img.shields.io/badge/Language-C11-A8B9CC?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Windows%20Terminal-0078D6?style=flat-square)
![Status](https://img.shields.io/badge/Status-In%20Development-eab308?style=flat-square)

</div>

---

## Sobre o projeto

O **PacmanRDTerminal** nasceu como um exercício prático de programação estruturada em C, focando em loop de jogo, manipulação de matrizes, detecção de colisão e renderização direta no console sem dependências gráficas externas.

### O que já está implementado
- Grade do labirinto com pontuação, vidas e contagem de bolinhas restantes.
- Controle contínuo via teclado (`W`, `A`, `S`, `D`) e saída rápida (`Q`).
- Movimentação de fantasmas com checagem de colisão em tempo real.
- Versão estendida com suporte a UTF-8, sequências ANSI, túnel lateral e pílulas de poder.

## Estrutura do repositório

```text
pacmanzero/
└── pacman-c/
    └── pacman.c
