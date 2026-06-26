#include <stdio.h>

typedef struct{
    double preco;
    int qtd;
}Bebida;

typedef struct{
    int status;//0-atendido,1-nao atendido
    int qtd;
    int tamanho;//0-lata,1-garrafa
    int sabor;//0-guarana,1-laranja,2-limao,3-cola
    int destino;//0-l,1-np,2-sp
    double valor;
}Pedido;
void cadastro_inicial(Bebida estoque[][4],double fretes[]);
void receber_carga(Bebida estoque[][4],Pedido pedidos[500],int *contp);
void receber_pedido(Bebida estoque[][4],double fretes[],Pedido pedidos[],int * contp);
void editar_valores(Bebida estoque[][4],double fretes[]);
void relatorio_sabor(Bebida estoque[][4]);
void relatorio_geral(Bebida estoque[][4],Pedido pedidos[500],int *contp);
int main(){
    Bebida estoque [2][4]={0};
    Pedido pedidos[500];
    double fretes[3];
    int op,contp=0;
    cadastro_inicial(estoque,fretes);
    while(1){
        printf("Opcao(1-Receber carga|2-Receber pedido|3-Editar valores|4-Relatorio por sabor|5-Relatorio geral|6-Sair)\n");
        scanf("%d",&op);
        if(op==6) break;
        switch(op){
            case 1:
                receber_carga(estoque,pedidos,&contp);
                break;
            case 2:
                receber_pedido(estoque,fretes,pedidos,&contp);
                break;
            case 3:
                editar_valores(estoque,fretes);
                break;
            case 4:
                relatorio_sabor(estoque);
                break;
            case 5:
                relatorio_geral(estoque,pedidos,&contp);
                break;
            default:
                printf("Invalido!\n");
                break;
        }
    }
    return 0;
}

void cadastro_inicial(Bebida estoque[][4],double fretes[]){
    for(int i=0;i<3;i++){
        printf("Insira o Frete %d(1-Luzimangues|2-Norte Palmas| 3-Sul Palmas): \n",i+1);
        scanf("%lf",&fretes[i]);
    }
    for(int i=0;i<2;i++){
        for(int j=0;j<4;j++){
            printf("Tamanho: %d(1-Lata|2-Garrafa)\n",i+1);
            printf("Sabor: %d(1-Guarana|2-Laranja|3-Limao|4-Cola)\n",j+1);
            printf("Insira o preco: \n");
            scanf("%lf",&estoque[i][j].preco);
        }
    }
}

void receber_carga(Bebida estoque[][4],Pedido pedidos[500],int *contp){
    int t,s,qtd;
    printf("Qual tamanho?(1-Lata|2-Garrafa): \n");
    scanf("%d",&t);
    printf("Qual sabor?(1-Guarana|2-Laranja|3-Limao|4-Cola): \n");
    scanf("%d",&s);
    printf("Qual a quantidade: \n");
    scanf("%d",&qtd);
    t--;
    s--;
    estoque[t][s].qtd+=qtd;
    for(int i=0;i<(*contp);i++){
        if(pedidos[i].tamanho==t && pedidos[i].sabor==s){
            if(pedidos[i].status==1){ 
                if(estoque[t][s].qtd >= pedidos[i].qtd){
                    estoque[t][s].qtd -= pedidos[i].qtd;
                    pedidos[i].status = 0;
                    printf("Pedido pendente %d automaticado e realizado! Valor total: %.2f\n", i+1, pedidos[i].valor);
                }
            }
        }
    }
}

