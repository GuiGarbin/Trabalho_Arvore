#include <iostream>
#include <string>
#include <sstream>
#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <algorithm>

struct Arvore {
    std::string palavra;
    int quantidade;
    Arvore* esquerda;
    Arvore* direita;
    Arvore(const std::string& val) : palavra(val), quantidade(1), esquerda(nullptr), direita(nullptr) {}
};

std::string normalizar(const std::string& palavra) {
    std::string resultado;
    for (char c : palavra) {
        unsigned char ch = static_cast<unsigned char>(c);
        switch (ch) {
        case 192: case 193: case 194: case 195: case 196: case 197:
        case 224: case 225: case 226: case 227: case 228: case 229:
            resultado += 'a'; break;
        case 200: case 201: case 202: case 203:
        case 232: case 233: case 234: case 235:
            resultado += 'e'; break;
        case 204: case 205: case 206: case 207:
        case 236: case 237: case 238: case 239:
            resultado += 'i'; break;
        case 210: case 211: case 212: case 213: case 214: case 216:
        case 242: case 243: case 244: case 245: case 246: case 248:
            resultado += 'o'; break;
        case 217: case 218: case 219: case 220:
        case 249: case 250: case 251: case 252:
            resultado += 'u'; break;
        case 199: case 231:
            resultado += 'c'; break;
        default:
            resultado += std::tolower(ch);
        }
    }
    return resultado;
}

class ArvoreBinaria {
public: //funcao publica, unica a ser chamada
    ArvoreBinaria() : raiz(nullptr) {}

    void insere(const std::string& val) {
        raiz = insereRec(raiz, val);
    }

    int consulta(const std::string& val) const {
        return consultaRec(raiz, val);
    }

    void remove(const std::string& val) {
        raiz = removeRec(raiz, val);
    }

    int conta() const {
        return contaDistintasRec(raiz);
    }

    int contaOcorrencias() const {
        return contaOcorrenciasRec(raiz);
    }

    void exibePalavras(bool inversa = false) const {
        if (!inversa)
            exibePalavrasRec(raiz);
        else
            exibePalavrasRecInversa(raiz);
        std::cout << std::endl;
    }

    void exibePalavrasLetra(char letra, bool inversa = false) const {
        if (!inversa)
            exibePalavrasRec(raiz);
        else
            exibePalavrasRecInversa(raiz);
        std::cout << std::endl;
    }

    void maiorNroOcorrenciasTodas() const {
        int maxQtd = 0;
        encontraMaxOcorrencias(raiz, maxQtd);
        if (maxQtd == 0) {
            std::cout << "Nenhuma palavra encontrada.\n";
            return;
        }
        std::cout << "Palavra(s) mais frequente(s) (" << maxQtd << "): ";
        exibePalavrasComOcorrencias(raiz, maxQtd);
        std::cout << std::endl;
    }


    void umaOcorrencia() const {
        umaOcorrenciaRec(raiz);
        std::cout << std::endl;
    }

    //inicio das funcoes recursivas, que não são chamadas diretamente
private:
    Arvore* raiz;

    // insere uma palavra na árvore de forma recursiva
    Arvore* insereRec(Arvore* no, const std::string& val) {
        if (no == nullptr)
            return new Arvore(val);
        if (val < no->palavra)
            no->esquerda = insereRec(no->esquerda, val);
        else if (val > no->palavra)
            no->direita = insereRec(no->direita, val);
        else
            no->quantidade++;
        return no;
    }

    // busca uma palavra na árvore e retorna a quantidade de ocorrências
    int consultaRec(Arvore* no, const std::string& val) const {
        if (no == nullptr)
            return 0;
        if (val < no->palavra)
            return consultaRec(no->esquerda, val);
        else if (val > no->palavra)
            return consultaRec(no->direita, val);
        else
            return no->quantidade;
    }

