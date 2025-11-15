/*VOINEA ANDREEA-GABRIELA- 313CB*/
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

//structura pentru vagon
typedef struct vagon {
    char info;
    struct vagon *pre, *urm;
}TVagon, *Tv;
//structura pentru locomotiva
typedef struct sant{
    Tv locomotiva;
    Tv mecanic;
}Tren;
//structura pentru coada dublu inlantuita
typedef struct coada {
    char operatie[256];
    struct coada *ant, *urmator;
}TCelula, *TL;

typedef struct {
    TL inc;
    TL sf;
}TCoada;

Tv CreareVagon(char info);
Tren* InitTren();
void SHOW(FILE *f, Tren *TRAIN);
void SHOW_CURRENT(FILE *f, Tren *TRAIN);
void MOVE_LEFT(Tren *TRAIN);
void MOVE_RIGHT(Tren *TRAIN);
void WRITE(Tren *TRAIN, char C);
void CLEAR_CELL(Tren *TRAIN);
void CLEAR_ALL(Tren *TRAIN);
void INSERT_LEFT(FILE *f, Tren *TRAIN, char ch1);
void INSERT_RIGHT(Tren *TRAIN, char ch);
void SEARCH(FILE *f, Tren *TRAIN, char *S);
void SEARCH_RIGHT (FILE *f, Tren *TRAIN, char *S);
void SEARCH_LEFT (FILE *f, Tren *TRAIN, char *S);
TCoada* InitQ ();
void IntrQ(TCoada *c, char *x);
void ExtrQ(TCoada *c, char *x);
void DistrQ(TCoada **c);
void SWITCH(TCoada *c);
void DistrugeTren(Tren *TRAIN);