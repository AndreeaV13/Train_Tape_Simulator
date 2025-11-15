/*VOINEA ANDREEA-GABRIELA- 313CB*/
#include "tvagon.h"

//crearea unui vagon
Tv CreareVagon(char info) {
    Tv VagonNou = (Tv)malloc(sizeof(TVagon));
    if (VagonNou == NULL) {
        return 0;
    }
    VagonNou->info = (char)info;
    VagonNou->pre = NULL;
    VagonNou->urm = NULL;
    return VagonNou;
}

//initializare tren
Tren* InitTren() {
    Tren *TRAIN = (Tren*)malloc(sizeof(Tren));
    if (TRAIN == NULL) {
        return 0;
    }
    TRAIN->locomotiva = CreareVagon('0');
    TRAIN->locomotiva->pre = TRAIN->locomotiva->urm =  TRAIN->locomotiva;
    Tv vag = CreareVagon('#');
    vag->urm = TRAIN->locomotiva->urm;
    vag->pre = TRAIN->locomotiva;
    TRAIN->locomotiva->pre = vag;
    TRAIN->locomotiva->urm = vag;
    TRAIN->mecanic = TRAIN->locomotiva->urm;
    return TRAIN;
}

//Afisare continut tren
void SHOW(FILE *f, Tren *TRAIN) {
    if (TRAIN == NULL || TRAIN->mecanic == NULL) {
        return;
    }
    /*printf("%c", TRAIN->locomotiva->info);*/
    Tv VAGcurent = TRAIN->locomotiva->urm;
    while (VAGcurent != TRAIN->locomotiva) {
        if (VAGcurent == TRAIN->mecanic) {
            fprintf(f, "|%c|", VAGcurent->info);
        } else  {
            fprintf(f, "%c", VAGcurent->info);
        }
        VAGcurent = VAGcurent->urm;
    }
    fprintf(f, "\n");
    fflush(f);
}

//Afisare vagon unde este mecanicul
void SHOW_CURRENT(FILE *f, Tren *TRAIN) {
    fprintf(f, "%c\n", TRAIN->mecanic->info);
}

//UPDATE 1
void MOVE_LEFT(Tren *TRAIN) {
    if (TRAIN->mecanic->pre == TRAIN->locomotiva) {
        TRAIN->mecanic = TRAIN->locomotiva->pre;
    } else {
    TRAIN->mecanic = TRAIN->mecanic->pre;
    }
}
void MOVE_RIGHT(Tren *TRAIN) {
    Tv VagonNou = NULL;
    if (TRAIN->locomotiva->pre == TRAIN->mecanic) {//daca este stare initiala
        VagonNou = CreareVagon('#');
        if (VagonNou == NULL) {
            return;
        }
        VagonNou->pre = TRAIN->locomotiva->pre;//actualizare legaturi
        VagonNou->urm = TRAIN->locomotiva;
        TRAIN->locomotiva->pre->urm = VagonNou;
        TRAIN->locomotiva->pre = VagonNou;
        TRAIN->mecanic = TRAIN->mecanic->urm;
    } else {
        TRAIN->mecanic = TRAIN->mecanic->urm;
    }
}
void WRITE(Tren *TRAIN, char C) {
    TRAIN->mecanic->info = C;
}
void CLEAR_CELL(Tren *TRAIN) {
    Tv VagonSters = TRAIN->mecanic;
    if(VagonSters->urm == TRAIN->locomotiva && TRAIN->locomotiva->urm == VagonSters) { //este si primul si ultimul
        TRAIN->locomotiva->info = '0';
        TRAIN->mecanic->info = '#';
        
    }
    else if (TRAIN->locomotiva->urm == VagonSters) { //este primul vagon
        MOVE_LEFT(TRAIN);
        VagonSters->pre->urm = VagonSters->urm;
        VagonSters->urm->pre = VagonSters->pre;
        free(VagonSters);
    } else if(TRAIN->locomotiva->pre == VagonSters) {//este ultimul
        MOVE_LEFT(TRAIN);
        TRAIN->locomotiva->pre = VagonSters->pre;
        VagonSters->pre->urm = TRAIN->locomotiva;
        free(VagonSters);
    } else {//este la mijloc (nu chiar mijloc)
        MOVE_LEFT(TRAIN);
        VagonSters->pre->urm = VagonSters->urm;
        VagonSters->urm->pre = VagonSters->pre;
        free(VagonSters);
    }
}
void CLEAR_ALL(Tren *TRAIN) {
    TRAIN->mecanic = TRAIN->locomotiva->pre;//mut mecanicul in ultimul vagon
    while(TRAIN->locomotiva->urm->urm != TRAIN->locomotiva) {
        CLEAR_CELL(TRAIN);
    }
    TRAIN->mecanic->info = '#';
}
void INSERT_LEFT(FILE* f, Tren *TRAIN, char ch1) {
    Tv VagonNou = NULL;
    if (TRAIN->mecanic->pre == TRAIN->locomotiva) {
        fprintf(f, "ERROR\n");
    } else {
        VagonNou = CreareVagon(ch1);
        VagonNou->urm = TRAIN->mecanic;
        TRAIN->mecanic->pre->urm = VagonNou;
        VagonNou->pre = TRAIN->mecanic->pre;
        TRAIN->mecanic->pre = VagonNou;
        TRAIN->mecanic = VagonNou;
    }
}
void INSERT_RIGHT(Tren *TRAIN, char ch) {
    Tv VagonNou = NULL;
    if (TRAIN->locomotiva->pre == TRAIN->mecanic) {
        VagonNou = CreareVagon(ch);
        TRAIN->mecanic->urm = VagonNou;
        VagonNou->pre = TRAIN->mecanic;
        VagonNou->urm = TRAIN->locomotiva;
        TRAIN->locomotiva->pre = VagonNou;
        TRAIN->mecanic = VagonNou;
    } else {
        VagonNou = CreareVagon(ch);
        TRAIN->mecanic->urm->pre = VagonNou;
        VagonNou->urm = TRAIN->mecanic->urm;
        VagonNou->pre = TRAIN->mecanic;
        TRAIN->mecanic->urm = VagonNou;
        TRAIN->mecanic = VagonNou;
    }
}