    // remove um nó da árvore 
    Arvore* removeRec(Arvore* no, const std::string& val) {
        if (no == nullptr)
            return no;
        if (val < no->palavra) {
            no->esquerda = removeRec(no->esquerda, val);
        }
        else if (val > no->palavra) {
            no->direita = removeRec(no->direita, val);
        }
        else {
            if (no->esquerda == nullptr) {
                Arvore* temp = no->direita;
                delete no;
                return temp;
            }
            else if (no->direita == nullptr) {
                Arvore* temp = no->esquerda;
                delete no;
                return temp;
            }
            Arvore* temp = minValueNode(no->direita);
            no->palavra = temp->palavra;
            no->quantidade = temp->quantidade;
            no->direita = removeRec(no->direita, temp->palavra);
        }
        return no;
    }

    // retorna o nó com o menor valor na subárvore
    Arvore* minValueNode(Arvore* node) {
        Arvore* current = node;
        while (current && current->esquerda != nullptr)
            current = current->esquerda;
        return current;
    }


    // conta o número de palavras diferentes na árvore
    int contaDistintasRec(Arvore* no) const {
        if (no == nullptr)
            return 0;
        return 1 + contaDistintasRec(no->esquerda) + contaDistintasRec(no->direita);
    }


    // soma o total de ocorrências de todas as palavras na árvore
    int contaOcorrenciasRec(Arvore* no) const {
        if (no == nullptr)
            return 0;
        return no->quantidade + contaOcorrenciasRec(no->esquerda) + contaOcorrenciasRec(no->direita);
    }


    // exibe as palavras em ordem alfabética
    void exibePalavrasRec(Arvore* no) const {
        if (no != nullptr) {
            exibePalavrasRec(no->esquerda);
            std::cout << no->palavra << " (" << no->quantidade << ") ";
            exibePalavrasRec(no->direita);
        }
    }


    // exibe as palavras em ordem alfabética inversa
    void exibePalavrasRecInversa(Arvore* no) const {
        if (no != nullptr) {
            exibePalavrasRecInversa(no->direita);
            std::cout << no->palavra << " (" << no->quantidade << ") ";
            exibePalavrasRecInversa(no->esquerda);
        }
    }


    // encontra o maior número de ocorrências na árvore
    void encontraMaxOcorrencias(Arvore* no, int& maxQtd) const {
        if (no == nullptr) return;
        if (no->quantidade > maxQtd)
            maxQtd = no->quantidade;
        encontraMaxOcorrencias(no->esquerda, maxQtd);
        encontraMaxOcorrencias(no->direita, maxQtd);
    }

    // exibe todas as palavras que possuem o maior número de ocorrências
    void exibePalavrasComOcorrencias(Arvore* no, int maxQtd) const {
        if (no == nullptr) return;
        exibePalavrasComOcorrencias(no->esquerda, maxQtd);
        if (no->quantidade == maxQtd)
            std::cout << no->palavra << " ";
        exibePalavrasComOcorrencias(no->direita, maxQtd);
    }

    // exibe as palavras que possuem apenas uma ocorrência
    void umaOcorrenciaRec(Arvore* no) const {
        if (no == nullptr) return;
        umaOcorrenciaRec(no->esquerda);
        if (no->quantidade == 1)
            std::cout << no->palavra << " ";
        umaOcorrenciaRec(no->direita);
    }
};

int indiceLetra(char c) {
    c = std::tolower(static_cast<unsigned char>(c));
    if (c >= 'a' && c <= 'z')
        return c - 'a';
    return -1;
}

const int TAM_ALFABETO = 26;

void exibePalavrasLetra(ArvoreBinaria arvores[], char letra, bool inversa = false) {
    int idx = indiceLetra(letra);
    if (idx == -1) {
        std::cout << "Letra invalida.\n";
        return;
    }
    std::cout << "Palavras comecando com '" << char(std::tolower(letra)) << "': ";
    arvores[idx].exibePalavras(inversa);
}

/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////

