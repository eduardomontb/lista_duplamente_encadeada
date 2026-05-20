/*
    Criar um novo programa que contenha as mesmas funcionalidades do Exerc�cio 2 da
    atividade anterior, que envolveu o tema de lista simplesmente encadeada, para
    trabalhar com as estruturas e funcionalidades de uma lista duplamente encadeada.

*/

#include <stdio.h>
#include <new>    //<alloc.h>
#include <ctype.h>
#include <iostream>
#include <stdlib.h>
#include <windows.h>

using namespace std;

HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
COORD CursorPosition;
void gotoXY(int x, int y);

typedef struct Diario{
    int anoLancamento;
    char nomefilme[50];
    float nota;
    char review[200];
    struct Diario *pProx;
    struct Diario *pAnt;
}Diario;

Diario inicio, *pAx, *pAn, *pPr;

char resp = 0;
char usuario[50], login[50], email[50], nomePesq[50], senha[15];
int linha,col;
int op;

void salvarArquivo(){

    FILE *a = fopen("diario", "w");

    if(a == NULL){
        cout << "Erro ao abrir arquivo!";
        return;
    }

    pAx = inicio.pProx;

    while(pAx){

        if(pAx->review[0] == '\0'){
            fprintf(a,"%d;%s;%.0f;SEM_REVIEW\n", pAx->anoLancamento, pAx->nomefilme, pAx->nota);
        }else{
            fprintf(a,"%d;%s;%.0f;%s\n", pAx->anoLancamento, pAx->nomefilme, pAx->nota, pAx->review);
        }
        pAx = pAx->pProx;
    }

    fclose(a);
}

void carregarArquivo(){

    FILE *a = fopen("diario", "r");

    if(a == NULL){
        cout << "Arquivo ainda nao existe!\n";
        return;
    }

    inicio.pProx = NULL;
    pAn = NULL;

    while(true){

        pAx = new Diario;

        if(fscanf(a,"%d;%[^;];%f;%[^\n]\n",
                  &pAx->anoLancamento,
                  pAx->nomefilme,
                  &pAx->nota,
                  pAx->review) == EOF){

            delete pAx;
            break;
        }

        if(strcmp(pAx->review, "SEM_REVIEW") == 0){
            pAx->review[0] = '\0';
        }

        if(inicio.pProx == NULL){

            inicio.pProx = pAx;
            pAx->pAnt = NULL;

        }else{

            pAn->pProx = pAx;
            pAx->pAnt = pAn;
        }

        pAx->pProx = NULL;

        pAn = pAx;

    }

    fclose(a);
}

void salvarLogin(){
    
    FILE *a = fopen("diarioLogin.txt", "w");

    if(a == NULL){
        cout << "Erro ao abrir arquivo!";
        return;
    }

    fprintf(a,"%s;%s;%s;%s\n", usuario, login, email, senha);

    fclose(a);
}

void carregarLogin(){

    FILE *a = fopen("diarioLogin.txt", "r");

    if(a == NULL){

        usuario[0] = '\0';
        login[0] = '\0';
        email[0] = '\0';
        senha[0] = '\0';

        return;
    }

    fscanf(a,"%[^;];%[^;];%[^;];%[^\n]", usuario,login,email,senha);

    fclose(a);
}

void cabecalho(){

    system("cls");

    cout << "\tPROGRAMA PARA GERENCIAR A FILMES ASSISTIDOS, AS NOTAS\n";
    cout << "\tDE UM USUARIO USANDO UMA LISTA DUPLAMENTE ENCADEADA\n";
}

