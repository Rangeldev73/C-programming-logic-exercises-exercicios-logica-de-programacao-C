#include <stdio.h>

void cadastroinicial(int codigos[][30], int contpredio[]);
int instalanovo(int c,int p,int codigos[][30], int contpredio[]);
void solicitarservico(int codigos[][30],int solicitacoes[][30],int contpredio[]);
void concluirservico(int codigos[][30],int solicitacoes[][30],int contpredio[]);
void imprimirrelatorio(int codigos[][30],int solicitacoes[][30],int contpredio[]);
int main(){
    int codigos[3][30]={0}, solicitacoes[3][30]={0};//0-nao tem solicitacao|1-aparelho nao liga|2-aoarelho liga mas n resfria|3-vazamento de agua
    int contpredio[3]={0};
    int c,p,op,retorno ;
    cadastroinicial(codigos,contpredio);
    while(1){
        printf("Insira a opcao(1-instala novo|2-solicitar servico|3-servico concluido|4-imprimir relatorio|5-sair): \n");
        scanf("%d",&op);
        if(op==5) break;
        switch(op){
            case 1:
                printf("Insira o novo codigo: \n");
                scanf("%d",&c);
                printf("Insira o predio: \n");
                scanf("%d",&p);
                retorno = instalanovo(c, p, codigos, contpredio);
                if (retorno == 1) printf("Erro: Codigo ja existe neste predio.\n");
                else if (retorno == 2) printf("Erro: Predio lotado (maximo 30).\n");
                else printf("Aparelho instalado com sucesso!\n");
                break;
            case 2:
                solicitarservico(codigos,solicitacoes,contpredio);
                break;
            case 3:
                concluirservico(codigos,solicitacoes,contpredio);
                break;
            case 4:
                imprimirrelatorio(codigos,solicitacoes,contpredio);
                break;
            default:
                printf("Invalido\n");
                break;
        }
    }
    

    return 0;
}
void cadastroinicial(int codigos[][30], int contpredio[]){
    int contc[3]={0};
    for(int i=0;i<3;i++){
        printf("Insira o numero de aparelhos no predio %d\n",i+1);
        scanf("%d",&contpredio[i]);
    }
    for(int i=0;i<3;i++){
        for(int j=0;j<contpredio[i];j++){
            codigos[i][j]=contc[i];
            contc[i]++;
        }
    }
}

int instalanovo(int c,int p,int codigos[][30], int contpredio[]){
    p--;
    if(contpredio[p]==30){
        return 2;
    }
    for(int i=0;i<contpredio[p];i++){
        if(c==codigos[p][i]){
            return 1;
        }
    }
    codigos[p][contpredio[p]]=c;
    contpredio[p]++;
    return 0;
}

void solicitarservico(int codigos[][30],int solicitacoes[][30],int contpredio[]){
    int c,p,flag=0,problema;
    printf("Insira o codigo: \n");
    scanf("%d",&c);
    printf("Insira o predio: \n");
    scanf("%d",&p);
    p--;
    int i_cod;
    for(int i=0;i<contpredio[p];i++){
        if(c==codigos[p][i]){
            flag=1;
            i_cod=i;
            break;
        }
    }
    if(flag==0){
        printf("Aparelho nao encontrado\n");
        return;
    }
    if(solicitacoes[p][i_cod]!=0){
        printf("Aparelho ja tem uma solicitacao\n");
        return;
    }
    printf("Qual o problema do aparelho(1-aparelho nao liga|2-aparelho liga mas n resfria|3-vazamento de agua)? \n");
    scanf("%d",&problema);
    solicitacoes[p][i_cod]=problema;
}

void concluirservico(int codigos[][30],int solicitacoes[][30],int contpredio[]){
    int c,p,flag=0;
    printf("Insira o codigo: \n");
    scanf("%d",&c);
    printf("Insira o predio: \n");
    scanf("%d",&p);
    p--;
    int i_cod;
    for(int i=0;i<contpredio[p];i++){
        if(c==codigos[p][i]){
            flag=1;
            i_cod=i;
            break;
        }
    }
    if(flag==0){
        printf("Aparelho nao encontrado\n");
        return;
    }
    if(solicitacoes[p][i_cod]==0){
        printf("Aparelho nao tem solicitacao\n");
        return;
    }
    printf("Conserto realizado\n");
    solicitacoes[p][i_cod]=0;
}

void imprimirrelatorio(int codigos[][30],int solicitacoes[][30],int contpredio[]){
    int somapa[3]={0};
    printf("Problemas: 1-aparelho nao liga|2-aparelho liga mas n resfria|3-vazamento de agua\n");
    for(int i=0;i<3;i++){
        for(int j=0;j<contpredio[i];j++){
            if(solicitacoes[i][j]!=0){
                printf("Predio %d\n",i+1);
                printf("Codigo: %d\n",codigos[i][j]);
                printf("Problema: %d\n",solicitacoes[i][j]);
                somapa[i]++;
            }
        }
    }
    for(int i=0;i<3;i++){
        printf("Numero de aparelhos predio %d: %d\n",i+1,contpredio[i]);
        printf("Numero de aparelhos que precisam de assistencia nesse predio: %d\n",somapa[i]);
    }
}