void menu() {
    ArvoreBinaria arvores[TAM_ALFABETO];
    int opcao;
    std::string texto, palavra;
    char letra;

    do {
        std::cout << "\n--- MENU ---\n";
        std::cout << "1. INSERE texto\n";
        std::cout << "2. EXIBE_PALAVRAS (A-Z)\n";
        std::cout << "3. CONSULTA palavra\n";
        std::cout << "4. REMOVE palavra\n";
        std::cout << "5. CONTA (palavras distintas)\n";
        std::cout << "6. CONTA_OCORRENCIAS (total de ocorrencias)\n";
        std::cout << "7. EXIBE_PALAVRAS_LETRA\n";
        std::cout << "8. MAIOR_NRO_OCORRENCIAS\n";
        std::cout << "9. UMA_OCORRENCIA\n";
        std::cout << "10. EXIBE_PALAVRAS (Z-A)\n";
        std::cout << "0. Sair\n";
        std::cout << "Escolha uma opcao: ";
        std::cin >> opcao;
        std::cin.ignore();

        switch (opcao) {
        case 1:
            std::cout << "Digite um texto: ";
            std::getline(std::cin, texto);
            {
                std::istringstream iss(texto);
                while (iss >> palavra) {
                    std::string palavraNorm = normalizar(palavra);
                    int idx = indiceLetra(palavraNorm[0]);
                    if (idx != -1) {
                        arvores[idx].insere(palavraNorm);
                    }
                }
            }
            break;
        case 2:
            for (int i = 0; i < TAM_ALFABETO; ++i) {
                std::cout << char('A' + i) << ": ";
                arvores[i].exibePalavras();
            }
            break;
        case 3:
            std::cout << "Digite a palavra para consultar: ";
            std::cin >> palavra;
            {
                std::string palavraNorm = normalizar(palavra);
                int idx = indiceLetra(palavraNorm[0]);
                if (idx != -1) {
                    int qtd = arvores[idx].consulta(palavraNorm);
                    std::cout << "Ocorrencias de \"" << palavraNorm << "\": " << qtd << std::endl;
                }
                else {
                    std::cout << "Palavra invalida.\n";
                }
            }
            break;
        case 4:
            std::cout << "Digite a palavra para remover: ";
            std::cin >> palavra;
            {
                std::string palavraNorm = normalizar(palavra);
                int idx = indiceLetra(palavraNorm[0]);
                if (idx != -1) {
                    arvores[idx].remove(palavraNorm);
                    std::cout << "Remocao realizada.\n";
                }
                else {
                    std::cout << "Palavra invalida.\n";
                }
            }
            break;
        case 5:
        {
            int totalDistintas = 0;
            for (int i = 0; i < TAM_ALFABETO; ++i)
                totalDistintas += arvores[i].conta();
            std::cout << "Total de palavras distintas: " << totalDistintas << std::endl;
        }
        break;
        case 6:
        {
            int totalOcorrencias = 0;
            for (int i = 0; i < TAM_ALFABETO; ++i)
                totalOcorrencias += arvores[i].contaOcorrencias();
            std::cout << "Total de ocorrencias: " << totalOcorrencias << std::endl;
        }
        break;
        case 7:
            std::cout << "Digite a letra: ";
            std::cin >> letra;
            exibePalavrasLetra(arvores, letra);
            break;
        case 8:
        {
            int maxQtd = 0;
            for (int i = 0; i < TAM_ALFABETO; ++i) {
                arvores[i].maiorNroOcorrenciasTodas();
            }
        }
        break;

        case 9:
            std::cout << "Palavras com apenas uma ocorrencia: ";
            for (int i = 0; i < TAM_ALFABETO; ++i)
                arvores[i].umaOcorrencia();
            std::cout << std::endl;
            break;
        case 10:
            for (int i = TAM_ALFABETO - 1; i >= 0; --i) {
                std::cout << char('A' + i) << ": ";
                arvores[i].exibePalavras(true);
            }
            break;
        case 0:
            std::cout << "Saindo...\n";
            break;
        default:
            std::cout << "Opcao invalida!\n";
        }
    } while (opcao != 0);
}


/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////


int main() {
    menu();
    return 0;
}