void receber_pedido(Bebida estoque[][4],double fretes[],Pedido pedidos[],int *contp){
    int tipo,t,s,qtd,d,op;
    double valor=0;
    int pedido[2][4]={0};
    printf("Insira o tipo(1-Varejo|2-Atacado): \n");
    scanf("%d",&tipo);
    if(tipo==1){
        while(1){
            printf("Mais tipos?(1-Sim|0-Nao): \n");
            scanf("%d",&op);
            if(op==0) break;
            printf("Qual tamanho?(1-Lata|2-Garrafa): \n");
            scanf("%d",&t);
            printf("Qual sabor?(1-Guarana|2-Laranja|3-Limao|4-Cola): \n");
            scanf("%d",&s);
            printf("Qual a quantidade: \n");
            scanf("%d",&qtd);
            t--;
            s--;
            pedido[t][s] += qtd;
            if(pedido[t][s] <= estoque[t][s].qtd){
                printf("Item adicionado ao pedido com sucesso.\n");
            }
            else{
                printf("Pedido nao pode ser atendido (Estoque Insuficiente!)\n");
                pedido[t][s] -= qtd; 
            }
        }
        for(int i=0;i<2;i++){
            for(int j=0;j<4;j++){
                valor += pedido[i][j] * estoque[i][j].preco;
            }
        }
        printf("Valor total do pedido atendido: %.2f\n",valor);     
        printf("(1-EFETIVAR|2-CANCELAR)\n");
        scanf("%d",&op);
        if(op==2){
            printf("OPERACAO CANCELADA!\n");
        }
        else if(op==1){
            for(int i=0;i<2;i++){
                for(int j=0;j<4;j++){
                    estoque[i][j].qtd -= pedido[i][j];
                }
            }
            printf("OPERACAO EFETIVADA!\n");
        }
    }
    else if(tipo==2){
        printf("Qual tamanho?(1-Lata|2-Garrafa): \n");
        scanf("%d",&t);
        printf("Qual sabor?(1-Guarana|2-Laranja|3-Limao|4-Cola): \n");
        scanf("%d",&s);
        printf("Qual a quantidade: \n");
        scanf("%d",&qtd);
        printf("Qaul destino?(1-Luzimangues|2-Norte Palmas| 3-Sul Palmas): \n");
        scanf("%d",&d);
        t--;
        s--;
        d--;
        if(estoque[t][s].qtd>=qtd){
            estoque[t][s].qtd-=qtd;
            pedidos[(*contp)].status=0;
            printf("Pedido realizado!\n");
        }
        else{
            pedidos[(*contp)].status=1;
            printf("Pedido negado!\n");
        }
        if(qtd>500){
            valor=qtd*estoque[t][s].preco;
        }
        else{
            valor=(qtd*estoque[t][s].preco)+fretes[d];
        }
        printf("Valor: %.2f\n",valor);
        pedidos[(*contp)].tamanho=t;
        pedidos[(*contp)].sabor=s;
        pedidos[(*contp)].qtd=qtd;
        pedidos[(*contp)].destino=d;
        pedidos[(*contp)].valor=valor;
        (*contp)++;
    }
}

void editar_valores(Bebida estoque[][4],double fretes[]){
    int op,f,t,s;
    printf("Insira o que editar(1-fretes|2-valor unitario): \n");
    scanf("%d",&op);
    if(op==1){
        printf("Qual frete:(1-Luzimangues|2-Norte Palmas| 3-Sul Palmas): \n");
        scanf("%d",&f);
        f--;
        printf("Qual valor?: \n");
        scanf("%lf",&fretes[f]);
    }
    else if(op==2){
        printf("Qual tamanho?(1-Lata|2-Garrafa): \n");
        scanf("%d",&t);
        printf("Qual sabor?(1-Guarana|2-Laranja|3-Limao|4-Cola): \n");
        scanf("%d",&s);
        t--;
        s--;
        printf("Qual valor?: \n");
        scanf("%lf",&estoque[t][s].preco);
    }
    else printf("Invalido\n");
}

void relatorio_sabor(Bebida estoque[][4]){
    int s;
    printf("Qual sabor?(1-Guarana|2-Laranja|3-Limao|4-Cola): \n");
    scanf("%d",&s);
    s--;
    for(int i=0;i<2;i++){
        printf("(1-Lata|2-Garrafa)\n");
        printf("Quantidade tamanho %d: %d\n",i+1,estoque[i][s].qtd);
    }
}

void relatorio_geral(Bebida estoque[][4],Pedido pedidos[500],int * contp){
    int soma_sabores[4]={0},total={0},tt[2]={0},status[2]={0};
    for(int i=0;i<4;i++){
        printf("Latinhas sabor %d: %d\n",i+1,estoque[0][i].qtd);
        printf("Garrafas sabor %d: %d\n",i+1,estoque[1][i].qtd);
        tt[0]+=estoque[0][i].qtd;
        tt[1]+=estoque[1][i].qtd;
        soma_sabores[i]+=estoque[0][i].qtd+estoque[1][i].qtd;
        total+=soma_sabores[i];
    }
    if (total > 0) {
         printf("Porcentagem sabor %d: %.2f\n",1,(float)(soma_sabores[0]*100)/total);
        printf("Porcentagem sabor %d: %.2f\n",2,(float)(soma_sabores[1]*100)/total);
        printf("Porcentagem sabor %d: %.2f\n",3,(float)(soma_sabores[2]*100)/total);
        printf("Porcentagem sabor %d: %.2f\n",4,(float)(soma_sabores[3]*100)/total);

    } else {
        printf("Sem produtos no estoque para calcular a porcentagem.\n");
    }
    printf("Latinhas Total: %d\n",tt[0]);
    printf("Garrafas Total: %d\n",tt[1]);
    for(int i=0;i<(*contp);i++){
        if(pedidos[i].status==0) status[0]++;
        else status[1]++;
    }
    printf("Pedidos atendidos: %d\n",status[0]);
    printf("Pedidos nao atendidos: %d\n",status[1]);
}