#include <iostream>
#include <string>
#include <iomanip>
#include <clocale>
#include <ctime>

#define CAPACIDADE_FILA 10
#define CAPACIDADE_PILHA 20

typedef struct ingresso {
    std::string filme;
    std::string horario;
    float preco;
    int sala;
} Ingresso;

typedef struct fila {
    int array[CAPACIDADE_FILA];
    int frente;
    int tras;
    int tamanho;
} Fila;

typedef struct pilha {
    Ingresso array[CAPACIDADE_PILHA];
    int topo;
} Pilha;

void enfileira(Fila& filaClientes, int id);
int desenfileira(Fila* filaClientes);
void empilha(Pilha* pilhaIngressos, const Ingresso& ingressoItem);
Ingresso desempilha(Pilha* pilhaIngressos);
void exibirFilaClientes(const Fila& filaClientes);
void exibirPilhaIngressos(const Pilha& pilhaIngressos);
void buscarIngressoPilha(const Pilha& pilhaIngressos, const Ingresso& ingressoCliente);
void buscarClienteFila(const Fila& filaClientes, int id);

int main() {
    setlocale(LC_ALL, "");
    srand(time(NULL));

    Fila filaClientes;
    filaClientes.frente = 0;
    filaClientes.tras = 0;
    filaClientes.tamanho = 0;

    Pilha pilhaIngressos;
    pilhaIngressos.topo = -1;

    int id = 1;
    int idTemp;

    // Dados ingressos
    std::string filmes[4] = { "Matrix", "Senhor dos Anéis", "Oppenheimer", "Barbie" };
    std::string horarios[4] = { "18:30", "20:00", "21:30", "22:00" };
    float precos[4] = { 45.00, 50.00, 55.00, 40.00 };
    int salas[4] = { 10, 25, 30, 45 };

    // Preencher os ingressos com os dados
    for (int i = 0; i < CAPACIDADE_PILHA; i++) {
        int randNum = rand() % 4;
        Ingresso ingressoX;

        ingressoX.filme = filmes[randNum];
        ingressoX.horario = horarios[randNum];
        ingressoX.preco = precos[randNum];
        ingressoX.sala = salas[randNum];
        empilha(&pilhaIngressos, ingressoX);
    }

    while (true) {
        std::cout << "============= CINEMA CINECAPI ==============" << std::endl;
        std::cout << "|  " << std::setw(2) << std::left << 1 << " | " << std::setw(35) << std::left << "Cadastrar cliente" << "|\n";
        std::cout << "|  " << std::setw(2) << std::left << 2 << " | " << std::setw(35) << std::left << "Comprar ingresso" << "|\n";
        std::cout << "|  " << std::setw(2) << std::left << 3 << " | " << std::setw(35) << std::left << "Buscar ingresso na pilha" << "|\n";
        std::cout << "|  " << std::setw(2) << std::left << 4 << " | " << std::setw(35) << std::left << "Buscar cliente na fila" << "|\n";
        std::cout << "|  " << std::setw(2) << std::left << 5 << " | " << std::setw(35) << std::left << "Exibir fila de clientes" << "|\n";
        std::cout << "|  " << std::setw(2) << std::left << 6 << " | " << std::setw(35) << std::left << "Exibir pilha de ingressos" << "|\n";
        std::cout << "|  " << std::setw(2) << std::left << 7 << " | " << std::setw(35) << std::left << "Sair" << "|\n";
        std::cout << "============================================" << std::endl;

        int escolha;

        std::cout << "Digite a opção desejada: ";
        std::cin >> escolha;
        std::cout << std::endl;

        if (escolha == 1) {
            enfileira(filaClientes, id);
            std::cout << "Cliente id: " << id << " entrou na fila." << std::endl;
            id++;
        }
        else if (escolha == 2) {
            if (filaClientes.tamanho > 0) {
                int clienteRemovidoFila = desenfileira(&filaClientes);
                Ingresso ingressoRemovido = desempilha(&pilhaIngressos);

                std::cout << "Cliente id: " << clienteRemovidoFila << " saiu da fila e recebeu o ingresso: " << std::endl;
                std::cout << "Filme: " << ingressoRemovido.filme << std::endl;
                std::cout << "Horário: " << ingressoRemovido.horario << std::endl;
                std::cout << "Preço: R$" << ingressoRemovido.preco << std::endl;
                std::cout << "Sala: " << ingressoRemovido.sala << std::endl;
                std::cout << std::endl;
            }
            else {
                std::cout << "Não há ninguem na fila" << std::endl;
            }
        }
        else if (escolha == 3) {
            Ingresso ingressoCliente;

            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Nome do filme: ";
            std::getline(std::cin, ingressoCliente.filme);

            std::cout << "Horário: ";
            std::getline(std::cin, ingressoCliente.horario);

            std::cout << "Preço: ";
            std::cin >> ingressoCliente.preco;
            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Preço inválido. Voltando ao menu.\n";
                continue; // volta ao menu principal
            }

            std::cout << "Sala: ";
            std::cin >> ingressoCliente.sala;
            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Sala inválida. Voltando ao menu.\n";
                continue; // volta ao menu principal
            }

            // limpa buffer antes de buscar
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            buscarIngressoPilha(pilhaIngressos, ingressoCliente);
        }
        else if (escolha == 4) {
            std::cout << "Insira o id do cliente: ";
            std::cin >> idTemp;

            if (std::cin.fail()) {  // chcar por entrada inválida
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // descarta entrada inválida
                std::cout << "ID inválido. Voltando ao menu.\n";
                continue; // volta ao menu principal
            }
            
            buscarClienteFila(filaClientes, idTemp);
        }
        else if (escolha == 5) {
            exibirFilaClientes(filaClientes);
        }
        else if (escolha == 6) {
            exibirPilhaIngressos(pilhaIngressos);
        }
        else if (escolha == 7) {
            return 1;
        }
        else {
            std::cout << "Escolha inválida" << std::endl;
            break;
        }
    } std::cout << std::endl;

    return 0;
}

