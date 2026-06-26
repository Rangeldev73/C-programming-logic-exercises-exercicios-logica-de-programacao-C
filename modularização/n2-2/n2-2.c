#include <stdio.h>
typedef struct{
    int codigo;
    int qtd;
    int n_pag;
    int tipo_p;
    double preco;
}Pedido;

void criarpedido(int cod[], int t, Pedido pt[][2],double ppc, double pps);
void portrimestre(int cod[], Pedido pt[][2]);
void inserirpedido(int cod[], Pedido pt[][2],double ppc, double pps);
int editarpedido(int cod [], Pedido pt[][2],double ppc, double pps);
int mostrapedido(int cod [], Pedido pt[][2]);
void editarpreco(double *ppc,double *pps);
void faturamento(int cod[], Pedido pt[][2]);
int main(){
    int codigos[2]={0};
    Pedido p_trimestre[50][2]={0};
    int t=0,op;
    double ppc,pps;
    printf("Insira o preco do papel couche\n");
    scanf ("%lf",&ppc);
    printf("Insira o preco do papel sulfite\n");
    scanf("%lf",&pps);
    while(1){
        if(t==0)printf("1-ir para 2 t\n");
        printf("Opcoes(2-inserir mais pedidos no t%d|3-sair|)\n",t+1);
        scanf("%d", &op);
        if(op==1) t=1;
        else if (op==2) criarpedido(codigos,t,p_trimestre,ppc,pps);
        else break;
    }
    while(1){
        printf("Opcao(1-Mostra trimestre|2-Inserir pedido|3-editar pedido|4-mostra pedido|5-preco do papel|6-faturamento|7-sair)\n");
        scanf("%d",&op);
        if(op==7) break;
        switch(op){
            case 1:
                portrimestre(codigos,p_trimestre);
                break;
            case 2:
                inserirpedido(codigos,p_trimestre,ppc,pps);
                break;
            case 3:
                editarpedido(codigos,p_trimestre,ppc,pps);
                break;
            case 4:
                mostrapedido(codigos,p_trimestre);
                break;
            case 5:
                editarpreco(&ppc, &pps);
                break;
            case 6:
                faturamento(codigos,p_trimestre);
                break;
            default:
                printf("Invalido\n");
                break;
        }
    }

    return 0;
}

void criarpedido(int cod[], int t, Pedido pt[][2],double ppc, double pps){
    Pedido p;
    double pp,preco;
    if(cod[t]==49){
        printf("Numero maximo de pedidos por trimestre atingido\n");
        return;
    }
    p.codigo=cod[t];
    printf("Insira a qtd de exemplares\n");
    scanf("%d",&p.qtd);
    printf("Insira o numero de paginas\n");
    scanf("%d",&p.n_pag);
    printf("Insira o tipo de papel(1-couche|2-sulfite)\n");
    scanf("%d",&p.tipo_p);
    if(p.tipo_p==1) pp=ppc;
    else pp=pps;
    if(p.qtd<100){
        preco=(p.n_pag*pp)/1000;
    }
    else if(p.qtd>500){
        preco=((p.n_pag*pp)/1000)*0.9;
    }
    else{
        preco=((p.n_pag*pp)/1000)*0.8;
    }
    p.preco=preco;
    pt[p.codigo][t]=p;
    cod[t]++;
    return;   
}

void portrimestre(int cod[], Pedido pt[][2]){
    int t;
    printf("Insira o trimestre\n");
    scanf("%d",&t);
      if (t < 1 || t > 2) {
        printf("Trimestre invalido\n");
        return;
    }
    t--;

    printf("TRIMESTRE %d\n",t+1);
    printf("Quantidade de pedidos: %d\n",cod[t]);
    for(int i=0;i<cod[t];i++){
        printf("Codigo: %d\n",pt[i][t].codigo);
        printf("Quantidade: %d\n",pt[i][t].qtd);
        printf("Numero de paginas: %d\n",pt[i][t].n_pag);
        printf("Tipo de papel: %d\n",pt[i][t].tipo_p);
    }
    return;
}

