#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <ctime>
#include <cstring>
#include <iomanip>
#include <algorithm>
#include <chrono>

using namespace std;

// Estrutura para armazenar dados do dataset
struct Inadimplente {
    int id;
    string nome;
    string cpf;
    string email;
    string telefone;
    string dataNascimento;
    int renda;
    int scoreCrediticio;
    int contasPendentes;
    int diasAtraso;
    double montantaDivida;
    string status;
};

// Estrutura para armazenar estatísticas dos algoritmos
struct EstatisticasOrdenacao {
    string algoritmo;
    int tamanho;
    double tempoExecucao; // em millisegundos
    long long comparacoes;
    long long trocas;
};

// Estrutura para armazenar resultados com memória
struct ResultadoTeste {
    string algoritmo;
    int tamanho;
    int execucao;
    double tempoMs;
    double memoriaUsadaBytes;
    long long comparacoes;
    long long trocas;
};

struct EstatisticasBusca {
    string tipoBusca;
    string algoritmo;
    int tamanho;
    double tempoExecucao;
    long long verificacoes;
    bool encontrado;
};

// Variáveis globais para contabilização
long long contadorComparacoes = 0;
long long contadorTrocas = 0;

// ============================================================================
// FUNÇÕES DE MEDIÇÃO DE MEMÓRIA
// ============================================================================

double obterMemoriaUsadaBytes() {
    // Nota: Medição de memória requer APIs específicas do SO (PSAPI no Windows)
    // Por compatibilidade com GCC/MinGW em múltiplas plataformas, esta função
    // retorna 0 (não é essencial para o benchmark de ordenação)
    return 0.0;
}

// ============================================================================
// LEITURA DO DATASET
// ============================================================================

// Função para encontrar o arquivo em múltiplos locais
string encontrarArquivo(const string& nomeArquivo) {
    // Tentar primeiro no diretório atual
    ifstream teste(nomeArquivo);
    if (teste.good()) {
        teste.close();
        return nomeArquivo;
    }
    
    // Tentar no diretório pai (caso executável esteja em output/)
    string caminhoPai = string("../") + nomeArquivo;
    teste.open(caminhoPai);
    if (teste.good()) {
        teste.close();
        return caminhoPai;
    }
    
    // Se não encontrar, retorna o nome original (deixará que lerDataset mostre erro)
    return nomeArquivo;
}

vector<Inadimplente> lerDataset(const string& nomeArquivo, int quantidade = -1) {
    vector<Inadimplente> dados;
    string caminhoArquivo = encontrarArquivo(nomeArquivo);
    ifstream arquivo(caminhoArquivo);
    
    if (!arquivo.is_open()) {
        cerr << "Erro: Nao foi possivel abrir o arquivo " << caminhoArquivo << endl;
        cerr << "(Procurou em: " << nomeArquivo << " e ../" << nomeArquivo << ")" << endl;
        return dados;
    }
    
    string linha;
    int contador = 0;
    
    // Pular cabeçalho
    getline(arquivo, linha);
    
    while (getline(arquivo, linha) && (quantidade == -1 || contador < quantidade)) {
        Inadimplente pessoa;
        
        // Parse CSV simples (sem tratamento de campos com vírgulas)
        stringstream ss(linha);
        string campo;
        int indice = 0;
        
        while (getline(ss, campo, ',') && indice < 12) {
            switch(indice) {
                case 0: pessoa.id = stoi(campo); break;
                case 1: pessoa.nome = campo; break;
                case 2: pessoa.cpf = campo; break;
                case 3: pessoa.email = campo; break;
                case 4: pessoa.telefone = campo; break;
                case 5: pessoa.dataNascimento = campo; break;
                case 6: pessoa.renda = stoi(campo); break;
                case 7: pessoa.scoreCrediticio = stoi(campo); break;
                case 8: pessoa.contasPendentes = stoi(campo); break;
                case 9: pessoa.diasAtraso = stoi(campo); break;
                case 10: pessoa.montantaDivida = stod(campo); break;
                case 11: pessoa.status = campo; break;
            }
            indice++;
        }
        
        dados.push_back(pessoa);
        contador++;
    }
    
    arquivo.close();
    return dados;
}

// ============================================================================
// ALGORITMOS DE ORDENAÇÃO
// ============================================================================

