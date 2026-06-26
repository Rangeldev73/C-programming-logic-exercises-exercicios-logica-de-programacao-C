#include <stdio.h>

typedef struct{
    double valoru;
    int qtd_entregue;
    int qtd_fabricar;
    int qtd_deposito;
}brindeInfo;
void lerfretes(double fretes[]);
void inserir_dados(brindeInfo dados[][3]);
int fabricar(brindeInfo dados[][3], int espera[][4][3],int cor,int qtd,int tipo);
void mostrar(brindeInfo dados[][3]);
void rel_brinde(brindeInfo dados[][3],int t);
void rel_cor(brindeInfo dados[][3],int c);
void rel_entregas(brindeInfo dados[][3]);
void solicitar_entrega(brindeInfo dados[][3], int espera[][4][3],double fretes[]);
void status_distribuidora(brindeInfo dados[][3],int espera[][4][3]);
void editar_frete(double fretes[]);
void main(){
    brindeInfo dados[4][3]={0};//l=c=0-b|1-a|2-p|3-v||c=b=0-cane|1-cha|2-regua
    double fretes[4]={0};
    int menu,op,espera[4][4][3]={0};
    lerfretes(fretes);
    inserir_dados(dados);
    while(1){
        printf("Qual menu(1-Fabrica|2-Ponto de fabricacao|3-Sair): \n");
        scanf("%d",&menu);
        if(menu==1){
            while(1){
                printf("Insira a opcao:(1-Fabricar|2-Mostrar o que deve ser fabricado|3-Rel por brinde|4-Rel por cor|5-Rel por entrega|6-sair)\n");
                scanf("%d",&op);
                if(op==6) break;
                switch(op){
                    case 1:{
                        int c,q,t;
                        printf("Insira a cor: \n");
                        scanf("%d",&c);
                        printf("Insira a qtd: \n");
                        scanf("%d",&q);
                        printf("Insira o tipo: \n");
                        scanf("%d",&t);
                        fabricar(dados,espera,c,q,t);
                        break;
                    }
                    case 2:{
                        mostrar(dados);
                        break;
                    }
                    case 3:{
                        int t;
                        printf("Insira o brinde: \n");
                        scanf("%d",&t);
                        rel_brinde(dados,t);
                        break;
                    }
                    case 4:{
                        int c;
                        printf("Insira a cor: \n");
                        scanf("%d",&c);
                        rel_cor(dados,c);
                        break;
                    }
                    case 5:
                        rel_entregas(dados);
                        break;
                    default:
                        printf("Invalido\n");
                        break;
                }                
            }
        }
        else if(menu==2){
            while(1){
                printf("Insira a opcao:(1-Solicitar entrega|2-Mostrar Status|3-Editar frete|4-Sair)\n");
                scanf("%d",&op);
                if(op==4) break;
                switch(op){
                    case 1:
                        solicitar_entrega(dados,espera,fretes);
                        break;
                    case 2:
                        status_distribuidora(dados,espera);
                        break;
                    case 3:
                        editar_frete(fretes);
                        break;
                    default:
                        printf("Invalido\n");
                        break;
                }
            }
        }
        else if(menu==3){
            break;
        }
        else{
            printf("Invalido\n");
        }
    }
}

void lerfretes(double fretes[]){
    printf("1-Palmas|2-Gurupi|3-Goiania|4-Brasilia\n");
    printf("Insira o frete de Palmas: \n");
    scanf("%lf",&fretes[0]);
    printf("Insira o frete de Gurupi: \n");
    scanf("%lf",&fretes[1]);
    printf("Insira o frete de Goiania: \n");
    scanf("%lf",&fretes[2]);
    printf("Insira o frete de Brasilia: \n");
    scanf("%lf",&fretes[3]);
}

void inserir_dados(brindeInfo dados[][3]){
    for(int i=0;i<4;i++){
        for(int j=0;j<3;j++){
            printf("l=c=0-b|1-a|2-p|3-v||c=b=0-cane|1-cha|2-regua");
            printf("Brinde: cor:%d|tipo:%d\n",i,j);
            printf("Insira o valor unitario: \n");
            scanf("%lf",&dados[i][j].valoru);
            printf("Insira a qtd ja entregue: \n");
            scanf("%d",&dados[i][j].qtd_entregue);
            printf("Insira a qtd a fabricar: \n");
            scanf("%d",&dados[i][j].qtd_fabricar);
            printf("Insira a qtd em deposito: \n");
            scanf("%d",&dados[i][j].qtd_deposito);
        }
    }
}