void diario(){

    if(login[0] == '\0'){
        
        cout << "\n\n\tCRIAR CONTA DE USUARIO\n";
        cout<< "\tnome do usario: ";
        cin.getline(usuario,50);

        cout << "\tLogin: ";
        cin.getline(login,50);

        cout << "\tEmail: ";
        cin.getline(email,50);

        cout << "\tSenha: ";
        cin.getline(senha,15);

        salvarLogin();

        cout << "\n\tConta criada com sucesso!\n";
        
        system("pause");
        return;
    }

    char loginTemp[50], senhaTemp[15];

     cout << "\n\n\tPREENCHER OS DADOS DE LOGIN\n";

     cout << "\tLogin: ";
     cin.getline(loginTemp,50);

     cout << "\tSenha: ";
     cin.getline(senhaTemp,15);

    if(strcmp(loginTemp, login) == 0 && strcmp(senhaTemp, senha) == 0){
        cout << "\n\tLogin realizado com sucesso!\n";
        system("pause");
        return;

    }else{
            cout << "\n\tLogin ou senha incorretos!\n";
            system("pause");
            exit(0);
    }

}

void exibir(){

    if(inicio.pProx == NULL){
            gotoXY(15,18);
            cout << "ATENCAO: Nenhuma filme cadastrado! ";
            gotoXY(8,20);
            system("pause");
            return;
        }

    pAx = inicio.pProx;

    system("cls");

    linha = 11;
    
    gotoXY(9,6);
    cout << "************************** CONTA ***************************\n";

    gotoXY(10,7);
    cout << "Nome do usuario: " << usuario;

    gotoXY(10,8);
    cout << "Login: " << login;

    gotoXY(10,9);
    cout << "Email: " << email;

    gotoXY(9,10);
    cout << "-------------------------------------------------------------------------------\n";
    
    gotoXY(10,linha);
    cout << "Ano";

    gotoXY(24,linha);
    cout << "Nome";

    gotoXY(46,linha);
    cout << "Nota";

    gotoXY(56,linha);
    cout << "Avaliacao";

    gotoXY(75,linha);
    cout << "review";

    linha=13;

    gotoXY(9,12);
    cout << "-------------------------------------------------------------------------------\n";

    while(pAx){

       gotoXY(10,linha);
        cout << pAx->anoLancamento;

        gotoXY(24,linha);
        cout << pAx->nomefilme;

        gotoXY(46,linha);
        cout <<  pAx->nota;

        gotoXY(56,linha);
        for(int i = 0; i < (int)(pAx->nota); i++){
            cout << "*";
        }

        if(pAx->nota == 0){
            cout << "NULL";
        }

        gotoXY(70,linha);
        if(pAx->review[0] != '\0'){
            cout << "review disponivel";
        }else{
            cout << "sem review";   
        }

        pAx = pAx->pProx;
        linha++;
    }

    gotoXY(9,linha);
    cout << "-------------------------------------------------------------------------------\n";
    
    linha += 3;

    gotoXY(9,linha);
    system("pause");
}

void inserir(){

    system("cls");

    char respAnalise;

    do{

        cout << "\t+----------------------------------------+\n";
        cout << "\t|            ADICIONAR FILME             |\n";
        cout << "\t+----------------------------------------+\n";

        pAx = &inicio;

        while(pAx->pProx != NULL){
            pAx = pAx->pProx;
        }

        if(pAx == &inicio){

            pAx->pProx = new Diario;
            pAx->pProx->pAnt = NULL;

        }else{

            pAx->pProx = new Diario;
            pAx->pProx->pAnt = pAx;
        }

        pAx = pAx->pProx;

        pAx->review[0] = '\0';

        cout << "\tAno de lancamento: ";
        cin >> pAx->anoLancamento;

        cin.ignore();

        cout << "\tNome do filme: ";
        cin.getline(pAx->nomefilme,50);

        cout << "\tNota (0 a 5): ";
        cin >> pAx->nota;

        while(pAx->nota < 0 || pAx->nota > 5){
            cout << "Nota invalida! Digite novamente (0 a 5): ";
            cin >> pAx->nota;
        }

         
        cout << "\n";
        cout << "\t+-------------------------------+\n";
        cout << "\t|   Escrever review do filme?   |\n";
        cout << "\t+-------------------------------+\n";
        cout << "\tSIM[S]\n";
        cout << "\tNAO[outra tecla]\n";
        cout << "\t> informe a opcao: ";
        cin >> respAnalise;
        respAnalise = toupper(respAnalise);

        if(respAnalise == 'S'){
            system("cls");
            cout << "\tEscreva sua review do filme: \n";
            cin.ignore();
            cin.getline(pAx->review,200);
            cout << "\n\tReview salva com sucesso!\n";
        }else{
            pAx->review[0] = '\0';
        }

        pAx->pProx = NULL;

        cout << "\n";
        cout << "\t+----------------------------------------+\n";
        cout << "\t|   Deseja continuar logando filmes?     |\n";
        cout << "\t+----------------------------------------+\n";
        cout << "\tSIM[S]\n";
        cout << "\tNAO[outra tecla]\n";
        cout << "\t> informe a opcao: ";

        cin >> resp;

        resp = toupper(resp);

        if(resp == 'S'){
            system("cls");
        }

    }while(resp == 'S');
}

