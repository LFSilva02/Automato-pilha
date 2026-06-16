#include <iostream>
#include <vector>
#include <stack>
#include <string>
#include <iomanip>

using namespace std;

class Transicao {
public:
    string estadoOrigem;
    string estadoDestino;
    char simboloEntrada;
    char topoPilha;
    char simboloEmpilhar;

    Transicao(
        string origem,
        string destino,
        char entrada,
        char topo,
        char empilhar
    ) {
        estadoOrigem = origem;
        estadoDestino = destino;
        simboloEntrada = entrada;
        topoPilha = topo;
        simboloEmpilhar = empilhar;
    }
};

class AutomatoPilha {

private:

    vector<Transicao> transicoes;
    vector<string> estadosFinais;

    string estadoAtual;
    string estadoInicial;

    stack<char> pilha;

public:

    AutomatoPilha() {
        estadoInicial = "q0";
        estadoAtual = estadoInicial;

        estadosFinais.push_back("q1");

        pilha.push('$');

        configurarTransicoes();
    }

    void configurarTransicoes() {

        transicoes.push_back(
            Transicao("q0","q0",'a','$','A')
        );

        transicoes.push_back(
            Transicao("q0","q0",'a','A','A')
        );

        transicoes.push_back(
            Transicao("q0","q1",'b','A',' ')
        );

        transicoes.push_back(
            Transicao("q1","q1",'b','A',' ')
        );
    }

    void mostrarPilha() {

        stack<char> copia = pilha;

        cout << "Pilha: ";

        while(!copia.empty()) {
            cout << copia.top() << " ";
            copia.pop();
        }

        cout << endl;
    }

    bool estadoFinal() {

        for(string estado : estadosFinais) {
            if(estado == estadoAtual)
                return true;
        }

        return false;
    }

    bool processar(string entrada) {

        estadoAtual = estadoInicial;

        while(!pilha.empty())
            pilha.pop();

        pilha.push('$');

        cout << "\n===== EXECUCAO =====\n";

        for(char simbolo : entrada) {

            bool encontrou = false;

            char topo = pilha.top();

            cout << "\nEstado atual: "
                 << estadoAtual
                 << endl;

            cout << "Lendo simbolo: "
                 << simbolo
                 << endl;

            for(Transicao t : transicoes) {

                if(
                    t.estadoOrigem == estadoAtual &&
                    t.simboloEntrada == simbolo &&
                    t.topoPilha == topo
                ) {

                    encontrou = true;

                    estadoAtual = t.estadoDestino;

                    pilha.pop();

                    if(t.simboloEmpilhar != ' ') {

                        pilha.push(t.topoPilha);
                        pilha.push(t.simboloEmpilhar);
                    }

                    mostrarPilha();

                    break;
                }
            }

            if(!encontrou) {
                cout << "Transicao inexistente.\n";
                return false;
            }
        }

        if(
            estadoFinal() &&
            pilha.size() == 1 &&
            pilha.top() == '$'
        )
            return true;

        return false;
    }
};

int main() {

    AutomatoPilha ap;

    string entrada;

    cout << "================================\n";
    cout << " SIMULADOR DE AUTOMATO DE PILHA \n";
    cout << " Linguagem: a^n b^n \n";
    cout << "================================\n";

    while(true) {

        cout << "\nDigite uma palavra: ";
        cin >> entrada;

        if(ap.processar(entrada))
            cout << "\nPALAVRA ACEITA\n";
        else
            cout << "\nPALAVRA REJEITADA\n";

        char opcao;

        cout << "\nTestar outra palavra? (s/n): ";
        cin >> opcao;

        if(opcao != 's' && opcao != 'S')
            break;
    }

    return 0;
}