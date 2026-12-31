#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define LINHAS 15
#define COLUNAS 28
#define MAX_FANTASMAS 2

// Cores ANSI para o terminal
#define RESET      "\x1b[0m"
#define NEGRITO    "\x1b[1m"
#define AZUL       "\x1b[94m"
#define AMARELO    "\x1b[93m"
#define VERMELHO   "\x1b[91m"
#define CIANO      "\x1b[96m"
#define MAGENTA    "\x1b[95m"
#define VERDE      "\x1b[92m"
#define BRANCO     "\x1b[97m"

typedef struct {
    int x;
    int y;
} Posicao;

typedef struct {
    char grade[LINHAS][COLUNAS + 1];
    Posicao pacman;
    Posicao fantasmas[MAX_FANTASMAS];
    int pontos;
    int bolinhas_restantes;
    int vidas;
    int boca_aberta;
} Jogo;

static void configurar_terminal(void) {
    // Suporte a caracteres UTF-8 (para blocos solidos nas paredes)
    SetConsoleOutputCP(65001);

    // Ativa cores ANSI no PowerShell / Terminal do Windows
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    if (GetConsoleMode(hOut, &dwMode)) {
        dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
        SetConsoleMode(hOut, dwMode);
    }

    // Esconde o cursor piscando
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &info);
}