int fabricar(brindeInfo dados[][3], int espera[][4][3], int cor, int qtd, int tipo){
    cor--;
    tipo--;
    dados[cor][tipo].qtd_deposito += qtd;
    for(int p = 0; p < 4; p++){
        if(espera[p][cor][tipo] > 0){
            if(dados[cor][tipo].qtd_deposito >= espera[p][cor][tipo]){
                dados[cor][tipo].qtd_deposito -= espera[p][cor][tipo];
                dados[cor][tipo].qtd_fabricar -= espera[p][cor][tipo];
                dados[cor][tipo].qtd_entregue += espera[p][cor][tipo];
                espera[p][cor][tipo] = 0; 
            }
        }
    }
    return dados[cor][tipo].qtd_deposito;
}

void rel_brinde(brindeInfo dados[][3],int t){
    t--;
    for(int i=0;i<4;i++){
        printf("Cor %d: %d\n",i,dados[i][t].qtd_deposito);
    }
}

void rel_cor(brindeInfo dados[][3],int c){
    c--;
    for(int i=0;i<3;i++){
        printf("Cor %d|Brinde %d: %d\n",c,i,dados[c][i].qtd_fabricar);
    }
}

void rel_entregas(brindeInfo dados[][3]){
    for(int i=0;i<4;i++){
        for(int j=0;j<3;j++){
            printf("Cor %d|Brinde %d: %d\n",i,j,dados[i][j].qtd_entregue);
        }
    }
}


void solicitar_entrega(brindeInfo dados[][3],int espera[][4][3],double fretes[]){
    int p,t,c,q,a;
    printf("Qual ponto(1-Palmas|2-Gurupi|3-Goiania|4-Brasilia): \n");
    scanf("%d",&p);
    p--;
    printf("Insira a cor: \n");
    scanf("%d",&c);
    c--;
    printf("Insira a qtd: \n");
    scanf("%d",&q);
    printf("Insira o tipo: \n");
    scanf("%d",&t);
    t--;
    printf("Tem arte?(1-sim|0-nao): \n");
    scanf("%d",&a);
    if(dados[c][t].qtd_deposito>=q){
        dados[c][t].qtd_deposito-=q;
        dados[c][t].qtd_entregue+=q;
        double total = (q*dados[c][t].valoru)+fretes[p];
        if(a==1) total+=100;
        printf("Valor total entrega: %.2f\n",total);
    }
    else{
        printf("Estoque insuficiente!\n");
        espera[p][c][t]+=q;
        dados[c][t].qtd_fabricar+=q;

    }
}

void mostrar(brindeInfo dados[][3]){
    int qtdbrinde[3]={0};
    for(int i=0;i<4;i++){
        for(int j=0;j<3;j++){
            qtdbrinde[j]+=dados[i][j].qtd_fabricar;
            if(dados[i][j].qtd_deposito<50){
                printf("Cor %d|tipo %d tem menos de 50\n",i,j);
            }
        }
    }
    for(int i=0;i<3;i++){
        printf("Tipo %d : %d a fabricar\n",i,qtdbrinde[i]);
    }
}

void status_distribuidora(brindeInfo dados[][3],int espera[][4][3]){
    int p;
    printf("Insira o ponto deseja consultar: ");
    scanf("%d", &p);
    p--; 
    int tem_pendencia = 0;
    for(int i=0;i< 4;i++) {
        for(int j=0;j<3;j++) {
            if(espera[p][i][j] > 0) {
                tem_pendencia = 1;
                printf("Item em espera - Cor %d | Brinde %d | Qtd: %d\n", i, j, espera[p][i][j]);
            }
        }
    }

    if(!tem_pendencia) {
        printf("O ponto de distribuicao nao tem solicitacao em espera.\n");
    }
}

void editar_frete(double fretes[]){
    int p;
    printf("Frete de qual ponto deseja alterar?: \n");
    scanf("%d",&p);
    p--;
    printf("Valor atual: %.2f| para qual valor deseja mudar: \n",fretes[p]);
    scanf("%lf",&fretes[p]);
}