void inserirpedido(int cod[], Pedido pt[][2],double ppc, double pps){
    int t;
    double pp,preco;
    printf("Insira o trimestre\n");
    scanf("%d",&t);
    t--;
    if (t < 0 || t > 1) {
        printf("Trimestre invalido! Use apenas 1 ou 2.\n");
        return;
    }
    if(cod[t]==49){
         printf("Numero maximo de pedidos por trimestre atingido\n");
        return;
    }
    int i = cod[t];
    printf("Insira a qtd de exemplares\n");
    scanf("%d",&pt[i][t].qtd);
    printf("Insira o numero de paginas\n");
    scanf("%d",&pt[i][t].n_pag);
    printf("Insira o tipo de papel(1-couche|2-sulfite)\n");
    scanf("%d",&pt[i][t].tipo_p);
    if(pt[i][t].tipo_p==1) pp=ppc;
    else pp=pps;
    if(pt[i][t].qtd<100){
        preco=(pt[i][t].n_pag*pp)/1000;
    }
    else if(pt[i][t].qtd>500){
        preco=((pt[i][t].n_pag*pp)/1000)*0.9;
    }
    else{
        preco=((pt[i][t].n_pag*pp)/1000)*0.8;
    }
    pt[i][t].codigo=i;
    pt[i][t].preco=preco;
    cod[t]++;
    return;
}

int editarpedido(int cod [], Pedido pt[][2],double ppc, double pps){
    int codigo,t;
    double pp,preco;
    printf("Insira o trimestre\n");
    scanf("%d",&t);
      if (t < 1 || t > 2) {
        printf("Trimestre invalido\n");
        return 0;
    }
    printf("Insira o codigo do pedido|%d pedidos no trimestre\n",cod[t-1]);
    scanf("%d", &codigo);
    if(codigo >= cod[t-1] || codigo < 0){
        printf("Pedido nao encontrado\n");
        return 0;
    }
    printf("Quantidade: %d\n",pt[codigo][t-1].qtd);
    printf("Numero de paginas: %d\n",pt[codigo][t-1].n_pag);
    printf("Tipo de papel: %d\n",pt[codigo][t-1].tipo_p);
    printf("Insira a qtd de exemplares\n");
    scanf("%d",&pt[codigo][t-1].qtd);
    printf("Insira o numero de paginas\n");
    scanf("%d",&pt[codigo][t-1].n_pag);
    printf("Insira o tipo de papel(1-couche|2-sulfite)\n");
    scanf("%d",&pt[codigo][t-1].tipo_p);
    if(pt[codigo][t-1].tipo_p==1) pp=ppc;
    else pp=pps;
    if(pt[codigo][t-1].qtd<100){
        preco=(pt[codigo][t-1].n_pag*pp)/1000;
    }
    else if(pt[codigo][t-1].qtd>500){
        preco=((pt[codigo][t-1].n_pag*pp)/1000)*0.9;
    }
    else{
        preco=((pt[codigo][t-1].n_pag*pp)/1000)*0.8;
    }
    pt[codigo][t-1].preco=preco;
    return 1;
}

int mostrapedido(int cod [], Pedido pt[][2]){
    int t,codigo;
    printf("Insira o trimestre\n");
    scanf("%d",&t);
      if (t < 1 || t > 2) {
        printf("Trimestre invalido\n");
        return 0;
    }
    printf("Insira o codigo do pedido|%d pedidos no trimestre\n",cod[t-1]);
    scanf("%d", &codigo);
    if(codigo >= cod[t-1] || codigo < 0){
        printf("Pedido nao encontrado\n");
        return 0;
    }
    printf("Quantidade: %d\n",pt[codigo][t-1].qtd);
    printf("Numero de paginas: %d\n",pt[codigo][t-1].n_pag);
    printf("Tipo de papel: %d\n",pt[codigo][t-1].tipo_p);
    printf("Valor total: %g\n",pt[codigo][t-1].preco);
    return 1;
}

void editarpreco(double *ppc,double *pps){
    int op;
    printf("Preco papel couche: %g\n",(*ppc));
    printf("preco papel sulfite: %g\n",(*pps));
    printf("Deseja alterar o preco(1-sim|0-nao)\n");
    scanf("%d",&op);
    if(op==0) return;
    printf("Insira o preco do papel couche\n");
    scanf ("%lf",ppc);
    printf("Insira o preco do papel sulfite\n");
    scanf("%lf", pps);
    return;
}

void faturamento(int cod[], Pedido pt[][2]){
    double soma[2]={0};
    for(int i=0;i<cod[0];i++){
        soma[0]+=pt[i][0].preco;
    }
    for(int i=0;i<cod[1];i++){
        soma[1]+=pt[i][1].preco;
    }
    printf("Faturamento 1 trimestre: %g\n",soma[0]);
    printf("Faturamento 2 trimestre: %g\n",soma[1]);
    return;
}