void remover(){


}

void editar(){

    if(inicio.pProx == NULL){
        gotoXY(15,18);
        cout << "ATENCAO: Nenhum filme cadastrado!";
        gotoXY(8,20);
        system("pause");
        return;
    }

    do{

        char novoNome[50], novaReview[200];
        char respAnalise, confirm;
        float novaNota;

        novaReview[0] = '\0';

        resp = '0';

        system("cls");

        gotoXY(8,1);
        cout << "************************************* EDICAO *************************************";

        gotoXY(8,2);
        cout << "*                                                                                *";

        gotoXY(8,3);
        cout << "* Nome do filme:                                                                 *";

        gotoXY(8,4);
        cout << "*                                                                                *";

        gotoXY(8,5);
        cout << "***********************************************************************************";

        gotoXY(26,3);
        cin.ignore();
        cin.getline(nomePesq,50);

        pAx = inicio.pProx;

        while(pAx != NULL &&
              strcmp(pAx->nomefilme, nomePesq) != 0){

            pAx = pAx->pProx;
        }

        if(pAx != NULL){

            system("cls");

            gotoXY(8,4);
            cout << "***************************** FILME SELECIONADO *****************************";

            linha = 6;

            gotoXY(8,5);
            cout << "----------------------------------------------------------------------------";

            gotoXY(10,linha);
            cout << "Ano";

            gotoXY(24,linha);
            cout << "Nome";

            gotoXY(46,linha);
            cout << "Nota";

            gotoXY(56,linha);
            cout << "Avaliacao";

            gotoXY(72,linha);
            cout << "Review";

            linha = 8;

            gotoXY(10,linha);
            cout << pAx->anoLancamento;

            gotoXY(24,linha);
            cout << pAx->nomefilme;

            gotoXY(46,linha);
            cout << pAx->nota;

            gotoXY(56,linha);

            for(int i = 0; i < (int)pAx->nota; i++){
                cout << "*";
            }

            if(pAx->nota == 0){
                cout << "NULL";
            }

            gotoXY(72,linha);

            if(pAx->review[0] != '\0'){
                cout << "Disponivel";
            }else{
                cout << "Sem review";
            }

            gotoXY(8,10);
            cout << "----------------------------------------------------------------------------";

            gotoXY(18,12);
            cout << "************************ EDITAR FILME ************************";

            gotoXY(18,13);
            cout << "* Novo nome:                                                 *";

            gotoXY(18,14);
            cout << "* Nova nota:                                                 *";

            gotoXY(18,15);
            cout << "**************************************************************";

            gotoXY(32,13);
            cin.ignore();
            cin.getline(novoNome,50);

            gotoXY(32,14);
            cin >> novaNota;

            while(novaNota < 0 || novaNota > 5){

                gotoXY(18,17);
                cout << "Nota invalida! Digite novamente (0 a 5): ";
                cin >> novaNota;
            }

            cout << "\n\n";
            cout << "\t+-------------------------------+\n";
            cout << "\t|   Editar review do filme?     |\n";
            cout << "\t+-------------------------------+\n";
            cout << "\tSIM[S]\n";
            cout << "\tNAO[outra tecla]\n";
            cout << "\t> Informe a opcao: ";

            cin >> respAnalise;

            respAnalise = toupper(respAnalise);

            if(respAnalise == 'S'){

                if(pAx->review[0] != '\0'){

                    cout << "\n\t[ATENCAO] Esse filme ja possui review [ATENCAO]\n";
                    cout << "\tDeseja sobrescrever? Sim[S] Nao[outra tecla]: ";

                    cin >> confirm;

                    confirm = toupper(confirm);

                    if(confirm == 'S'){

                        cout << "\n\tEscreva a nova review:\n";

                        cin.ignore();
                        cin.getline(novaReview,200);

                        cout << "\n\tReview salva com sucesso!\n";
                    }

                }else{

                    cout << "\n\tEscreva a review:\n";

                    cin.ignore();
                    cin.getline(novaReview,200);

                    cout << "\n\tReview salva com sucesso!\n";
                }
            }

            cout << "\n\tDeseja salvar as alteracoes? Sim[S] Nao[outra tecla]: ";

            cin >> resp;

            resp = toupper(resp);

            if(resp == 'S'){

                strcpy(pAx->nomefilme, novoNome);

                pAx->nota = novaNota;

                if(novaReview[0] != '\0'){

                    strcpy(pAx->review, novaReview);
                }

                cout << "\n\tAlteracoes salvas com sucesso!\n";

            }else{

                cout << "\n\tAlteracoes canceladas!\n";
            }

        }else{

            gotoXY(8,7);
            cout << "Filme nao encontrado!\n";
        }

        cout << "\n\tContinuar editando? Sim[S] Nao[outra tecla]: ";

        cin >> resp;

        resp = toupper(resp);

    }while(resp == 'S');
}