static void mover_cursor_inicio(void) {
    COORD coord = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

static void tela_inicial(void) {
    system("cls");
    printf(AMARELO NEGRITO "\n");
    printf("   ____   _    ____       __  __    _    _   _ \n");
    printf("  |  _ \\ / \\  / ___|     |  \\/  |  / \\  | \\ | |\n");
    printf("  | |_) / _ \\| |   _____ | |\\/| | / _ \\ |  \\| |\n");
    printf("  |  __/ ___ \\ |__|_____|| |  | |/ ___ \\| |\\  |\n");
    printf("  |_| /_/   \\_\\____|     |_|  |_/_/   \\_\\_| \\_|\n");
    printf(RESET "\n");
    printf(CIANO "        Versao Arcade em C no Terminal\n\n" RESET);
    printf(BRANCO "  Controles:\n");
    printf("   " AMARELO "[W]" BRANCO " Cima    " AMARELO "[S]" BRANCO " Baixo\n");
    printf("   " AMARELO "[A]" BRANCO " Esquerda " AMARELO "[D]" BRANCO " Direita\n");
    printf("   " VERMELHO "[Q]" BRANCO " Sair\n\n");
    printf(VERDE NEGRITO "  Pressione qualquer tecla para jogar..." RESET);
    _getch();
    system("cls");
}

static void inicializar_jogo(Jogo *j) {
    const char *modelo[LINHAS] = {
        "############################",
        "#o...........##...........o#",
        "#.####.#####.##.#####.####.#",
        "#.#  #.#   #.##.#   #.#  #.#",
        "#.####.#####.##.#####.####.#",
        "#..........................#",
        "#.####.##.########.##.####.#",
        "#......##....##....##......#",
        "######.##### ## #####.######",
        "     #.##          ##.#     ",
        "######.## ###  ### ##.######",
        "#............  ............#",
        "#.####.#####.##.#####.####.#",
        "#o..##.......  .......##..o#",
        "############################"
    };

    j->pontos = 0;
    j->vidas = 3;
    j->bolinhas_restantes = 0;
    j->boca_aberta = 1;

    for (int i = 0; i < LINHAS; i++) {
        for (int k = 0; k < COLUNAS; k++) {
            j->grade[i][k] = modelo[i][k];
            if (modelo[i][k] == '.' || modelo[i][k] == 'o') {
                j->bolinhas_restantes++;
            }
        }
        j->grade[i][COLUNAS] = '\0';
    }

    j->pacman.x = 14;
    j->pacman.y = 13;

    j->fantasmas[0].x = 12;
    j->fantasmas[0].y = 9;
    j->fantasmas[1].x = 15;
    j->fantasmas[1].y = 9;
}

static void desenhar_mapa(Jogo *j) {
    mover_cursor_inicio();

    printf(AZUL NEGRITO "╔════════════════════════════╗\n" RESET);
    printf(AZUL NEGRITO "║" RESET AMARELO NEGRITO "     PAC-MAN NO TERMINAL    " RESET AZUL NEGRITO "║\n" RESET);
    printf(AZUL NEGRITO "╠════════════════════════════╣\n" RESET);
    printf(AZUL NEGRITO "║" RESET " Pontos: " VERDE "%-5d" RESET " Vidas: " VERMELHO "%d" RESET "      " AZUL NEGRITO "║\n" RESET,
           j->pontos, j->vidas);
    printf(AZUL NEGRITO "║" RESET " Restantes: " BRANCO "%-3d" RESET "              " AZUL NEGRITO "║\n" RESET,
           j->bolinhas_restantes);
    printf(AZUL NEGRITO "╚════════════════════════════╝\n" RESET);

    for (int i = 0; i < LINHAS; i++) {
        for (int k = 0; k < COLUNAS; k++) {
            if (j->pacman.x == k && j->pacman.y == i) {
                printf(AMARELO NEGRITO "%c" RESET, j->boca_aberta ? 'C' : 'o');
            } else if (j->fantasmas[0].x == k && j->fantasmas[0].y == i) {
                printf(VERMELHO NEGRITO "F" RESET);
            } else if (j->fantasmas[1].x == k && j->fantasmas[1].y == i) {
                printf(CIANO NEGRITO "F" RESET);
            } else {
                char c = j->grade[i][k];
                if (c == '#') {
                    printf(AZUL "█" RESET);
                } else if (c == '.') {
                    printf(BRANCO "." RESET);
                } else if (c == 'o') {
                    printf(MAGENTA NEGRITO "●" RESET);
                } else {
                    putchar(' ');
                }
            }
        }
        putchar('\n');
    }

    printf("\n" AMARELO "W/A/S/D" RESET " Mover  |  " VERMELHO "Q" RESET " Sair\n");
}

static int pode_mover(Jogo *j, int x, int y) {
    if (y < 0 || y >= LINHAS) return 0;
    if (x < 0 || x >= COLUNAS) return 0;
    return j->grade[y][x] != '#';
}

static void mover_pacman(Jogo *j, int dx, int dy) {
    int nx = j->pacman.x + dx;
    int ny = j->pacman.y + dy;

    // Tunel lateral na linha 9
    if (ny == 9) {
        if (nx < 0) nx = COLUNAS - 1;
        else if (nx >= COLUNAS) nx = 0;
    }

    if (pode_mover(j, nx, ny)) {
        j->pacman.x = nx;
        j->pacman.y = ny;
        j->boca_aberta = !j->boca_aberta;

        if (j->grade[ny][nx] == '.') {
            j->grade[ny][nx] = ' ';
            j->pontos += 10;
            j->bolinhas_restantes--;
        } else if (j->grade[ny][nx] == 'o') {
            j->grade[ny][nx] = ' ';
            j->pontos += 50;
            j->bolinhas_restantes--;
        }
    }
}

static void mover_fantasmas(Jogo *j) {
    int dirs[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
    for (int f = 0; f < MAX_FANTASMAS; f++) {
        for (int t = 0; t < 12; t++) {
            int d = rand() % 4;
            int nx = j->fantasmas[f].x + dirs[d][0];
            int ny = j->fantasmas[f].y + dirs[d][1];
            if (pode_mover(j, nx, ny)) {
                j->fantasmas[f].x = nx;
                j->fantasmas[f].y = ny;
                break;
            }
        }
    }
}

static int verificar_colisao(Jogo *j) {
    for (int f = 0; f < MAX_FANTASMAS; f++) {
        if (j->pacman.x == j->fantasmas[f].x && j->pacman.y == j->fantasmas[f].y) {
            return 1;
        }
    }
    return 0;
}

int main(void) {
    Jogo jogo;
    srand((unsigned int)time(NULL));
    configurar_terminal();
    tela_inicial();
    inicializar_jogo(&jogo);

    int dx = 0, dy = 0, contador_fantasma = 0;

    while (1) {
        if (_kbhit()) {
            char tecla = (char)_getch();
            if (tecla == 'w' || tecla == 'W') { dx = 0; dy = -1; }
            else if (tecla == 's' || tecla == 'S') { dx = 0; dy = 1; }
            else if (tecla == 'a' || tecla == 'A') { dx = -1; dy = 0; }
            else if (tecla == 'd' || tecla == 'D') { dx = 1; dy = 0; }
            else if (tecla == 'q' || tecla == 'Q') { break; }
        }

        if (dx != 0 || dy != 0) {
            mover_pacman(&jogo, dx, dy);
        }

        if (verificar_colisao(&jogo)) {
            jogo.vidas--;
            if (jogo.vidas <= 0) {
                desenhar_mapa(&jogo);
                printf(VERMELHO NEGRITO "\n  GAME OVER! Pontuacao final: %d\n" RESET, jogo.pontos);
                break;
            }
            jogo.pacman.x = 14;
            jogo.pacman.y = 13;
            dx = 0; dy = 0;
        }

        contador_fantasma++;
        if (contador_fantasma >= 2) {
            mover_fantasmas(&jogo);
            contador_fantasma = 0;
        }

        if (verificar_colisao(&jogo)) {
            jogo.vidas--;
            if (jogo.vidas <= 0) {
                desenhar_mapa(&jogo);
                printf(VERMELHO NEGRITO "\n  GAME OVER! Pontuacao final: %d\n" RESET, jogo.pontos);
                break;
            }
            jogo.pacman.x = 14;
            jogo.pacman.y = 13;
            dx = 0; dy = 0;
        }

        if (jogo.bolinhas_restantes <= 0) {
            desenhar_mapa(&jogo);
            printf(VERDE NEGRITO "\n  VOCE VENCEU! Pontuacao final: %d\n" RESET, jogo.pontos);
            break;
        }

        desenhar_mapa(&jogo);
        Sleep(130);
    }

    printf("\n");
    system("pause");
    return 0;
}