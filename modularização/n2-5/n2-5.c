#include <stdio.h>
#include <string.h>

typedef struct{
    int codigo;
    int n_pag;
    int destino;// (1-Exatas, 2-Humanas, 3-Biológicas)
    int status;//(0-disponível, 1-emprestado)
}Livro;

void registroinicial(Livro v[][30],char *senha,int *ct,int cont[],int codigos[], int cs[]);
void cadastrarumlivro(Livro v[][30],int *ct,int cont[],int codigos[],int cs[]);
void buscaporcodigo(Livro v[][30], int cont[]);
void geral(int ct,int cont[],int cs[]);
void porseccao(Livro v[][30],int cont[]);
void executar(Livro v[][30],char senha[],int cont[],int cs[]);
int main(){
    Livro acervo[3][30];
    char senha[50];
    int ct=0,cont[3]={0},codigos[90],op,cs[2]={0};//0-exatas|1-humanas|2-biologicas|0-disponivel|1-emprestado
    registroinicial(acervo,senha,&ct,cont,codigos,cs);
    while(1){
        printf("opcao(1-cadastrar|2-buscar por cod|3-geral|4-seccao|5-emprestar/devolver|6-sair)\n");
        scanf("%d",&op);
        if(op==6) break;
        switch(op){
            case 1:
                cadastrarumlivro(acervo,&ct,cont,codigos,cs);
                break;
            case 2:
                buscaporcodigo(acervo,cont);
                break;
            case 3:
                geral(ct,cont,cs);
                break;
            case 4:
                porseccao(acervo, cont);
                break;
            case 5:
                executar(acervo,senha,cont,cs);
                break;
            default:
                printf("Invalido\n");
                break;
        }
    }
    return 0;
}

void registroinicial(Livro v[][30],char *senha,int *ct, int cont[],int codigos[],int cs[]){
    int op,d;
    printf("Insira sua senha: \n");
    scanf("%49s",senha);
    while(1){
        int flag=0,c;
        if((*ct)==90){
            printf("Impossivel adicionar mais\n");
            break;
        }
        printf("Opcao(1-adicionar|2-sair)\n");
        scanf("%d",&op);
        if(op==2) break;
        printf("Insira o destino(1-Exatas, 2-Humanas, 3-Biológicas): \n");
        scanf("%d",&d);
        if(cont[d-1]==30){
            printf("Impossivel adicionar mais desse tipo\n");
            continue;
        }
        else{
            while(flag==0){
                printf("Insira o codigo \n");
                scanf("%d",&c);
                flag=1;
                for(int i=0;i<(*ct);i++){
                    if(c==codigos[i]){
                        printf("Codigo ja existente\n");
                        flag=0;
                        break;
                    }
                }
            }
            codigos[*ct]=c;
            v[d-1][cont[d-1]].codigo=c;
            v[d-1][cont[d-1]].destino=d;
            printf("Insira o numero de paginas: \n");
            scanf("%d",&v[d-1][cont[d-1]].n_pag);
            printf("Status(0-disponível, 1-emprestado): \n");
            scanf("%d",&v[d-1][cont[d-1]].status);
            if(v[d-1][cont[d-1]].status==0) cs[0]++;
            else cs[1]++;
            cont[d-1]++;
            (*ct)++;
        }
    }
}

void cadastrarumlivro(Livro v[][30],int *ct,int cont[],int codigos[], int cs[]){
    int d,c,flag=0,op;
    if((*ct)==90){
        printf("Impossivel adicionar mais\n");
        return;
    }
    while(flag==0){
        printf("Insira o destino(1-Exatas, 2-Humanas, 3-Biológicas | 0-cancelar): \n");
        scanf("%d",&d);
        if(d==0) return;
        if(cont[d-1]==30){
            printf("Impossivel adicionar mais desse tipo\n");
        }
        else{
            flag=1;
        }
    }
    flag=0;
    while(flag==0){
                printf("Insira o codigo \n");
                scanf("%d",&c);
                flag=1;
                for(int i=0;i<(*ct);i++){
                    if(c==codigos[i]){
                        printf("Codigo ja existente\n");
                        flag=0;
                        break;
                    }
                }
            }
     codigos[*ct]=c;
        v[d-1][cont[d-1]].codigo=c;
        v[d-1][cont[d-1]].destino=d;
        printf("Insira o numero de paginas: \n");
        scanf("%d",&v[d-1][cont[d-1]].n_pag);
        printf("Status(0-disponível, 1-emprestado): \n");
        scanf("%d",&v[d-1][cont[d-1]].status);
        if(v[d-1][cont[d-1]].status==0) cs[0]++;
        else cs[1]++;
        cont[d-1]++;
        (*ct)++;
}