void rela1(){

    system("cls");

    if(inicio.pProx == NULL){
            gotoXY(15,18);
            cout << "ATENCAO: Alunos inexistentes! ";
            gotoXY(8,20);
            system("pause");
            return;
        }

    do{

        system("cls");

        gotoXY(8,1);
        cout << "********************************** RELATORIO 1 ***********************************";
        gotoXY(8,2);
        cout << "*                                                                                *";

        gotoXY(8,3);
        cout << "* Nome do filme:                                                                 *";

        gotoXY(8,4);
        cout << "*                                                                                *";

        gotoXY(8,5);
        cout << "***********************************************************************************";

        gotoXY(26,3);
        cin.ignore();
        cin.getline(nomePesq,50);

        pAx = inicio.pProx;

        while(pAx != NULL && strcmp(pAx->nomefilme, nomePesq) != 0){

            pAx = pAx->pProx;
        }

        if(pAx != NULL){

            system("cls");

            gotoXY(8,4);
            cout << "***************************** FILME SELECIONADO *****************************";

            linha = 6;

            gotoXY(8,5);
            cout << "----------------------------------------------------------------------------";

            gotoXY(10,linha);
            cout << "Ano";

            gotoXY(24,linha);
            cout << "Nome";

            gotoXY(46,linha);
            cout << "Nota";

            gotoXY(56,linha);
            cout << "Avaliacao";

            gotoXY(72,linha);
            cout << "Review";

            gotoXY(8,7);
            cout << "----------------------------------------------------------------------------";
            linha = 8;

            gotoXY(10,linha);
            cout << pAx->anoLancamento;

            gotoXY(24,linha);
            cout << pAx->nomefilme;

            gotoXY(46,linha);
            cout << pAx->nota;

            gotoXY(56,linha);
            for(int i = 0; i < (int)pAx->nota; i++){
                cout << "*";
            }

            if(pAx->nota == 0){
                cout << "NULL";
            }

            gotoXY(72,linha);
            if(pAx->review[0] != '\0'){
                cout << "Disponivel";
            }else{
                cout << "Sem review";
            }
            linha= 9;

            gotoXY(8,linha);
            cout << "----------------------------------------------------------------------------";

            linha = 10;

            if(pAx->review[0] != '\0'){

                gotoXY(8,linha);
                cout << "********************************* REVIEW ***********************************";

                linha++;

                gotoXY(8,linha);
                cout << "-> " << pAx->review;
            }

            linha+= 3;

            gotoXY(8,linha);
            cout << "Continuar relatorio de dados? Sim[S] Nao[outra tecla]---->";
            cin >> resp;
            resp = toupper(resp);

        }

    }while(resp == 'S');

}

