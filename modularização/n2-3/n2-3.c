#include <stdio.h>
#include <string.h>
//1-Palmas, 2-Gurupi e 3-Goiânia
typedef struct{
    int codigo;
    double peso;
    int destino;
}Pacote;
void registroinicial(Pacote v[],char *senha,int *cp,int *cgu, int *cgo,int *total);
void registrarum(Pacote v[],int *cp,int *cgu, int *cgo,int *total);
void porcodigo(Pacote v[],int *total);
void qtdgeral(int *cp,int *cgu, int *cgo,int *total);
void porescritorio(Pacote v[],int *cp,int *cgu, int *cgo,int *total);
void autorizaentrega(Pacote v[],char senha[],int *cp,int *cgu, int *cgo,int *total);
int main(){
    char senha[50];
    int cp=0,cgu=0,cgo=0,total=0,op;
    Pacote pacotes[180];
    registroinicial(pacotes,senha,&cp,&cgu,&cgo,&total);
    
    while(1){
        printf("Opcoes(1-Registre 1 pacote|2-consulta por codigo|3-Quantidade de pacotes geral|4-Verificar entrega por escritório|5-Autoriza a entrega|6-sair)\n");
        scanf("%d",&op);
        if(op==6) break;
        switch(op){
            case 1:
                registrarum(pacotes,&cp,&cgu,&cgo,&total);
                break;
            case 2:
                porcodigo(pacotes, &total);
                break;
            case 3:
                qtdgeral(&cp,&cgu,&cgo,&total);
                break;
            case 4:
                porescritorio(pacotes,&cp,&cgu,&cgo,&total);
                break;
            case 5:
                autorizaentrega(pacotes, senha, &cp, &cgu, &cgo, &total);
                break;
            default:
                printf("Invalido");
                continue;
        }
    }
    return 0;
}

void registroinicial(Pacote v[],char *senha,int *cp,int *cgu, int *cgo,int *total){
    int op,cod,destino;
    printf("Insira sua senha: \n");
    scanf("%49s", senha);
    while(1){
        int valido = 0;
        printf("Inserir pedido?(1-sim|0-nao): \n");
        scanf("%d", &op);
        if(op==0) break;
        if (*total >= 180) {
        printf("Central cheia! Envie um lote antes de receber novos pacotes.\n");
        return;
        }
        while(1){
        int flag=0;
        printf("Insira o codigo: \n");
        scanf("%d",&cod);
        for(int i=0;i<(*total);i++){
            if(v[i].codigo==cod){
                flag=1;
                break;
            }
        }
        if(flag==1){
            printf("Erro: Esse codigo ja existe na central! Tente outro.\n");
        }
        else break;
    }
    
    while(valido == 0){
        printf("Insira o escritório de destino (1-Palmas|2-Gurupi|3-Goiania): \n");
        scanf("%d", &destino);
        switch(destino){
            case 1:
                if((*cp) >= 60){
                    printf("Numero maximo de pacotes em Palmas atingido!\n");
                } else {
                    (*cp)++;
                    valido = 1;
                }
                break;
            case 2:
                if((*cgu) >= 60){
                    printf("Numero maximo de pacotes em Gurupi atingido!\n");
                } else {
                    (*cgu)++;
                    valido = 1;
                }
                break;
            case 3:
                if((*cgo) >= 60){
                    printf("Numero maximo de pacotes em Goiania atingido!\n");
                } else {
                    (*cgo)++;
                    valido = 1;
                }
                break;
            default:
                printf("Opcao Invalida!\n");
                break;
        }
    }
    printf("Insira o peso do pacote: \n");
    scanf("%lf", &v[*total].peso);
    v[*total].codigo=cod;
    v[*total].destino=destino;
    (*total)++;

}
return;
}