void buscaporcodigo(Livro v[][30],int cont[]){
    int c,flag=0;
    printf("Insira o codigo\n");
    scanf("%d",&c);
    for(int j=0;j<3;j++){
        for(int i=0;i<cont[j];i++){
            if(v[j][i].codigo==c){
                printf("Codigo: %d\n",v[j][i].codigo);
                printf("Numero de paginas: %d\n",v[j][i].n_pag);
                printf("Seccao: %d\n",v[j][i].destino);
                printf("Status: %d\n",v[j][i].status);
                flag=1;
                break;
            }
        }
        if(flag==1) break;
    }
    if(flag==0){
        printf("Nao encontrado\n");
    }
}

void geral(int ct,int cont[],int cs[]){
    if (ct == 0) {
    printf("Nenhum livro cadastrado no acervo ainda.\n");
    return;
    }   
    printf("Total de livros: %d\n",ct);
    printf("%% por seccao: \n");
    printf("Exatas: %.2f%%\n",(float)(cont[0]*100)/ct);
    printf("Humanas: %.2f%%\n",(float)(cont[1]*100)/ct);
    printf("Biologicas: %.2f%%\n",(float)(cont[2]*100)/ct);
    printf("Disponiveis: %d\n",cs[0]);
    printf("Emprestados: %d\n",cs[1]);
}

void porseccao(Livro v[][30],int cont[]){
    int s,somapag=0;
    printf("Insira a seccao: \n");
    scanf("%d",&s);
    if (cont[s-1] == 0) {
        printf("Nenhum livro cadastrado nesta seccao.\n");
        return;
    }
    printf("SECCAO %d\n",s);
    for(int i=0;i<cont[s-1];i++){
        printf("Livro %d: \n", i+1);
        printf("Codigo: %d\n",v[s-1][i].codigo);
        printf("Numero de paginas: %d\n",v[s-1][i].n_pag);
        printf("Destino: %d\n",v[s-1][i].destino);
        printf("Status: %d\n",v[s-1][i].status);
        somapag+=v[s-1][i].n_pag;
    }
    printf("Total de livros: %d\n",cont[s-1]);
    printf("Media numero de paginas: %g\n",(float)somapag/cont[s-1]);
}

void executar(Livro v[][30],char senha[],int cont[],int cs[]){
    char senhadigitada[50];
    int c,flag=0;
    while(flag==0){
        printf("Insira sua senha: \n");
        scanf("%49s", senhadigitada);
        if(strcmp(senhadigitada, senha) != 0){
            printf("Senha errada tente de novo!\n");
        }
        else{
            printf("Senha correta!\n");
            flag=1;
        }
   }
   printf("Insira o codigo: \n");
   scanf("%d",&c);
   flag=0;
   for(int i=0;i<3;i++){
        for(int j=0;j<cont[i];j++){
            if(v[i][j].codigo==c){
                if(v[i][j].status==0){
                    v[i][j].status=1;
                    cs[0]--;
                    cs[1]++;
                }
                else {
                    v[i][j].status=0;
                    cs[0]++;
                    cs[1]--;
                }
                flag=1;
                printf("Novo status: %d\n",v[i][j].status);
                break;
            }
        }
        if(flag==1) break;
   }
   if(flag==0){
        printf("Codigo nao encontrado\n");
   }
}