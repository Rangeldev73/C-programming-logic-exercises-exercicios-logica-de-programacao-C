#include <stdio.h>
#include <string.h>

typedef struct{
    int codigo;
    int tipo; //1-gato|2-cao p|3-cao m|4-cao g
    int sexo; //1-M|2-F
    int idade; //1-filhote|2-adulto
    char nometutor[50]; //se n tiver digita nenhum
}Animal;

void ler(Animal *novoanimal,int cod[],int abrigo);
int registrar(Animal novoanimal, Animal dados[][60],int cod[],int cont[],int abrigo);
void cadastrar_pet(Animal dados[][60], int cont[],int cod[]);
void buspetadocao(Animal dados[][60], int cont[]);
void adotar(Animal dados[][60], int cont[]);
void relatorioporabrigo(Animal dados[][60], int cont[]);
void mostrar(Animal dados[][60], int cont[]);
void main(){
    Animal dados[3][60];
    int op,cod[3]={1, 60, 120},cont[3]={0};
    while(1){
        printf("Opcao([1] Cadastrar pet|[2] Busca pet para adoção|[3] Adotar|[4] Relatório por abrigo|[5] Mostrar|[6] sair): \n");
        scanf("%d",&op);
        if(op==6) break;
        switch(op){
            case 1:
                cadastrar_pet(dados,cont,cod);
                break;
            case 2:
                buspetadocao(dados,cont);
                break;
            case 3:
                adotar(dados,cont);
                break;
            case 4:
                relatorioporabrigo(dados,cont);
                break;
            case 5:
                mostrar(dados,cont);
                break;
            default:
                printf("Invalido \n");
                break;
        }
    }
}


void ler(Animal *novoanimal,int cod[],int abrigo){
    abrigo--;
    novoanimal->codigo = cod[abrigo]; 
    printf("Tipo(1-gato | 2-cao p | 3-cao m | 4-cao g):\n");
    scanf("%d", &novoanimal->tipo);
    printf("Sexo(1-M | 2-F):\n");
    scanf("%d", &novoanimal->sexo);
    printf("Idade(1-Filhote | 2-Adulto):\n");
    scanf("%d", &novoanimal->idade);
    printf("Nome do tutor(se n tiver digita 'nenhum'): \n");
    scanf("%49s", novoanimal->nometutor);

}

int registrar(Animal novoanimal, Animal dados[][60],int cod[],int cont[],int abrigo){
    abrigo--;
    if(cont[abrigo]==60){
        printf("Não há mais espaço nesse abrigo!\n");
        return 0;
    }
    dados[abrigo][cont[abrigo]].codigo=novoanimal.codigo;
    dados[abrigo][cont[abrigo]].tipo=novoanimal.tipo;
    dados[abrigo][cont[abrigo]].sexo=novoanimal.sexo;
    dados[abrigo][cont[abrigo]].idade=novoanimal.idade;
    strcpy(dados[abrigo][cont[abrigo]].nometutor, novoanimal.nometutor);
    cont[abrigo]++;
    cod[abrigo]++;
    printf("Registrado com sucesso\n");
    return 1;
}

void cadastrar_pet(Animal dados[][60], int cont[],int cod[]){
    Animal novoanimal;
    int abrigo;
    printf("Insira o abrigo desejado(1a3): \n");
    scanf("%d",&abrigo);
    ler(&novoanimal,cod,abrigo);
    int registro = registrar(novoanimal,dados,cod,cont,abrigo);
    if(registro==0){
        printf("ERRO!\n");
        return;
    }
    mostrar(dados,cont);
}

void buspetadocao(Animal dados[][60], int cont[]){
    int t,achou = 0;
    printf("Insira o tipo do animal(1-gato|2-cao p|3-cao m|4-cao g): \n");
    scanf("%d",&t);
    for(int i=0;i<3;i++){
        for(int j=0;j<cont[i];j++){
            if(dados[i][j].tipo==t){
                if(strcmp(dados[i][j].nometutor, "nenhum") == 0){
                    printf("Codigo: %d\n",dados[i][j].codigo);
                    printf("Tipo(1-gato|2-cao p|3-cao m|4-cao g): %d\n", dados[i][j].tipo);
                    printf("Sexo(1-M|2-F): %d\n", dados[i][j].sexo);
                    printf("Idade(1-Filhote|2-Adulto): %d\n", dados[i][j].idade);
                    achou = 1;
                }
            }
        }
    }
    if(achou == 0){
        printf("Nenhum animal desse tipo disponivel para adocao no momento.\n");
    }
}

void adotar(Animal dados[][60], int cont[]){
    int c,flag=0;
    printf("Insira o codigo que precisa encontrar: \n");
    scanf("%d", &c);
    for(int i=0;i<3;i++){
        for(int j=0;j<cont[i];j++){
            if(dados[i][j].codigo==c){
                if(strcmp(dados[i][j].nometutor, "nenhum") == 0){
                    printf("Nome do tutor: \n");
                    scanf("%49s", dados[i][j].nometutor);
                }
                else{
                    int op;
                    printf("Tutor existente deseja mudar o nome?(1-sim|0-nao) \n");
                    scanf("%d",&op);
                    if(op==1){
                        printf("Nome do tutor: \n");
                        scanf("%49s", dados[i][j].nometutor);
                    }
                    else{
                        printf("Nome não alterado\n");
                    }
                }
                flag=1;
                break;
            }
        }
        if(flag==1) break;
    }
    if(flag==0){
        printf("Animal não encontrado\n");
    }
}

void relatorioporabrigo(Animal dados[][60], int cont[]){
    int abrigo,g=0,c=0,f=0,st=0;
    float pst=0.0;
    printf("Insira o abrigo(1a3): \n");
    scanf("%d",&abrigo);
    abrigo--;
    for(int i=0;i<cont[abrigo];i++){
        if(dados[abrigo][i].tipo==1) g++;
        else c++;
        if(dados[abrigo][i].idade==1) f++;
        if(strcmp(dados[abrigo][i].nometutor, "nenhum") == 0) st++;
    }
    printf("Gatos: %d\n",g);
    printf("Cachorros: %d\n",c);
    printf("Filhotes: %d\n",f);
    if(cont[abrigo]>0){
        pst=(st*100.0)/cont[abrigo];
    }
    printf("%% sem tutor: %.2f%%\n",pst);
}

void mostrar(Animal dados[][60], int cont[]){
    for(int i=0;i<3;i++){
        for(int j=0;j<cont[i];j++){
            printf("Codigo: %d\n",dados[i][j].codigo);
            printf("Tipo(1-gato|2-cao p|3-cao m|4-cao g): %d\n", dados[i][j].tipo);
            printf("Sexo(1-M|2-F): %d\n", dados[i][j].sexo);
            printf("Idade(1-Filhote|2-Adulto): %d\n", dados[i][j].idade);
            printf("Nome do tutor: %s\n", dados[i][j].nometutor);
        }
    }
}