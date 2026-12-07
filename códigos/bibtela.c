#include "bibtela.h"

WINDOW *v_tela;

void tela(int x,int y){
    initscr();
    
    if (has_colors()){
        start_color();
        use_default_colors();
        init_pair(cor_branca, COLOR_WHITE, -1);
        init_pair(cor_amarela, COLOR_YELLOW, -1);
        init_pair(cor_roxa, COLOR_MAGENTA, -1);
    }
    
    v_tela = newwin(x, y, 0, 0);
    cbreak();
    noecho();
    curs_set(0);
    keypad(v_tela, TRUE);
    nodelay(v_tela, TRUE);
    wrefresh(v_tela);
}

void dizer_cor(int cor){
    if(has_colors()){
        wattron(v_tela, COLOR_PAIR(cor) | A_BOLD);
    }
}

void fechar_tl(void){
    curs_set(1);
    endwin();
}

void limpar_tl(void){
    werase(v_tela);
}

void atualizar_tl(void){
    wrefresh(v_tela);
}

void xygoto(int x,int y){
    wmove(v_tela, x, y);
}

int xyprint(int x, int y, const char* str){
    mvwprintw(v_tela, x, y, "%s", str);
    return strlen(str);
}

void xyprintint(int x,int y, const char* mask, const int n){
    mvwprintw(v_tela, x, y, mask, n); 
}

void xyprintch(int x, int y, const char ch) {
    mvwaddch(v_tela, x, y, ch);
}

char xygetch(int x, int y){
    nodelay(v_tela, FALSE);
    xygoto(x, y);
    int ch = wgetch(v_tela);
    nodelay(v_tela, TRUE);
    return (char)ch;
}

int xygetch_nb(void) {
    return wgetch(v_tela);
}

void xyhlinha(int x, int y1, int y2, const char *ch) {
    for (int y = y1; y <= y2; y++) 
        xyprint(x, y, ch);
}

void xyvlinha(int y, int x1, int x2, const char *ch) {
    for (int x = x1; x <= x2; x++) 
        xyprint(x, y, ch);
}

void xyjanela(int x1, int y1, int x2, int y2, int border) {
    char *b[18] = {"┌","┐","┘","└","─","│","╔","╗","╝","╚","═","║","█","█","█","█","█","█"};
    int z = (border - 1) * 6;

    xygoto(x1, y1); wprintw(v_tela, "%s", b[z]); 
    xygoto(x1, y2); wprintw(v_tela, "%s", b[z+1]);
    xygoto(x2, y1); wprintw(v_tela, "%s", b[z+3]);
    xygoto(x2, y2); wprintw(v_tela, "%s", b[z+2]);

    xyhlinha(x1, y1+1, y2-1, b[z+4]); 
    xyhlinha(x2, y1+1, y2-1, b[z+4]); 

    xyvlinha(y1, x1+1, x2-1, b[z+5]);
    xyvlinha(y2, x1+1, x2-1, b[z+5]);
}
