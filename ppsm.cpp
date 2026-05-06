#include <stdio.h>
#include <stdlib.h>
#include <memory.h>

#include "ppsm.h"

#define MAX(X,Y)((X > Y) ? X : Y)

const int ALFA = 10;
const int BETA = 100;

int main()
{
    char aux[50];
    strcpy(aux, "instancia-toy.txt");
    ler_instancia(aux);
    strcpy(aux, "");
    //testar_instancia(aux);

    Solucao s;
    // criar uma solucao
    s.mat_sol[0][0] = 0;
    s.mat_sol[0][1] = 2;
    s.mat_sol[0][2] = 4;
    s.vet_qtd[0] = 3;
    s.mat_sol[1][0] = 1;
    s.mat_sol[1][1] = 3;
    s.mat_sol[1][2] = 5;
    s.vet_qtd[1] = 3;

    calcular_FO(s);
    strcpy(aux, "");
    escrever_sol(s, aux);

    return 0;
}

void calcular_FO(Solucao& s)
{
    s.fo = 0;
    for (int o = 0; o < num_son; o++)
    {
        int dia = 0;
        for (int p = 0; p < s.vet_qtd[o]; p++)
        {
            s.fo += MAX(0, dia + vet_tem_int[p] – vet_ini_int[p]) * vet_per_pro[p];
            s.fo += ALFA * MAX(0, vet_ini_int[p] - (dia + vet_tem_int[p]));
            s.fo += ALFA * MAX(0, dia + vet_tem_int[p] - vet_ter_int[p]);
            dia += vet_tem_int[p];
        }
        s.fo += BETA * MAX(0, dia - hor_pla);
    }
}

void escrever_sol(Solucao& s, char* arq)
{
    FILE* f;
    if (strcmp(arq, "") == 0)
        f = stdout;
    else
        f = fopen(arq, "w");
    fprintf(f, "FO: %d\n", s.fo);
    for (int o = 0; o < num_son; o++)
    {
        fprintf(f, "Sonda %d:\t", o + 1);
        for (int p = 0; p < s.vet_qtd[o]; p++)
            fprintf(f, "%d\t", s.mat_sol[o][p] + 1);
        fprintf(f, "\n");
    }
    if (strcmp(arq, "") != 0)
        fclose(f);
}

void ler_instancia(char* arq)
{
    int aux;
    FILE* f = fopen(arq, "r");
    fscanf(f, "%d %d %d", &num_son, &num_poc, &hor_pla);
    for (int p = 0; p < num_poc; p++)
        fscanf(f, "%d %d %d %d %d", &aux, &vet_per_pro[p],
               &vet_tem_int[p], &vet_ini_int[p], &vet_ter_int[p]);
    fclose(f);
}

void testar_instancia(char* arq)
{
    FILE* f;
    if (strcmp(arq, "") == 0)
        f = stdout;
    else
        f = fopen(arq, "w");

    fprintf(f, "%d %d %d\n", num_son, num_poc, hor_pla);
    for (int p = 0; p < num_poc; p++)
        fprintf(f, "%d\t%d\t%d\t%d\t%d\n", p + 1, vet_per_pro[p],
                vet_tem_int[p], vet_ini_int[p], vet_ter_int[p]);

    if (strcmp(arq, "") != 0)
        fclose(f);
}


/*

#define TESTE
int main()
{
    //testar_alocao();

    int** matD = (int**)malloc(3 * sizeof(int*));
    for (int i = 0; i < 3; i++)
        matD[i] = (int*)malloc(3 * sizeof(int));
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            matD[i][j] = 0;

    int** matD2 = (int**)malloc(3 * sizeof(int*));
    for (int i = 0; i < 3; i++)
        matD2[i] = (int*)malloc(3 * sizeof(int));
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            matD2[i][j] = 1;

    //matD2 = matD;
    #ifdef TESTE
        for (int i = 0; i < 3; i++)
    #else
        int i = 0;
    #endif
        for (int j = 0; j < 3; j++)
            matD2[i][j] = matD[i][j];

    matD[0][0] = 50;

    escrever_matriz(3, matD);
    escrever_matriz(3, matD2);


    int matE[3][3];
    memset(&matE, 0, sizeof(matE));

    int matE2[3][3];
    memset(&matE2, -1, sizeof(matE2));

    memcpy(&matE2, &matE, sizeof(matE));
    matE[0][0] = 50;

    //#ifdef TESTE
     //   escrever_matriz(3, matE);
      //  escrever_matriz(3, matE2);
    //#endif

    return 0;
}

void escrever_matriz(const int tam, int** mat)
{
    for (int i = 0;  i < tam; i++)
    {
        for (int j = 0;  j < tam; j++)
            printf("%d ", mat[i][j]);
        printf("\n");
    }
}

void testar_alocao()
{
    clock_t h;
    double tempo;
    const int TAM = 500;
    int REP = 1;

    h = clock();
    for (int r = 0; r < REP; r++)
    {
        int mat_est[TAM][TAM];
        memset(&mat_est, 0, sizeof(mat_est));
    }
    tempo = (double)(clock() - h) / CLOCKS_PER_SEC;
    printf("Tempo EST: %.15f\n", tempo);

    h = clock();
    for (int r = 0; r < REP; r++)
    {
        int** mat_din1 = (int**)malloc(TAM * sizeof(int*));
        for (int i = 0; i < TAM; i++)
            mat_din1[i] = (int*)malloc(TAM * sizeof(int));
        for (int i = 0; i < TAM; i++)
            for (int j = 0; j < TAM; j++)
                mat_din1[i][j] = 0;
        for (int i = 0; i < TAM; i++)
            free(mat_din1[i]);
        free(mat_din1);
    }
    tempo = (double)(clock() - h) / CLOCKS_PER_SEC;
    printf("Tempo MAL: %.15f\n", tempo);

    h = clock();
    for (int r = 0; r < REP; r++)
    {
        int** mat_din2 = (int**)calloc(TAM, sizeof(int*));
        for (int i = 0; i < TAM; i++)
            mat_din2[i] = (int*)calloc(TAM, sizeof(int));
        for (int i = 0; i < TAM; i++)
            free(mat_din2[i]);
        free(mat_din2);
    }
    tempo = (double)(clock() - h) / CLOCKS_PER_SEC;
    printf("Tempo CAL: %.15f\n", tempo);

    h = clock();
    for (int r = 0; r < REP; r++)
    {
        int** mat_din3 = new int*[TAM];
        for (int i = 0; i < TAM; i++)
            mat_din3[i] = new int[TAM];
        for (int i = 0; i < TAM; i++)
            for (int j = 0; j < TAM; j++)
                mat_din3[i][j] = 0;
        for (int i = 0; i < TAM; i++)
            delete[] mat_din3[i];
        delete[] mat_din3;
    }
    tempo = (double)(clock() - h) / CLOCKS_PER_SEC;
    printf("Tempo NEW: %.15f\n", tempo);

    h = clock();
    for (int r = 0; r < REP; r++)
        std::vector<std::vector<int>> mat_din4(TAM, std::vector<int>(TAM, 0));
    tempo = (double)(clock() - h) / CLOCKS_PER_SEC;
    printf("Tempo VEC: %.15f\n", tempo);




}

*/



