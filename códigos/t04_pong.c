#include "bibtela.h"
#include <stdio.h> 
#include <stdlib.h>
#include <time.h> 
#include <unistd.h> 
#include <locale.h> 

#define LINHAS 24
#define COLUNAS 80 
#define TAM_RAQUETE 4 
#define PONTOS_VITORIA 5 
#define sima_quadro 2 
#define baixo_quadro (LINHAS - 2) 
#define PASSO_VERT 2 
#define PASSO_HORIZ 2
#define LIMITE_P1_MAX (COLUNAS / 4)               
#define LIMITE_P2_MIN (COLUNAS - 1 - (COLUNAS / 4)) 

int inicio_tl(int *nivel_escolhido)
{
    int escolha = 0;
    
    while(escolha < 1 || escolha > 3){
        limpar_tl();
        
        dizer_cor(cor_roxa);
        xyjanela(0,0, LINHAS - 1, COLUNAS -1,2);
        dizer_cor(cor_amarela);
        xyprint(2,28,"===== Pong: 2 Jogadores =====");
        xyprint(5, 10, "JOGADOR 1");
        dizer_cor(cor_branca);
        xyprint(7, 10, "[W] Cima    | [S] Baixo");
        xyprint(8, 10, "[A] Recuar  | [D] Avancar");
        dizer_cor(cor_amarela);
        xyprint(5, 45, "JOGADOR 2");
        dizer_cor(cor_branca);
        xyprint(7, 45, "[Seta Cima]  | [Seta Baixo]");
        xyprint(8, 45, "[Seta Esq.]  | [Seta Dir.]");
        dizer_cor(cor_amarela);
        xyprint(11, 24, "ESCOLHA A DIFICULDADE:");
        dizer_cor(cor_branca);
        xyprint(13, 24, "[1] Facil   (Bola mais devagar)");
        xyprint(14, 24, "[2] Normal  (Velocidade padrao)");
        xyprint(15, 24, "[3] Dificil (Bola mais rapida)");
        dizer_cor(cor_roxa);
        xyprint(18, 20, "Durante o jogo: [P] Pausar | [Q] Sair");
        dizer_cor(cor_branca);
        xyprint(20, 22, "Digite 1, 2 ou 3 para jogar");
        atualizar_tl();
        flushinp();
        char tecla = xygetch(20, 55);
        
        if (tecla == '1') escolha = 1; 
        else if (tecla == '2') escolha = 2;
        else if (tecla == '3') escolha = 3;
    }
    *nivel_escolhido = escolha;
    if (escolha == 1) return 6;
    if (escolha == 2) return 4;
    return 2;
}
void resetar_bola(int *bx, int *by, int *vx, int *vy, int direcao_saque) {
    *bx = (sima_quadro + baixo_quadro) / 2;
    *by = COLUNAS / 2;
    *vy = direcao_saque;
    *vx = (rand() % 2 == 0) ? 1 : -1;
}
int main(void) {
    int pontos_p1 = 0;
    int pontos_p2 = 0;
    int jogo_ativo = 1;
    int pausado = 0;
    int frame_bola = 0; 
    int pausa_saque = 25;
    
    setlocale(LC_ALL, "");
    srand((unsigned int) time(NULL));
    tela(LINHAS, COLUNAS);
    int nivel = 2; 
    int atraso_bola = inicio_tl(&nivel);
    
    int r1_x = ((sima_quadro + baixo_quadro) / 2) - (TAM_RAQUETE / 2);
    int r1_y = 3;
    int r2_x = ((sima_quadro + baixo_quadro) / 2) - (TAM_RAQUETE / 2);
    int r2_y = COLUNAS - 4;
    
    int bola_x, bola_y, vx, vy;
    resetar_bola(&bola_x, &bola_y, &vx, &vy, (rand() % 2 == 0) ? 1 : -1);
    
    while(jogo_ativo){
        int tecla;
        while ((tecla = xygetch_nb()) != ERR) {
            if (tecla == 'q' || tecla == 'Q') { 
                jogo_ativo = 0;
            } else if (tecla == 'p' || tecla == 'P') {
                pausado = !pausado;
            }   
            if (!pausado) {
                if (tecla == 'w' || tecla == 'W') {
                    r1_x -= PASSO_VERT; 
                    if (r1_x < sima_quadro) r1_x = sima_quadro; 
                } else if (tecla == 's' || tecla == 'S') {
                    r1_x += PASSO_VERT; 
                    if (r1_x + TAM_RAQUETE - 1 > baixo_quadro) {
                        r1_x = baixo_quadro - TAM_RAQUETE + 1;
                    }
                } else if (tecla == 'a' || tecla == 'A') {
                    r1_y -= PASSO_HORIZ;
                    if (r1_y < 2) r1_y = 2;
                } else if (tecla == 'd' || tecla == 'D') {
                    int antigo_r1_y = r1_y;
                    r1_y += PASSO_HORIZ;
                    if (r1_y > LIMITE_P1_MAX) r1_y = LIMITE_P1_MAX;

                    if (vy < 0 && bola_y >= antigo_r1_y && bola_y <= r1_y + 1 &&
                        bola_x >= r1_x && bola_x <= r1_x + TAM_RAQUETE - 1) {
                        bola_y = r1_y + 1;
                        vy = 1;
                    }
                }
                if (tecla == KEY_UP) {
                    r2_x -= PASSO_VERT;
                    if (r2_x < sima_quadro) r2_x = sima_quadro;
                } else if (tecla == KEY_DOWN) {
                    r2_x += PASSO_VERT;
                    if (r2_x + TAM_RAQUETE - 1 > baixo_quadro) {
                        r2_x = baixo_quadro - TAM_RAQUETE + 1;
                    }
                } else if (tecla == KEY_LEFT) {
                    int antigo_r2_y = r2_y;
                    r2_y -= PASSO_HORIZ;
                    if (r2_y < LIMITE_P2_MIN) r2_y = LIMITE_P2_MIN;

                    if (vy > 0 && bola_y <= antigo_r2_y && bola_y >= r2_y - 1 &&
                        bola_x >= r2_x && bola_x <= r2_x + TAM_RAQUETE - 1) {
                        bola_y = r2_y - 1;
                        vy = -1;
                    }
                } else if (tecla == KEY_RIGHT) {
                    r2_y += PASSO_HORIZ;
                    if (r2_y > COLUNAS - 3) r2_y = COLUNAS - 3;
                }
            }
        }
        if (!pausado) {
            if (pausa_saque > 0) {
                pausa_saque--;
            } else {
                frame_bola++;

                if (frame_bola % atraso_bola == 0) {
                    int bola_y_ant = bola_y;
                    bola_x += vx;
                    bola_y += vy;

                    if (bola_x <= sima_quadro) {
                        bola_x = sima_quadro;
                        vx = 1;
                    } else if (bola_x >= baixo_quadro) {
                        bola_x = baixo_quadro;
                        vx = -1;
                    }

                    if (vy < 0 && bola_y <= r1_y + 1 && bola_y_ant >= r1_y &&
                        bola_x >= r1_x && bola_x <= r1_x + TAM_RAQUETE - 1) {
                        bola_y = r1_y + 1;
                        vy = 1;
                        if (bola_x == r1_x) vx = -1;
                        else if (bola_x == r1_x + TAM_RAQUETE - 1) vx = 1;
                    }
                    if (vy > 0 && bola_y >= r2_y - 1 && bola_y_ant <= r2_y &&
                        bola_x >= r2_x && bola_x <= r2_x + TAM_RAQUETE - 1) {
                        bola_y = r2_y - 1;
                        vy = -1;
                        if (bola_x == r2_x) vx = -1;
                        else if (bola_x == r2_x + TAM_RAQUETE - 1) vx = 1;
                    }
                    if (bola_y <= 1) {
                        pontos_p2++;
                        resetar_bola(&bola_x, &bola_y, &vx, &vy, 1);
                        pausa_saque = 25;
                    }
                    if (bola_y >= COLUNAS - 2) {
                        pontos_p1++;
                        resetar_bola(&bola_x, &bola_y, &vx, &vy, -1);
                        pausa_saque = 25;
                    }
                    if (pontos_p1 >= PONTOS_VITORIA || pontos_p2 >= PONTOS_VITORIA) {
                        jogo_ativo = 0;
                    }
                }
            }
        }
        
        limpar_tl();
        dizer_cor(cor_roxa);
        xyjanela(0, 0, LINHAS - 1, COLUNAS - 1, 2);
        dizer_cor(cor_amarela);
        xyprintint(1, 22, "P1: %d", pontos_p1);
        
        dizer_cor(cor_roxa);
        if (nivel == 1) xyprint(1, 35, "[ FACIL ]");
        else if (nivel == 2) xyprint(1, 35, "[ NORMAL ]");
        else xyprint(1, 34, "[ DIFICIL ]");
        dizer_cor(cor_amarela);
        xyprintint(1, 51, "P2: %d", pontos_p2);
        dizer_cor(cor_roxa);
        for (int i = sima_quadro; i <= baixo_quadro; i += 2) {
            xyprint(i, LIMITE_P1_MAX + 1, "│"); 
            xyprint(i, COLUNAS / 2, "|");        
            xyprint(i, LIMITE_P2_MIN - 1, "│"); 
        }
        dizer_cor(cor_amarela);
        xyvlinha(r1_y, r1_x, r1_x + TAM_RAQUETE - 1, "█");
        xyvlinha(r2_y, r2_x, r2_x + TAM_RAQUETE - 1, "█");
        
        dizer_cor(cor_branca);
        xyprintch(bola_x, bola_y, 'O');
        if (pausado) {
            dizer_cor(cor_amarela);
            xyprint(LINHAS / 2, (COLUNAS / 2) - 5, "[ PAUSADO ]");
        }
        atualizar_tl();
        usleep(20000);
    }
    
    limpar_tl();
    dizer_cor(cor_roxa);
    xyjanela(0, 0, LINHAS - 1, COLUNAS - 1, 1);

    dizer_cor(cor_amarela);
    xyprint(8, 30, "===== FIM DE JOGO =====");

    dizer_cor(cor_branca);
    if (pontos_p1 >= PONTOS_VITORIA) {
        xyprint(10, 28, "VENCEDOR: JOGADOR 1!");
    } else if (pontos_p2 >= PONTOS_VITORIA) {
        xyprint(10, 28, "VENCEDOR: JOGADOR 2!");
    } else {
        xyprint(10, 30, "Partida encerrada.");
    }

    char msg_placar[80];
    snprintf(msg_placar, sizeof(msg_placar), "Placar Final: P1 [%d] x [%d] P2", pontos_p1, pontos_p2);
    dizer_cor(cor_amarela);
    xyprint(12, 24, msg_placar);

    dizer_cor(cor_branca);
    xyprint(16, 22, "Pressione qualquer tecla para sair...");
    atualizar_tl();

    usleep(500000);
    flushinp();
    xygetch(16, 60);

    fechar_tl();
    return 0;
}
