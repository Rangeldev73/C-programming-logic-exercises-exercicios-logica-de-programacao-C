#include <stdio.h>
void lerestoque(int v[],int tf[]);
int receberpedido(int estoque[],int fe[][3],int sl[],int hp[][3]);
void fabricarcalcado(int estoque[],int tf[],int fe[][3],int sl[]);
void mostrarpedido(int hp[][3],int fe[][3],int sl[]);
void mostrardemanda(int fe[][3],int sl[]);
void relatoriogeral(int estoque[],int fe[][3],int sl[],int hp[][3],int tf[]);
int main(){
    int estoque [3],total_fabricado[3] = {0};//0-tênis\1-sapatilha|2-chinelos
    lerestoque(estoque,total_fabricado);
    int fila_espera[5][3]={0},status_loja[5]={0},historico_pedidos[5][3]={0},op;
    while(1){
        printf("Opcoes(1-Receber pedido|2-Fabricar calcados|3-Mostra pedidos por loja|4-Mostrar demanda|5-Relatório geral|6-sair)\n");
        scanf("%d",&op);
        if(op==6) break;
        switch(op){
            case 1:
                receberpedido(estoque, fila_espera, status_loja,historico_pedidos);
                break;
            case 2:
                fabricarcalcado(estoque, total_fabricado, fila_espera, status_loja);
                break;
            case 3:   
                mostrarpedido(historico_pedidos,fila_espera,status_loja);
                break;
            case 4:
                mostrardemanda(fila_espera,status_loja);
                break;
            case 5:
                relatoriogeral(estoque,fila_espera,status_loja,historico_pedidos,total_fabricado);
                break;
            default:
                printf("Invalido\n");
                break;
        }
    }
    return 0;
}

void lerestoque(int v[],int tf[]){
    printf("Insira o numero de pares de tenis: \n");
    scanf("%d", &v[0]);
    printf("Insira o numero de pares de sapatilha: \n");
    scanf("%d", &v[1]);
    printf("Insira o numero de pares de chinelos: \n");
    scanf("%d", &v[2]);
    tf[0]+=v[0];
    tf[1]+=v[1];
    tf[2]+=v[2];
}

int receberpedido(int estoque[],int fe[][3],int sl[],int hp[][3]){
    int t,s,c,l;
    printf("Insira a loja que fara o pedido; \n");
    scanf("%d",&l);
    if(sl[l-1]==1){
        printf("Loja em espera\n");
        return 0;
    }
    printf("Insira o numero de pares de tenis: ");
    scanf("%d", &t);
    printf("Insira o numero de pares de sapatilha: ");
    scanf("%d", &s);
    printf("Insira o numero de pares de chinelos: ");
    scanf("%d", &c);
    hp[l-1][0] += t;
    hp[l-1][1] += s;
    hp[l-1][2] += c; 
     if(estoque[0] >= t && estoque[1] >= s && estoque[2] >= c){
        estoque[0] -= t;
        estoque[1] -= s;
        estoque[2] -= c;
        printf("Pedido registrado e atendido!\n");
        return 1;
    } else {
        fe[l-1][0] = t;
        fe[l-1][1] = s;
        fe[l-1][2] = c;
        sl[l-1] = 1;
        printf("Estoque insuficiente. Pedido registrado na fila de espera.\n");
        return 2;
    }
}

void fabricarcalcado(int estoque[],int tf[],int fe[][3],int sl[]){
    int op,q;
    while(1){
        printf("Fabricar calcados(1-tenis|2-sapatilha|3-chinelo|4-sair)\n");
        scanf("%d",&op);
        if(op==4) break;
        printf("Quantidade: \n");
        scanf("%d",&q);
        tf[op-1]+=q;
        estoque[op-1]+=q;
        for(int i=0;i<5;i++){
            if(sl[i]==1){
                if(estoque[0] >= fe[i][0] && estoque[1] >= fe[i][1] && estoque[2] >= fe[i][2]){
                    sl[i]=0;
                    estoque[0]-=fe[i][0];
                    estoque[1]-=fe[i][1];
                    estoque[2]-=fe[i][2];
                    fe[i][0]=0;
                    fe[i][1]=0;
                    fe[i][2]=0;
                }
            }
        }
    }
}

void mostrarpedido(int hp[][3],int fe[][3],int sl[]){
    int l;
    printf("Insira a loja: \n");
    scanf("%d",&l);
    printf("LOJA %d\n",l);
    printf("Tenis: %d\n",hp[l-1][0]);
    printf("Sapatilha: %d\n",hp[l-1][1]);
    printf("Chinelo: %d\n",hp[l-1][2]);
    if(sl[l-1] == 1){
        printf("STATUS: Esta loja esta esperando o atendimento do ultimo pedido!\n");
        printf("Itens retidos na fila: T:%d | S:%d | C:%d\n", fe[l-1][0], fe[l-1][1], fe[l-1][2]);
    } else {
        printf("STATUS: Nenhum pedido pendente na fila.\n");
    }
}

void mostrardemanda(int fe[][3],int sl[]){
    int somat=0,somas=0,somac=0;
    for(int i=0;i<5;i++){
        if(sl[i]==1){
            somat+=fe[i][0];
            somas+=fe[i][1];
            somac+=fe[i][2];
        }
    }
    printf("Em espera: \n");
    printf("Tenis: %d\n",somat);
    printf("Sapatilha: %d\n",somas);
    printf("Chinelo: %d\n",somac);
}

void relatoriogeral(int estoque[],int fe[][3],int sl[],int hp[][3],int tf[]){
    int totalfabri=tf[0]+tf[1]+tf[2];
    int totalestoque=estoque[0]+estoque[1]+estoque[2];
    printf("%% Fabricados\n");
    printf("Tenis: %.2f%%\n",(float)(tf[0]*100)/totalfabri);
    printf("Sapatilha: %.2f%%\n",(float)(tf[1]*100)/totalfabri);
    printf("Chinelo: %.2f%%\n",(float)(tf[2]*100)/totalfabri);
    if (totalestoque==0) {
        printf("Nenhum estoque\n");
    } 
    else if (totalestoque>1000) {
        printf("Estoque excessivo\n");
    }
    printf("Estoque\n");
    printf("Tenis: %d\n",estoque[0]);
    printf("Sapatilha: %d\n",estoque[1]);
    printf("Chinelo: %d\n",estoque[2]);
    mostrardemanda(fe,sl);
    for(int i=0;i<5;i++){
        if(sl[i]==1){
            printf("Loja %d em espera\n",i+1);
        }
    }
    for(int i=0;i<5;i++){
        printf("Pedidos loja %d: \n",i+1);
        printf("Tenis: %d\n",hp[i][0]);
        printf("Sapatilha: %d\n",hp[i][1]);
        printf("Chinelo: %d\n",hp[i][2]);
    }
}