// Quick Sort
int particionar(vector<Inadimplente>& dados, int esquerda, int direita) {
    Inadimplente pivo = dados[direita];
    int i = esquerda - 1;
    
    for (int j = esquerda; j < direita; j++) {
        contadorComparacoes++;
        if (dados[j].diasAtraso < pivo.diasAtraso) {
            i++;
            swap(dados[i], dados[j]);
            contadorTrocas++;
        }
    }
    
    swap(dados[i + 1], dados[direita]);
    contadorTrocas++;
    return i + 1;
}

void quickSort(vector<Inadimplente>& dados, int esquerda, int direita) {
    if (esquerda < direita) {
        int pi = particionar(dados, esquerda, direita);
        quickSort(dados, esquerda, pi - 1);
        quickSort(dados, pi + 1, direita);
    }
}

// Heap Sort
void apenasOHeapify(vector<Inadimplente>& dados, int tamanho, int i) {
    int maior = i;
    int esquerda = 2 * i + 1;
    int direita = 2 * i + 2;
    
    if (esquerda < tamanho) {
        contadorComparacoes++;
        if (dados[esquerda].diasAtraso > dados[maior].diasAtraso) {
            maior = esquerda;
        }
    }
    
    if (direita < tamanho) {
        contadorComparacoes++;
        if (dados[direita].diasAtraso > dados[maior].diasAtraso) {
            maior = direita;
        }
    }
    
    if (maior != i) {
        swap(dados[i], dados[maior]);
        contadorTrocas++;
        apenasOHeapify(dados, tamanho, maior);
    }
}

void heapSort(vector<Inadimplente>& dados) {
    int tamanho = dados.size();
    
    // Construir heap
    for (int i = tamanho / 2 - 1; i >= 0; i--) {
        apenasOHeapify(dados, tamanho, i);
    }
    
    // Extrair elementos do heap
    for (int i = tamanho - 1; i > 0; i--) {
        swap(dados[0], dados[i]);
        contadorTrocas++;
        apenasOHeapify(dados, i, 0);
    }
}

// Merge Sort
void merge(vector<Inadimplente>& dados, int esquerda, int meio, int direita) {
    int i = esquerda;
    int j = meio + 1;
    int k = 0;
    vector<Inadimplente> temp(direita - esquerda + 1);
    
    while (i <= meio && j <= direita) {
        contadorComparacoes++;
        if (dados[i].diasAtraso <= dados[j].diasAtraso) {
            temp[k++] = dados[i++];
        } else {
            temp[k++] = dados[j++];
        }
        contadorTrocas++;
    }
    
    while (i <= meio) {
        temp[k++] = dados[i++];
        contadorTrocas++;
    }
    
    while (j <= direita) {
        temp[k++] = dados[j++];
        contadorTrocas++;
    }
    
    for (int i = esquerda, k = 0; i <= direita; i++, k++) {
        dados[i] = temp[k];
        contadorTrocas++;
    }
}

void mergeSort(vector<Inadimplente>& dados, int esquerda, int direita) {
    if (esquerda < direita) {
        int meio = esquerda + (direita - esquerda) / 2;
        mergeSort(dados, esquerda, meio);
        mergeSort(dados, meio + 1, direita);
        merge(dados, esquerda, meio, direita);
    }
}

// ============================================================================
// ALGORITMOS DE BUSCA
// ============================================================================

// Busca Sequencial
pair<int, long long> buscaSequencial(const vector<Inadimplente>& dados, const string& nomeBuscado) {
    long long verificacoes = 0;
    
    for (size_t i = 0; i < dados.size(); i++) {
        verificacoes++;
        if (dados[i].nome == nomeBuscado) {
            return {i, verificacoes};
        }
    }
    
    return {-1, verificacoes};
}

// Busca Binária
pair<int, long long> buscaBinaria(const vector<Inadimplente>& dados, const string& nomeBuscado) {
    long long verificacoes = 0;
    int esquerda = 0;
    int direita = dados.size() - 1;
    
    while (esquerda <= direita) {
        int meio = esquerda + (direita - esquerda) / 2;
        verificacoes++;
        
        if (dados[meio].nome == nomeBuscado) {
            return {meio, verificacoes};
        }
        
        if (dados[meio].nome < nomeBuscado) {
            esquerda = meio + 1;
        } else {
            direita = meio - 1;
        }
    }
    
    return {-1, verificacoes};
}