void enfileira(Fila& filaClientes, int id) {
    if (filaClientes.tamanho == CAPACIDADE_FILA) { // Checar se a fila esta cheia
        std::cout << "Fila cheia, não é possivel adicionar mais clientes." << std::endl;
        return;
    }

    filaClientes.tras = (filaClientes.tras + 1) % CAPACIDADE_FILA;
    filaClientes.array[filaClientes.tras] = id;
    filaClientes.tamanho += 1;

    if (filaClientes.tamanho == 1) {
        filaClientes.frente = filaClientes.tras;
    }
}

int desenfileira(Fila* filaClientes) {
    if (filaClientes->tamanho == 0) {
        std::cout << "Fila vazia, não tem clientes para remover." << std::endl;
        return -1;
    }

    int idRemovido = filaClientes->array[filaClientes->frente];

    filaClientes->frente = (filaClientes->frente + 1) % CAPACIDADE_FILA;
    filaClientes->tamanho -= 1;

    return idRemovido;
}

void empilha(Pilha* pilhaIngressos, const Ingresso& ingressoItem) {
    if (pilhaIngressos->topo == CAPACIDADE_PILHA - 1) {
        std::cout << "A pilha esta cheia, não é possivel adicionar mais ingressos." << std::endl;
        return;
    }

    pilhaIngressos->topo += 1;
    pilhaIngressos->array[pilhaIngressos->topo] = ingressoItem;
}

Ingresso desempilha(Pilha* pilhaIngressos) {
    if (pilhaIngressos->topo == -1) {
        std::cout << "A pilha esta vazia, não é possivel remover ingressos." << std::endl;
        Ingresso ingressoVazio = {};
        return ingressoVazio;
    }

    Ingresso ingressoRemovido = pilhaIngressos->array[pilhaIngressos->topo];

    pilhaIngressos->topo -= 1;

    return ingressoRemovido;
}

void exibirFilaClientes(const Fila& filaClientes) {
    if (filaClientes.tamanho == 0) {
        std::cout << "Não tem clientes na fila!" << std::endl;
        return;
    }

    std::cout << "Fila: ";

    int count = 0;
    int frenteTemp = filaClientes.frente;
    while (count < filaClientes.tamanho) {
        std::cout << "[" << filaClientes.array[frenteTemp] << "]";
        frenteTemp = (frenteTemp + 1) % CAPACIDADE_FILA; // avança sem mod frente real
        count++;
    }

    std::cout << std::endl;
}

void exibirPilhaIngressos(const Pilha& pilhaIngressos) {
    int tamanhoPilha = pilhaIngressos.topo + 1;

    std::cout << "Número de ingressos disponíveis: " << tamanhoPilha << std::endl;

    if (tamanhoPilha <= 0) {
        std::cout << "Pilha de ingressos está vazia" << std::endl;
        return;
    }

    std::cout << "Pilha:" << std::endl;

    int i = pilhaIngressos.topo; // começa topo

    while (i >= 0) { // percorre até base pilha
        const Ingresso& iTemp = pilhaIngressos.array[i];

        std::cout << "  Filme: " << iTemp.filme << std::endl;
        std::cout << "  Horário: " << iTemp.horario << std::endl;
        std::cout << "  Preço: R$" << iTemp.preco << std::endl;
        std::cout << "  Sala: " << iTemp.sala << std::endl;
        std::cout << "------------------------" << std::endl;

        i--; // desce nível na pilha
    }
}

void buscarIngressoPilha(const Pilha& pilhaIngressos, const Ingresso& ingressoCliente) {
    int i = 0;
    bool encontrado = false;

    while (i <= pilhaIngressos.topo) {
        Ingresso iTemp = pilhaIngressos.array[i];

        if (iTemp.filme == ingressoCliente.filme &&
            iTemp.horario == ingressoCliente.horario &&
            iTemp.preco == ingressoCliente.preco &&
            iTemp.sala == ingressoCliente.sala) {

            std::cout << "Ingresso encontrado:" << std::endl;
            std::cout << "  Filme: " << iTemp.filme << std::endl;
            std::cout << "  Horário: " << iTemp.horario << std::endl;
            std::cout << "  Preço: R$" << iTemp.preco << std::endl;
            std::cout << "  Sala: " << iTemp.sala << std::endl;
            std::cout << "------------------------" << std::endl;
            encontrado = true;
            break; // achou sai
        }

        i++;
    }

    if (!encontrado) {
        std::cout << "Ingresso não encontrado." << std::endl;
    }
}

void buscarClienteFila(const Fila& filaClientes, int id) {
    if (filaClientes.tamanho == 0) {
        std::cout << "Não é possível buscar na fila porque não tem clientes nela" << std::endl;
        return;
    }

    bool encontrado = false;
    int count = 0;
    int frenteTemp = filaClientes.frente;

    while (count < filaClientes.tamanho) {
        if (filaClientes.array[frenteTemp] == id) {
            std::cout << "Cliente " << id << " encontrado na posição " << count << " da fila" << std::endl;
            encontrado = true;
            break;
        }

        frenteTemp = (frenteTemp + 1) % CAPACIDADE_FILA;
        count++;
    }

    if (!encontrado) {
        std::cout << "Cliente não encontrado na fila" << std::endl;
    }
}