void registrarum(Pacote v[],int *cp,int *cgu, int *cgo,int *total){
    int valido=0,destino,cod;
    if((*total)==180){
        printf("Central cheia! Envie um lote antes de receber novos pacotes.\n");
        return;
    }
    while(1){
        int flag=0;
        printf("Insira o codigo: \n");
        scanf("%d",&cod);
        for(int i=0;i<(*total);i++){
            if(v[i].codigo==cod){
                flag=1;
                break;
            }
        }
        if(flag==1){
            printf("Erro: Esse codigo ja existe na central! Tente outro.\n");
        }
        else break;
    }
    while(valido == 0){

        printf("Insira o escritório de destino (1-Palmas|2-Gurupi|3-Goiania): \n");
        scanf("%d", &destino);
        switch(destino){
            case 1:
                if((*cp) >= 60){
                    printf("Numero maximo de pacotes em Palmas atingido!\n");
                } else {
                    (*cp)++;
                    valido = 1;
                }
                break;
            case 2:
                if((*cgu) >= 60){
                    printf("Numero maximo de pacotes em Gurupi atingido!\n");
                } else {
                    (*cgu)++;
                    valido = 1;
                }
                break;
            case 3:
                if((*cgo) >= 60){
                    printf("Numero maximo de pacotes em Goiania atingido!\n");
                } else {
                    (*cgo)++;
                    valido = 1;
                }
                break;
            default:
                printf("Opcao Invalida!\n");
                break;
        }
    }
    printf("Insira o peso do pacote: \n");
    scanf("%lf", &v[*total].peso);
    v[*total].codigo=cod;
    v[*total].destino=destino;
    (*total)++;
    return;
}

void porcodigo(Pacote v[],int *total){
    int cod,flag=0;
    printf("Insira o codigo: \n");
    scanf("%d",&cod);
    for(int i=0;i<(*total);i++){
        if(v[i].codigo==cod){
            printf("Codigo: %d\n",v[i].codigo);
            printf("Peso: %g\n",v[i].peso);
            printf("Destino: %d\n",v[i].destino);
            flag=1;
            break;
        }
    }
    if(flag==0) printf("Codigo nao encontrado\n");
    return;
}

void qtdgeral(int *cp,int *cgu, int *cgo,int *total){
    if (*total == 0) {
        printf("Nenhum pacote registrado na central ate o momento.\n");
        return;
    }
    printf("Pacotes na central: %d\n", (*total));
    printf("%% Palmas: %.2f%%\n",(float)(*cp)*100/(*total));
    printf("%% Gurupi: %.2f%%\n",(float)(*cgu)*100/(*total));
    printf("%% Goiania: %.2f%%\n",(float)(*cgo)*100/(*total));
    return;
}

void porescritorio(Pacote v[],int *cp,int *cgu, int *cgo,int *total){
    int escritorio,cont,flag=0,pesom50=0;
    double somapeso=0;
    while(flag==0){
        printf("Insira o escritorio de destino (1-Palmas|2-Gurupi|3-Goiania): \n");
        scanf("%d", &escritorio);
        if(escritorio==1){
            cont=(*cp);
            flag=1;
        }
        else if(escritorio==2){
            cont=(*cgu);
            flag=1;
        }
        else if(escritorio==3){
            cont=(*cgo);
            flag=1;
        }
        else printf("Invalido\n");
   }
   printf("Total de pacotes escritorio %d: %d\n",escritorio,(cont));
   for(int i=0;i<(*total);i++){
        if(v[i].destino == escritorio){
            printf("Codigo: %d\n",v[i].codigo);
            printf("Peso: %g\n",v[i].peso);
            printf("Destino: %d\n",v[i].destino);
            somapeso+=v[i].peso;
            if(v[i].peso>50) pesom50=1;
        }
   }
   printf("Peso total: %g\n",somapeso);
   int lotes = cont / 3;
   if (cont % 3 != 0) {
       lotes++;
   }
   printf("Numero de lotes: %d\n",lotes);
   if(pesom50==1) printf("Necessidade de reforco\n");
   return;
}

void autorizaentrega(Pacote v[],char senha[],int *cp,int *cgu, int *cgo,int *total){
    char senhadigitada[50];
    int op,flag=0;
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
   porescritorio(v,cp,cgu,cgo,total);
   int escritorio;
   printf("Insira novamente o escritorio escolhido para confirmacao (1-Palmas|2-Gurupi|3-Goiania): \n");
   scanf("%d", &escritorio);
   printf("1-Autorizar / 2-Cancelar\n");
   scanf("%d",&op);
   if(op==2){
        printf("Cancelado\n");
        return;
   }
   
   int enviados=0;
   int i=0;
   while(i < *total && enviados < 3){
        if(v[i].destino == escritorio){
            if(escritorio == 1) (*cp)--;
            else if(escritorio == 2) (*cgu)--;
            else if(escritorio == 3) (*cgo)--;
            
            for(int j = i; j < (*total) - 1; j++){
                v[j] = v[j + 1];
            }
            (*total)--;
            enviados++; 
        } else {
            i++;
        }
   }
   printf("Lote enviado com sucesso! %d pacotes sairam do registro.\n", enviados);
   return;
}