void rela2(){

    system("cls");

    if(inicio.pProx == NULL){
        gotoXY(15,18);
        cout << "ATENCAO: Nenhum filme cadastrado!";
        gotoXY(8,20);
        system("pause");
        return;
    }

    gotoXY(8,1);
    cout << "********************************** RELATORIO 2 ***********************************";

    linha = 4;

    pAx = inicio.pProx;

    while(pAx != NULL){

        gotoXY(10,linha);
        cout << "-------------------------------------------------------------------------------";

        linha++;

        gotoXY(12,linha);
        cout << "Ano";

        gotoXY(26,linha);
        cout << "Nome";

        gotoXY(48,linha);
        cout << "Nota";

        gotoXY(58,linha);
        cout << "Avaliacao";

        gotoXY(74,linha);
        cout << "Review";

        linha++;

        gotoXY(10,linha);
        cout << "-------------------------------------------------------------------------------";

        linha ++;

        gotoXY(12,linha);
        cout << pAx->anoLancamento;

        gotoXY(26,linha);
        cout << pAx->nomefilme;

        gotoXY(48,linha);
        cout << pAx->nota;

        gotoXY(58,linha);

        for(int i = 0; i < (int)pAx->nota; i++){
            cout << "*";
        }

        if(pAx->nota == 0){
            cout << "NULL";
        }

        gotoXY(74,linha);

        if(pAx->review[0] != '\0'){
            cout << "Disponivel";
        }else{
            cout << "Sem review";
        }

        linha += 2;

        if(pAx->review[0] != '\0'){

            gotoXY(12,linha);
            cout << "Review: " << pAx->review;

            linha++;
        }

        gotoXY(10,linha);
        cout << "-------------------------------------------------------------------------------\n";

        linha += 3;

        pAx = pAx->pProx;
    }

    cin.ignore();
    cin.get();

}

void menu(){

     do{
       system("cls");

       cout << "\t+----------------------+\n";
       cout << "\t|    MENU PRINCIPAL    |\n";
       cout << "\t+----------------------+\n\n";

       cout << "\t+----------------------+\n";
       cout << "\t| 1 - EXIBIR           |\n";
       cout << "\t| 2 - INSERIR          |\n";
       cout << "\t| 3 - REMOVER          |\n";
       cout << "\t| 4 - EDITAR           |\n";
       cout << "\t| 5 - RELATORIO 1      |\n";
       cout << "\t| 6 - RELATORIO 2      |\n";
       cout << "\t| 7 - SAIR             |\n";
       cout << "\t+----------------------+\n";

       cout << "\n\t> informe a opcao: ";
       cin >> op;
       cout << "\n";

    switch(op){

    case 1:
        exibir();
        break;

    case 2:
        inserir();
        salvarArquivo();
        break;

    case 3:
        remover();
        salvarArquivo();
        break;

    case 4:
        editar();
        salvarArquivo();
        break;

    case 5:
        rela1();
        break;

    case 6:
        rela2();
        break;

    case 7:
        printf("\tEncerrando programa...\n");
        break;

    default:
        printf("\n\t[AVISO] Opcao invalida! [AVISO]\n");
        system("pause");
        break;

    }

   }while(op != 7);

}

void gotoXY(int x, int y) {
CursorPosition.X = x; // Locates column
CursorPosition.Y = y; // Locates Row
SetConsoleCursorPosition(console,CursorPosition); // Sets position for next thing to be printed
}

int main(){
    carregarLogin();
    carregarArquivo();

    cabecalho();
    diario();

    menu();

}
