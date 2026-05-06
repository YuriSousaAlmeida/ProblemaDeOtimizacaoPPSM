#ifndef PPSM_H_INCLUDED
#define PPSM_H_INCLUDED

#define MAX_SON 20
#define MAX_POC 200

typedef struct tSolucao{
    int mat_sol[MAX_SON][MAX_POC];
    int vet_qtd[MAX_SON];
    int fo;
}Solucao;

int num_son;
int num_poc;
int hor_pla;
int vet_per_pro[MAX_POC];
int vet_tem_int[MAX_POC];
int vet_ini_int[MAX_POC];
int vet_ter_int[MAX_POC];

void calcular_FO(Solucao& s);
void escrever_sol(Solucao& s, char* arq);
void ler_instancia(char* arq);
void testar_instancia(char* arq);

#endif
