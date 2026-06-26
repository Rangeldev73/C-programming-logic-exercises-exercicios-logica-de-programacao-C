#include <stdio.h>

typedef struct {
    int codigo;      
    int tipo_frota;  // 0-Metropolitana, 1-Intermunicipal, 2-Carga Pesada
    double volume;   // Volume de combustível em litros (tipo real)
} Barril;

void registro_inicial(Barril frotas[][50], int *senha, int cont[3], int *total);
void receber_um_barril(Barril frotas[][50],int cont[3], int *total);
void consultar_barril_por_cod(Barril frotas[][50],int cont[3]);
void ocupacao_geral(Barril frotas[][50],int cont[3], int *total);
void inspecao_por_frota(Barril frotas[][50],int cont[3], int *total);
void autorizar_despacho_de_lote(Barril frotas[][50], int senha, int cont[3], int *total);
void main(){
    Barril frotas[3][50];
    int senha, cont[3], total=0,op;
    registro_inicial(frotas,&senha,cont,&total);
    while(1){
        printf("Opcoes([1]Receber 1 Barril|[2]Consultar Barril por Código|[3]Volume e Ocupação Geral|[4] Inspeção por Frota|[5] Autorizar Despacho de Lote|[6] Sair)\n");
        scanf("%d",&op);
        if(op==6) break;
        switch(op){
            case 1:
                receber_um_barril(frotas,cont,&total);
                break;
            case 2:
                consultar_barril_por_cod(frotas,cont);
                break;
            case 3:
                ocupacao_geral(frotas,cont,&total);
                break;
            case 4:
                inspecao_por_frota(frotas,cont,&total);
                break;
            case 5:
                autorizar_despacho_de_lote(frotas,senha,cont,&total);
                break;
            default:
                printf("opcao invalida\n");
                break;
        }
    }
}

void registro_inicial(Barril frotas[][50], int *senha, int cont[3], int *total){
    printf("Insira a senha (digitos somente): \n");
    scanf("%d", &(*senha));
    for(int i=0;i<3;i++){
        int flag=0;
       while(flag==0){
            printf("Insira a quantidade de barris na frota %d (menos de 50) (1-Frota Metropolitana|2-Frota Intermunicipal|3-Frota de Carga Pesada) \n",i+1);
            scanf("%d", &cont[i]);
            if(cont[i]<=5) flag=1;
            else printf("Maximo de 50 barris \n");
       }
        (*total)+=cont[i];
        for(int j=0;j<cont[i];j++){
            printf("Insira o codigo: \n");
            scanf("%d", &frotas[i][j].codigo);
            printf("Insira o tipo frota: \n");
            scanf("%d",&frotas[i][j].tipo_frota);
            printf("Insira o volume de combustivel: \n");
            scanf("%lf", &frotas[i][j].volume);
        }
    }
}

void receber_um_barril(Barril frotas[][50],int cont[3], int *total){
    int f,flag=0,c,igual=0;
    printf("Insira o tipo de frota que quer adicionar o barril: \n");
    scanf("%d", &f);
    f--;
    if(cont[f]==50){
        printf("Numero maximo de barris na frota atingido!\n");
        return;
    }
    while(flag==0){
        int achou_repetido=0;
        printf("Insira o codigo que deseja para o barril: \n");
        scanf("%d",&c);
       for(int i = 0; i < 3; i++){
            for(int j = 0; j < cont[i]; j++){
                if(frotas[i][j].codigo == c){
                    achou_repetido = 1;
                    break;
                }
            }
            if(achou_repetido == 1) break;
        }
        if(achou_repetido == 1) {
            printf("Codigo ja existente! Tente outro.\n");
        } else {
            flag = 1; 
        }
    }
    frotas[f][cont[f]].codigo=c;
    frotas[f][cont[f]].tipo_frota=f+1;
    printf("Insira o volume de combustivel do barril: \n");
    scanf("%lf", &frotas[f][cont[f]].volume);
    (*total)++;
    cont[f]++;
}

void consultar_barril_por_cod(Barril frotas[][50],int cont[3]){
    int c;
    printf("Insira o codigo: \n");
    scanf("%d",&c);
    for(int i=0;i<3;i++){
        for(int j=0;j<cont[i];j++){
            if(frotas[i][j].codigo==c){
                printf("Codigo barril: %d\n",frotas[i][j].codigo);
                printf("Tipo barril: %d\n",frotas[i][j].tipo_frota);
                printf("Volume barril: %g\n",frotas[i][j].volume);
                return;
            }
        }
    }
    printf("Codigo nao encontrado!\n");
}

void ocupacao_geral(Barril frotas[][50],int cont[3], int *total){
    double porc[3];
    printf("Total de barris presentes no patio: %d\n", (*total));
    for(int i=0;i<3;i++){
        porc[i]=(float)(cont[i]*100)/(*total);
        printf("Porcentagem tipo %d: %.2f%%\n",i+1,porc[i]);
    }
}

void inspecao_por_frota(Barril frotas[][50],int cont[3], int *total){
    int op;
    while(1){
        int f;
        double totalv=0;
        printf("Insira o tipo de frota que quer adicionar o barril: \n");
        scanf("%d", &f);
        f--;
        for(int i=0;i<cont[f];i++){
            printf("Codigo barril: %d\n",frotas[f][i].codigo);
            printf("Tipo barril: %d\n",frotas[f][i].tipo_frota);
            printf("Volume barril: %g\n",frotas[f][i].volume);
            if(frotas[f][i].volume>200){
                printf("Aviso: Necessidade de contenção térmica");
            }
            totalv+=frotas[f][i].volume;
        }
        printf("Total de litros da frota: %g\n",totalv);
        int tlote = (cont[f] + 3) / 4;
        printf("Lotes necessarios: %d\n",tlote);
        printf("Deseja rodar denovo? (1-sim|0-nao)\n");
        scanf("%d",&op);
        if(op==0) break;
}
}
       
void autorizar_despacho_de_lote(Barril frotas[][50], int senha, int cont[3], int *total){
    int senha_digitada,f,operacao;
    printf("Insira a senha: \n");
    scanf("%d",&senha_digitada);
    if(senha_digitada!=senha){
        printf("Senha incorreta!\n");
        return;
    }
    inspecao_por_frota(frotas,cont,total);
    printf("Insira a frota para a confirmacao: \n");
    scanf("%d",&f);
    f--;
    printf("1-AUTORIZAR | 2-CANCELAR\n");
    scanf("%d",&operacao);
    if(operacao==2){
        printf("OPERACAO CANCELADA!\n");
    }
    else{
        int enviados = 0;
        int i = 0;
        if(cont[f] == 0) {
            printf("Nao existem barris nesta frota para despachar!\n");
            return;
        }
        while(i < cont[f] && enviados < 4) {
            for(int j = i; j < cont[f] - 1; j++) {
                frotas[f][j] = frotas[f][j + 1];
            }
            cont[f]--;   
            (*total)--;   
            enviados++; 
        }
        printf("DESPACHO CONCLUIDO: Lote enviado com %d barril(is) da Frota %d!\n", enviados, f+1);
    }
}