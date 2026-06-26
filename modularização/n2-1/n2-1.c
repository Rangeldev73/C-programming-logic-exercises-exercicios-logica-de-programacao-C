#include <stdio.h>
typedef struct{
    int codigo;
    int cor;
    int qtd;
}Linha;

void criarlinha(int *cv, int *cl, Linha v[]);
void geral(int cv,int cl, Linha v[]);
void porcor(int cl, Linha v[]);
void porcodigo(int cl, Linha v[]);
void porveiculo(int cl, Linha v[]);
void inserirveiculo(int *cv, int *cl,Linha v[]);

int main(){
    Linha linhas[25] = {0};
    int cont_vt=0,cont_lt=0;
    int op;
    while(1){
        printf("Deseja adicionar linhas?(1-sim|0-nao): \n");
        scanf("%d", &op);
        if(op == 0) break;
        criarlinha(&cont_vt,&cont_lt,linhas);
    }
    while(1){
        printf("\nOpcao de relatorio(1-Geral|2-cor|3-codigo|4-veiculo|5-inserir veiculo|6-sair): \n");
        scanf("%d",&op);
        if(op==6) break;
        switch (op)
        {
        case 1:
            geral(cont_vt,cont_lt,linhas);
            break;
        case 2:
            porcor(cont_lt,linhas);
            break;
        case 3:
            porcodigo(cont_lt,linhas);
            break;
        case 4:
            porveiculo(cont_lt,linhas);
            break;
        case 5:
            inserirveiculo(&cont_vt,&cont_lt,linhas);
            break;
        default:
            break;
        }
    }
    return 0;
}

void criarlinha(int *cv, int *cl,Linha v[]){
    int flag;
    Linha l;
    if((*cl)+1>25){
        printf("Numero de linhas maximo atingido!Impossivel criar mais linhas!\n");
        return;
    }
    do{
        flag = 0;
        printf("Insira a qtd(se nao houver mais espaco insira '0')\n");
        scanf("%d", &l.qtd);
        if((*cv)+l.qtd>150){
            printf("Nao es possivel adicionar esse numero!Tente de novo!\n");
            printf("Quantidade disponivel: %d\n",150-(*cv));
        }
        else flag = 1;
    }while(flag!=1); 

    printf("Insira o codigo\n");
    scanf("%d", &l.codigo);
    printf("Insira a cor(1-branco|2-preto|3-vermelho|4-cinza)\n");
    scanf("%d",&l.cor);
    
    for(int i=0; i<(*cl);i++){
        if(l.codigo==v[i].codigo&&l.cor==v[i].cor){
            printf("Tipo de carro e cor ja adicionados, somando a quantidade a ja existente...\n");
            v[i].qtd+=l.qtd;
            (*cv)+=l.qtd;
            return;
        }
    }
    v[*cl] = l;  
    printf("Linha %d adicionada com sucesso na posicao %d!\n", l.codigo, *cl);
    (*cv)+=l.qtd;
    (*cl)++;
    return;
}

void geral(int cv,int cl, Linha v[]){
    printf("\n--- RELATORIO GERAL ---\n");
    for(int i=0;i<cl;i++){
        printf("Codigo: %d | Cor: %d | qtd na linha: %d\n",v[i].codigo,v[i].cor,v[i].qtd);
    }
    printf("Quantidade total de veiculos: %d\n", cv);
    printf("%% de ocupacao das garagens: %.2f%%\n",(float)(cv*100)/150);
    return;
}

void porcor(int cl, Linha v[]){
    int c,contc=0;
    printf("Insira a cor(1-branco|2-preto|3-vermelho|4-cinza): \n");
    scanf("%d", &c);
    for(int i=0;i<cl;i++){
        if(v[i].cor==c){
            printf("Codigo: %d | cor: %d |qtd: %d \n", v[i].codigo,c,v[i].qtd);
            contc+=v[i].qtd;
        }
    }
    printf("Quantidade de veiculos com cor %d: %d\n",c,contc);
    return;
}

void porcodigo(int cl, Linha v[]){
    int c,contc=0;
    printf("Insira o codigo\n");
    scanf("%d", &c);
    for(int i=0;i<cl;i++){
        if(v[i].codigo==c){
            printf("Codigo: %d | cor: %d |qtd: %d \n", c,v[i].cor,v[i].qtd);
            contc+=v[i].qtd;
        }
    }
    printf("Quantidade de veiculos com codigo %d: %d\n",c,contc);
    return;
}

void porveiculo(int cl, Linha v[]){
    int cor,codigo,flag=0;
    printf("Insira o codigo e a cor: \n");
    scanf("%d %d",&codigo,&cor);
    for(int i=0;i<cl;i++){
        if(v[i].cor==cor&&v[i].codigo==codigo){
            printf("Quantidade: %d\n",v[i].qtd);
            flag=1;
            break;
        }
    }
    if(flag!=1) printf("Nao encontrado\n");
    return;
}

void inserirveiculo(int *cv, int *cl,Linha v[]){
    int op,cod,cor,achou=0;
    int qtd_nova;
    printf("Deseja criar uma nova linha ou inserir em uma ja existente(1-existente|2-nova): \n");
    scanf("%d",&op);
    
    if(op==2){
        if((*cl)+1>25){
            printf("Numero de linhas maximo atingido!Impossivel criar mais linhas!\n");
            return;
        }
    }
    if((*cv)==150){
        printf("Numero de veiculos maximo atingido!Impossivel adicionar veiculos!\n");
        return;
    }
    printf("Insira o codigo\n");
    scanf("%d", &cod);
    printf("Insira a cor(1-branco|2-preto|3-vermelho|4-cinza)\n");
    scanf("%d",&cor);
    printf("Insira a quantidade de veiculos:\n");
    scanf("%d", &qtd_nova);

    if((*cv)+qtd_nova>150){
        printf("Nao e possivel adicionar! Ultrapassa o limite de 150 carros no patio!\n");
        return;
    }

    int i_existente = -1;
    for(int i=0; i<(*cl); i++){
        if(v[i].codigo==cod && v[i].cor==cor){
            i_existente = i;
            break;
        }
    }

    if(op==1){
        if(i_existente != -1){
            v[i_existente].qtd+=qtd_nova;
            (*cv)+=qtd_nova;
            printf("Estoque atualizado com sucesso!\n");
        } else {
            printf("Linha nao encontrada!\n");
        }
    }
    else if(op==2){
        if(i_existente != -1){
            printf("Erro: Esse veiculo ja possui uma linha cadastrada! Use a opcao '1-existente'.\n");
            return;
        }
        v[*cl].codigo=cod;
        v[*cl].cor=cor;
        v[*cl].qtd=qtd_nova;
        (*cv)+=qtd_nova;
        printf("Nova linha adicionada com sucesso na posicao %d!\n", *cl);
        (*cl)++;
    }
}