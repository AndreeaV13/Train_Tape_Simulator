/*VOINEA ANDREEA-GABRIELA- 313CB*/
#include "tvagon.h"

int main()
{
    FILE *f, *g;
    f = fopen("tema1.in", "r");
    g = fopen("tema1.out", "w");
    Tren *TRAIN = InitTren();
    TCoada *c = InitQ();
    int linii;
    fscanf(f, "%d ", &linii); // linii=linii din fisier
    char sir_linii[100];
    //fgetc(f);
    int i;
    for (i = 0; i < linii; i++) 
    {
        fgets(sir_linii, 100, f);//citim linie cu linie
        if (sir_linii[strlen(sir_linii) - 1] == '\n')//eliminam caracterul null
        {
            sir_linii[strlen(sir_linii) - 1] = '\0';
        }
        if (strstr(sir_linii, "SWITCH") != NULL)
        {
            SWITCH(c);
        }
        else if (strcmp(sir_linii, "SHOW") == 0)
        {
            SHOW(g, TRAIN);
        }
        else if (strstr(sir_linii, "SHOW_CURRENT") != NULL)
        {
            SHOW_CURRENT(g, TRAIN);
        }
        else if (strstr(sir_linii, "EXECUTE") != NULL)
        {   char op[256];
            ExtrQ(c, op);
            if (strstr(op, "MOVE_LEFT"))
            {
                MOVE_LEFT(TRAIN);
            }
            else if (strstr(op, "MOVE_RIGHT") != NULL)
            {
                MOVE_RIGHT(TRAIN);
            }
            else if (strstr(op, "CLEAR_CELL") != NULL)
            {
                CLEAR_CELL(TRAIN);
            }
            else if (strstr(op, "CLEAR_ALL") != NULL)
            {
                CLEAR_ALL(TRAIN);
            }
            else
            {   //extragem parametrii si executam op
                char *pointer = strtok(op, " ");
                char *param = strtok(NULL, " ");
                if (strstr(pointer, "WRITE") != NULL)
                {
                    WRITE(TRAIN, param[0]);
                }
                else if (strstr(pointer, "INSERT_LEFT") != NULL)
                {
                    INSERT_LEFT(g, TRAIN, param[0]);
                } 
                else if (strstr(pointer, "INSERT_RIGHT") != NULL)
                {
                    INSERT_RIGHT(TRAIN, param[0]);
                }
                else if (strcmp(pointer, "SEARCH") == 0)
                {
                    SEARCH(g, TRAIN, param);
                }
                else if (strcmp(pointer, "SEARCH_LEFT") == 0)
                {
                    SEARCH_LEFT(g, TRAIN, param);
                }
                else if (strcmp(pointer, "SEARCH_RIGHT") == 0)
                {
                    SEARCH_RIGHT(g, TRAIN, param);
                }
            }//daca coada e goala, o reinitializam
            if (c->inc == NULL)
            {
                free(c);
                c = InitQ();
            }
        }
        else
        {//adaugam op in coada daca nu se potriveste cu nicio operatie
            IntrQ(c, sir_linii);
        }
    }
    CLEAR_ALL(TRAIN);
    DistrugeTren(TRAIN);
    DistrQ(&c);
    free(c);
    fclose(f);
    fclose(g);
}