//SEARCH
void SEARCH(FILE *f, Tren *TRAIN, char *S) {
    Tv START = TRAIN->mecanic->urm;
    Tv FINAL = TRAIN->mecanic;
    char sir[50];
    int size = 0;
    sir[0] = TRAIN->mecanic->info;
    size++;
    while(START != FINAL) {
        if (START == TRAIN->locomotiva) {
            START = START->urm;
            continue;
        }
        sir[size] = START->info;
        START = START->urm;
        size++;
    }
    sir[size] = '\0';
    char *p;
    p = strstr(sir, S);
    if(p != NULL) {
      int poz = (int)(strlen(sir) - strlen(p)); //pozitia primului caracter din sir
      int j = 1;
      while (j <= poz) {
        TRAIN->mecanic = TRAIN->mecanic->urm;
        if (TRAIN->mecanic == TRAIN->locomotiva) {
            TRAIN->mecanic = TRAIN->mecanic->urm;
        }
        j++;
      }
    } else  {
        fprintf(f, "ERROR\n");
    }
    
}
void SEARCH_RIGHT (FILE *f, Tren *TRAIN, char *S) {
    Tv START = TRAIN->mecanic->urm;
    Tv FINAL = TRAIN->locomotiva;
    char sir[50];
    int size = 0;
    sir[0] = TRAIN->mecanic->info;
    size++;
    while(START != FINAL) {
        sir[size] = START->info;
        START = START->urm;
        size++;
    }
    sir[size] = '\0';
    char *p;
    p = strstr(sir, S);
    if(p == NULL) {
        fprintf(f, "ERROR\n");
        return;
    }
    int poz = (int)(strlen(sir) - strlen(p));
    int j = 1;
    while (j <= poz + strlen(S) - 1) {
        TRAIN->mecanic = TRAIN->mecanic->urm;
        j++;
    }
}
void SEARCH_LEFT (FILE *f, Tren *TRAIN, char *S) {
    Tv START = TRAIN->mecanic;
    Tv FINAL = TRAIN->locomotiva->urm;
    char sir[50];
    int size = 0;
    while(START != FINAL) {
        sir[size] = START->info;
        START = START->pre;
        size++;
    }
    sir[size] = START->info; //pun ultimul caracter care nu intra in while
    size ++;
    sir[size] = '\0';
    char *p;
    p = strstr(sir, S);
    if(p == NULL) {
        fprintf(f, "ERROR\n");
        return;   
    }
    int poz = (int)(strlen(sir) - strlen(p));
    int j = 1;
    while (j <= poz + strlen(S) - 1) {
        TRAIN->mecanic = TRAIN->mecanic->pre; //mut mecanicul pana ajunge pe ultimul caracter din sirul cautat
        j++;
    }
}
//DISTRUGE TREN
void DistrugeTren(Tren *TRAIN)  {
    if(TRAIN == NULL) {
        return;
    }
    Tv vagon_CURENT = TRAIN->locomotiva->urm;
    while (vagon_CURENT != TRAIN->locomotiva) {
        Tv temp = vagon_CURENT;
        vagon_CURENT = vagon_CURENT->urm;
        free(temp);
    }
    free(TRAIN->locomotiva);
    free(TRAIN);
}

//EXECUTE
TCoada* InitQ ()  /* creeaza coada vida */
{   TCoada* c;        
    c = (TCoada*)malloc(sizeof(TCoada));
    if ( ! c ) return NULL;                  
    c->sf = NULL;
    c->inc = NULL;
    return c;         
}
void IntrQ(TCoada *c, char *x) {
    TL aux = (TL)malloc(sizeof(TCelula)); 
    if(!aux) {
    return;
    }
    strcpy(aux->operatie, x);
    aux->urmator = NULL;
    if (c->sf != NULL) {
        c->sf->urmator = aux;
        aux->ant = c->sf;
    } else {
        c->inc = aux;
        aux->ant = NULL;
    }
    c->sf = aux;
}
void ExtrQ(TCoada *c, char *x) {
    TL aux;
    if (c == NULL || c->inc == NULL) {
        return;
    } else  {
        aux = c->inc;
        strcpy(x, aux->operatie);
        c->inc = aux->urmator;
        if (c->inc != NULL) {
            c->inc->ant = NULL;
        } else {
            c->sf = NULL;
        }
        free(aux);
    }
}
void DistrQ(TCoada **c) {
    TL aux = (*c)->inc;
    TL p;
    if (*c == NULL || (*c)->inc == NULL) {
        return;
    }
    while (aux != NULL) {
        p = aux;
        aux = aux->urmator;
        free(p);
    }
    free(*c);
    *c = NULL;
}

//SWITCH COADA
void SWITCH(TCoada *c) {
    TL op_curenta = c->inc;
    TL aux;
    while (op_curenta != NULL) { //parcurg toate op din coada
        aux = op_curenta->urmator; //salvam ref pt urm op
        op_curenta->urmator = op_curenta->ant; //inversam pt op anterioara si urmatoare
        op_curenta->ant = aux;
        op_curenta = aux;
    }
    aux = c->inc; //schimbam pointerii de inceput si sfarsit
    c->inc = c->sf;
    c->sf = aux;
}