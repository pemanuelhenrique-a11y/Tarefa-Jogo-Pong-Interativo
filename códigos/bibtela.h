#ifndef _BIBTELA
#define _BIBTELA
#include <stdlib.h>
#include <ncursesw/ncurses.h>
#include <string.h>
#define cor_branca 1
#define cor_amarela 2
#define cor_roxa 3

void tela(int x, int y);
void fechar_tl(void);
void limpar_tl(void);
void atualizar_tl(void);
void dizer_cor(int cor);
void xygoto(int x, int y);
void xyprintch(int x, int y, const char ch); 
void xyprintint(int x, int y, const char* mask, const int n);
void xyhlinha(int x, int y1, int y2, const char* ch);
void xyvlinha(int x, int y1, int y2, const char* ch);
void xyjanela(int x1, int y1, int x2, int y2,int border);
char xygetch(int x, int y);
int xyprint(int x, int y, const char* str);
int xygetch_nb(void);

#endif