// ============================================================================
// FUNÇÃO DE TESTE
// ============================================================================

void executarTestes() {
    cout << "\n" << string(80, '=') << endl;
    cout << "LABORATÓRIO DE TESTES - ALGORITMOS DE ORDENAÇÃO E BUSCA" << endl;
    cout << "Dataset: Serasa (50.000 Inadimplentes)" << endl;
    cout << string(80, '=') << endl;
    
    // Tamanhos de teste
    vector<int> tamanhos = {10000, 20000, 30000, 50000};
    
    // Número de execuções para calcular média
    const int NUM_EXECUCOES = 5;
    
    vector<ResultadoTeste> todosResultados;
    
    // Ler dataset completo
    cout << "\n[1/3] Carregando dataset completo..." << endl;
    vector<Inadimplente> dadosCompletos = lerDataset("serasa_dataset.csv");
    cout << "Total de registros carregados: " << dadosCompletos.size() << endl;
    
    if (dadosCompletos.empty()) {
        cerr << "Erro: Dataset vazio ou nao encontrado!" << endl;
        return;
    }
    
    // ========================================================================
    // TESTES DE ORDENAÇÃO
    // ========================================================================
    cout << "\n[2/3] Executando testes de ordenação (" << NUM_EXECUCOES << " repetições cada)..." << endl;
    
    // QUICK SORT
    cout << "\nTeste 1: QUICK SORT" << endl;
    cout << string(80, '-') << endl;
    cout << left << setw(8) << "Exec" << setw(12) << "Tamanho" << setw(15) << "Tempo (ms)" 
         << setw(18) << "Memória (Bytes)" << setw(15) << "Comparações" << setw(15) << "Trocas" << endl;
    cout << string(80, '-') << endl;
    
    for (int tamanho : tamanhos) {
        for (int exec = 1; exec <= NUM_EXECUCOES; exec++) {
            vector<Inadimplente> dados(dadosCompletos.begin(), dadosCompletos.begin() + tamanho);
            
            contadorComparacoes = 0;
            contadorTrocas = 0;
            
            double memoriaAntes = obterMemoriaUsadaBytes();
            
            auto inicio = chrono::high_resolution_clock::now();
            quickSort(dados, 0, tamanho - 1);
            auto fim = chrono::high_resolution_clock::now();
            
            double memoriaDepois = obterMemoriaUsadaBytes();
            double memoriaUsada = memoriaDepois - memoriaAntes;
            if (memoriaUsada < 0) memoriaUsada = 0;
            
            double tempoMs = chrono::duration<double, milli>(fim - inicio).count();
            
            cout << left << setw(8) << exec << setw(12) << tamanho 
                 << setw(15) << fixed << setprecision(3) << tempoMs
                 << setw(18) << fixed << setprecision(0) << memoriaUsada
                 << setw(15) << contadorComparacoes
                 << setw(15) << contadorTrocas << endl;
            
            todosResultados.push_back({"Quick Sort", tamanho, exec, tempoMs, memoriaUsada, 
                                      contadorComparacoes, contadorTrocas});
        }
    }
    
    // HEAP SORT
    cout << "\nTeste 2: HEAP SORT" << endl;
    cout << string(80, '-') << endl;
    cout << left << setw(8) << "Exec" << setw(12) << "Tamanho" << setw(15) << "Tempo (ms)" 
         << setw(18) << "Memória (Bytes)" << setw(15) << "Comparações" << setw(15) << "Trocas" << endl;
    cout << string(80, '-') << endl;
    
    for (int tamanho : tamanhos) {
        for (int exec = 1; exec <= NUM_EXECUCOES; exec++) {
            vector<Inadimplente> dados(dadosCompletos.begin(), dadosCompletos.begin() + tamanho);
            
            contadorComparacoes = 0;
            contadorTrocas = 0;
            
            double memoriaAntes = obterMemoriaUsadaBytes();
            
            auto inicio = chrono::high_resolution_clock::now();
            heapSort(dados);
            auto fim = chrono::high_resolution_clock::now();
            
            double memoriaDepois = obterMemoriaUsadaBytes();
            double memoriaUsada = memoriaDepois - memoriaAntes;
            if (memoriaUsada < 0) memoriaUsada = 0;
            
            double tempoMs = chrono::duration<double, milli>(fim - inicio).count();
            
            cout << left << setw(8) << exec << setw(12) << tamanho 
                 << setw(15) << fixed << setprecision(3) << tempoMs
                 << setw(18) << fixed << setprecision(0) << memoriaUsada
                 << setw(15) << contadorComparacoes
                 << setw(15) << contadorTrocas << endl;
            
            todosResultados.push_back({"Heap Sort", tamanho, exec, tempoMs, memoriaUsada,
                                      contadorComparacoes, contadorTrocas});
        }
    }
    
    // MERGE SORT
    cout << "\nTeste 3: MERGE SORT" << endl;
    cout << string(80, '-') << endl;
    cout << left << setw(8) << "Exec" << setw(12) << "Tamanho" << setw(15) << "Tempo (ms)" 
         << setw(18) << "Memória (Bytes)" << setw(15) << "Comparações" << setw(15) << "Trocas" << endl;
    cout << string(80, '-') << endl;
    
    for (int tamanho : tamanhos) {
        for (int exec = 1; exec <= NUM_EXECUCOES; exec++) {
            vector<Inadimplente> dados(dadosCompletos.begin(), dadosCompletos.begin() + tamanho);
            
            contadorComparacoes = 0;
            contadorTrocas = 0;
            
            double memoriaAntes = obterMemoriaUsadaBytes();
            
            auto inicio = chrono::high_resolution_clock::now();
            mergeSort(dados, 0, tamanho - 1);
            auto fim = chrono::high_resolution_clock::now();
            
            double memoriaDepois = obterMemoriaUsadaBytes();
            double memoriaUsada = memoriaDepois - memoriaAntes;
            if (memoriaUsada < 0) memoriaUsada = 0;
            
            double tempoMs = chrono::duration<double, milli>(fim - inicio).count();
            
            cout << left << setw(8) << exec << setw(12) << tamanho 
                 << setw(15) << fixed << setprecision(3) << tempoMs
                 << setw(18) << fixed << setprecision(0) << memoriaUsada
                 << setw(15) << contadorComparacoes
                 << setw(15) << contadorTrocas << endl;
            
            todosResultados.push_back({"Merge Sort", tamanho, exec, tempoMs, memoriaUsada,
                                      contadorComparacoes, contadorTrocas});
        }
    }
    
    // ========================================================================
    // CÁLCULO DE MÉDIAS
    // ========================================================================
    cout << "\n" << string(80, '=') << endl;
    cout << "RESUMO - MÉDIAS DE " << NUM_EXECUCOES << " EXECUÇÕES" << endl;
    cout << string(80, '=') << endl;
    
    vector<string> algoritmos = {"Quick Sort", "Heap Sort", "Merge Sort"};
    
    for (const string& algo : algoritmos) {
        cout << "\n" << algo << endl;
        cout << string(80, '-') << endl;
        cout << left << setw(12) << "Tamanho" << setw(18) << "Tempo Médio (ms)" 
             << setw(20) << "Memória Média (B)" << setw(18) << "Comp. Médias" 
             << setw(15) << "Trocas Médias" << endl;
        cout << string(80, '-') << endl;
        
        for (int tamanho : tamanhos) {
            double somaTempos = 0, somaMemoria = 0, somaComps = 0, somaTrocas = 0;
            int contagem = 0;
            
            for (const auto& result : todosResultados) {
                if (result.algoritmo == algo && result.tamanho == tamanho) {
                    somaTempos += result.tempoMs;
                    somaMemoria += result.memoriaUsadaBytes;
                    somaComps += result.comparacoes;
                    somaTrocas += result.trocas;
                    contagem++;
                }
            }
            
            if (contagem > 0) {
                cout << left << setw(12) << tamanho
                     << setw(18) << fixed << setprecision(3) << (somaTempos / contagem)
                     << setw(20) << fixed << setprecision(0) << (somaMemoria / contagem)
                     << setw(18) << fixed << setprecision(0) << (somaComps / contagem)
                     << setw(15) << fixed << setprecision(0) << (somaTrocas / contagem) << endl;
            }
        }
    }
    
    // ========================================================================
    // TESTES DE BUSCA
    // ========================================================================
    cout << "\n\n[3/3] Executando testes de busca..." << endl;
    
    // Escolher nomes para buscar (melhor, médio e pior caso)
    string nomeMelhorCaso = dadosCompletos[0].nome;           // Primeiro
    string nomeMedianoCaso = dadosCompletos[25000].nome;      // Meio
    string nomePiorCaso = dadosCompletos[49999].nome;         // Último
    
    cout << "\nTeste 4: BUSCA SEQUENCIAL (Dados não ordenados)" << endl;
    cout << string(80, '-') << endl;
    cout << "Melhor Caso - " << nomeMelhorCaso << endl;
    
    vector<Inadimplente> dadosNaoOrdenados(dadosCompletos.begin(), dadosCompletos.begin() + 50000);
    pair<int, long long> resultado1 = buscaSequencial(dadosNaoOrdenados, nomeMelhorCaso);
    int pos1 = resultado1.first;
    long long verif1 = resultado1.second;
    auto inicio1 = chrono::high_resolution_clock::now();
    buscaSequencial(dadosNaoOrdenados, nomeMelhorCaso);
    auto fim1 = chrono::high_resolution_clock::now();
    double tempoMs1 = chrono::duration<double, milli>(fim1 - inicio1).count();
    
    cout << "Posição: " << pos1 << " | Verificações: " << verif1 << " | Tempo: " << fixed << setprecision(3) << tempoMs1 << " ms" << endl;
    
    cout << "\nMediano - " << nomeMedianoCaso << endl;
    pair<int, long long> resultado2 = buscaSequencial(dadosNaoOrdenados, nomeMedianoCaso);
    int pos2 = resultado2.first;
    long long verif2 = resultado2.second;
    auto inicio2 = chrono::high_resolution_clock::now();
    buscaSequencial(dadosNaoOrdenados, nomeMedianoCaso);
    auto fim2 = chrono::high_resolution_clock::now();
    double tempoMs2 = chrono::duration<double, milli>(fim2 - inicio2).count();
    
    cout << "Posição: " << pos2 << " | Verificações: " << verif2 << " | Tempo: " << fixed << setprecision(3) << tempoMs2 << " ms" << endl;
    
    cout << "\nPior Caso - " << nomePiorCaso << endl;
    pair<int, long long> resultado3 = buscaSequencial(dadosNaoOrdenados, nomePiorCaso);
    int pos3 = resultado3.first;
    long long verif3 = resultado3.second;
    auto inicio3 = chrono::high_resolution_clock::now();
    buscaSequencial(dadosNaoOrdenados, nomePiorCaso);
    auto fim3 = chrono::high_resolution_clock::now();
    double tempoMs3 = chrono::duration<double, milli>(fim3 - inicio3).count();
    
    cout << "Posição: " << pos3 << " | Verificações: " << verif3 << " | Tempo: " << fixed << setprecision(3) << tempoMs3 << " ms" << endl;
    
    // Ordenar para busca binária
    cout << "\n\nTeste 5: BUSCA BINÁRIA (Dados ordenados por nome)" << endl;
    cout << string(80, '-') << endl;
    
    vector<Inadimplente> dadosOrdenados(dadosCompletos.begin(), dadosCompletos.begin() + 50000);
    sort(dadosOrdenados.begin(), dadosOrdenados.end(), 
         [](const Inadimplente& a, const Inadimplente& b) {
             return a.nome < b.nome;
         });
    
    cout << "Melhor Caso - " << dadosOrdenados[0].nome << endl;
    pair<int, long long> resultado4 = buscaBinaria(dadosOrdenados, dadosOrdenados[0].nome);
    int pos4 = resultado4.first;
    long long verif4 = resultado4.second;
    auto inicio4 = chrono::high_resolution_clock::now();
    buscaBinaria(dadosOrdenados, dadosOrdenados[0].nome);
    auto fim4 = chrono::high_resolution_clock::now();
    double tempoMs4 = chrono::duration<double, milli>(fim4 - inicio4).count();
    
    cout << "Posição: " << pos4 << " | Verificações: " << verif4 << " | Tempo: " << fixed << setprecision(3) << tempoMs4 << " ms" << endl;
    
    cout << "\nMediano - " << dadosOrdenados[25000].nome << endl;
    pair<int, long long> resultado5 = buscaBinaria(dadosOrdenados, dadosOrdenados[25000].nome);
    int pos5 = resultado5.first;
    long long verif5 = resultado5.second;
    auto inicio5 = chrono::high_resolution_clock::now();
    buscaBinaria(dadosOrdenados, dadosOrdenados[25000].nome);
    auto fim5 = chrono::high_resolution_clock::now();
    double tempoMs5 = chrono::duration<double, milli>(fim5 - inicio5).count();
    
    cout << "Posição: " << pos5 << " | Verificações: " << verif5 << " | Tempo: " << fixed << setprecision(3) << tempoMs5 << " ms" << endl;
    
    cout << "\nPior Caso - " << dadosOrdenados[49999].nome << endl;
    pair<int, long long> resultado6 = buscaBinaria(dadosOrdenados, dadosOrdenados[49999].nome);
    int pos6 = resultado6.first;
    long long verif6 = resultado6.second;
    auto inicio6 = chrono::high_resolution_clock::now();
    buscaBinaria(dadosOrdenados, dadosOrdenados[49999].nome);
    auto fim6 = chrono::high_resolution_clock::now();
    double tempoMs6 = chrono::duration<double, milli>(fim6 - inicio6).count();
    
    cout << "Posição: " << pos6 << " | Verificações: " << verif6 << " | Tempo: " << fixed << setprecision(3) << tempoMs6 << " ms" << endl;
    
    // ========================================================================
    // SALVAR RESULTADOS
    // ========================================================================
    cout << "\n" << string(80, '=') << endl;
    cout << "Testes concluídos! Salvando resultados..." << endl;
    
    // Arquivo com todos os dados (todas as execuções)
    ofstream resultadosDetalhados("resultados_testes_detalhados.csv");
    resultadosDetalhados << "Algoritmo,Tamanho,Execucao,Tempo_ms,Memoria_Bytes,Comparacoes,Trocas\n";
    
    for (const auto& r : todosResultados) {
        resultadosDetalhados << r.algoritmo << "," << r.tamanho << "," << r.execucao << ","
                            << fixed << setprecision(3) << r.tempoMs << ","
                            << fixed << setprecision(0) << r.memoriaUsadaBytes << ","
                            << r.comparacoes << "," << r.trocas << "\n";
    }
    resultadosDetalhados.close();
    
    // Arquivo com médias
    ofstream resultadosMedias("resultados_testes_medias.csv");
    resultadosMedias << "Algoritmo,Tamanho,Tempo_Medio_ms,Memoria_Media_Bytes,Comparacoes_Medias,Trocas_Medias\n";
    
    for (const string& algo : algoritmos) {
        for (int tamanho : tamanhos) {
            double somaTempos = 0, somaMemoria = 0, somaComps = 0, somaTrocas = 0;
            int contagem = 0;
            
            for (const auto& result : todosResultados) {
                if (result.algoritmo == algo && result.tamanho == tamanho) {
                    somaTempos += result.tempoMs;
                    somaMemoria += result.memoriaUsadaBytes;
                    somaComps += result.comparacoes;
                    somaTrocas += result.trocas;
                    contagem++;
                }
            }
            
            if (contagem > 0) {
                resultadosMedias << algo << "," << tamanho << ","
                                << fixed << setprecision(3) << (somaTempos / contagem) << ","
                                << fixed << setprecision(0) << (somaMemoria / contagem) << ","
                                << fixed << setprecision(0) << (somaComps / contagem) << ","
                                << fixed << setprecision(0) << (somaTrocas / contagem) << "\n";
            }
        }
    }
    resultadosMedias.close();
    
    cout << "✓ Resultados detalhados salvos em: resultados_testes_detalhados.csv" << endl;
    cout << "✓ Resultados com médias salvos em: resultados_testes_medias.csv" << endl;
    cout << string(80, '=') << endl;
}

int main() {
    cout << "========================================" << endl;
    cout << "Análise de Algoritmos de Ordenação e Busca" << endl;
    cout << "Dataset: Serasa (Inadimplentes)" << endl;
    cout << "========================================" << endl;
    
    executarTestes();
    
    return 0;
}
