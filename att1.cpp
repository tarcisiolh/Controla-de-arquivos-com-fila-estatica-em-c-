#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

#include "filacircular.hpp"


main()
{
    setlocale(LC_ALL, "portuguese");
    stringstream strBuffer;
    string op, linha;
    Fila P, N;


    ifstream arq ("entrada.txt");

    if (!arq.is_open())
    {
        cout << "Erro: não foi possível abrir o arquivo texto.\n";
        return 0;
    }

    while(!arq.eof())
    {
        linha = "";
        getline(arq, linha);
        strBuffer = stringstream(linha);
        strBuffer >> op;
        if(op == "INICIALIZAR")
        {
            if(verificaInicializacaoF(&P) && verificaInicializacaoF(&N))
            {
                destroiF(&P);
                destroiF(&N);
            }
            int tam;
            strBuffer>> tam;
            inicializaF(&P, tam);
            inicializaF(&N, tam);
            cout<<"A filha P e N foram inicializadas com o tamanho "<<tam<<endl;
        }
        else if(op == "MOSTRAR")
        {
            string param;
            strBuffer>>param;
            if(param == "P")
            {
                if(!verificaInicializacaoF(&P))
                    cout<<"Erro: inicializar fila P\n";
                else if(vaziaF(&P))
                    cout<<"Fila vazia\n";
                else
                    mostraF(&P);
            }
            else if(param == "N")
            {
                if(!verificaInicializacaoF(&N))
                    cout<<"ERRO: inicializar fila N\n";
                else if(vaziaF(&N))
                    cout<<"Fila vazia\n";
                else
                    mostraF(&N);
            }
        }
        else if(op == "ENFILEIRARDOC")
        {
            int qtdP;
            string nome, f;

            strBuffer>>nome;
            strBuffer>>qtdP;
            strBuffer>>f;
            Documento d;
            d.nome=nome;
            d.qtdPag= qtdP;

            if(f == "P")
            {
                if(!verificaInicializacaoF(&P))
                    cout<<"Erro: inicializar fila P\n";
                else if(cheiaF(&P))
                    cout<<"Fila Cheia\n";
                else
                    enfileiraF(&P, d);
                cout<<"O documento "<<d.nome<<" ("<<d.qtdPag<<" pag) foi adicionado na fila "<<f<<endl;
            }
            else if(f == "N")
            {
                if(!verificaInicializacaoF(&N))
                    cout<<"Erro: inicializar fila N\n";
                else if(cheiaF(&N))
                    cout<<"Fila cheia\n";
                else
                    enfileiraF(&N, d);
                cout<<"O documento "<<d.nome<<" ("<<d.qtdPag<<" pag) foi adicionado na fila "<<f<<endl;
            }
        }
        else if(op == "IMPRIMIRDOC")
        {
            if(!verificaInicializacaoF(&P) && !verificaInicializacaoF(&N))
                cout<<"ERRO: inicializar filas P e N\n";
            else if(!cheiaF(&P) && !vaziaF(&P))
                cout<<"O documento "<<desenfileiraF(&P).nome<<" foi impresso\n";

            else if(vaziaF(&P) && !cheiaF(&N) && !vaziaF(&N))
                cout<<"O documento "<<desenfileiraF(&N).nome<<" foi impresso\n";
            else
                cout<<"NÃO há documentos para imprimir\n";
        }
        else if(op == "TOTALPAG")
        {
            cout<<somaF(&P)+somaF(&N)<<" página(s)\n";
        }
        else if(op == "CONSULTAR")
        {
            string nome, f;

            strBuffer>>nome;
            strBuffer>>f;
            if(!verificaInicializacaoF(&P) && !verificaInicializacaoF(&N))
                cout<<"ERRO: inicializar filas P e N\n";
            else if(f == "N")
            {
                if(vaziaF(&N))
                    cout<<"Fila vazia\n";
                else if(buscaF(&N, nome))
                    cout<<"O documento "<<nome<<" encontra-se na fila N\n";
                else
                    cout<<"O documento "<<nome<<" não está na fila N\n";

            }
            else if(f == "P")
            {
                if(vaziaF(&P))
                    cout<<"Fila vazia\n";
                else if(buscaF(&P, nome))
                    cout<<"O documento "<<nome<<" encontra-se na fila P\n";
                else
                    cout<<"O documento "<<nome<<" não está na fila P\n";

            }
        }
    }
}
