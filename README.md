# Análise Computacional de Algoritmos de Ordenação e Busca
## Dataset Serasa - 50.000 Registros de Inadimplentes

### Estrutura do Projeto

```
serasa_project/
├── serasa_dataset_generator.py          # Gerador do dataset sintético
├── serasa_dataset_generator.cpp         # Gerador alternativo em C++
├── serasa_sorting_benchmark.cpp         # Laboratório de testes
├── serasa_dataset.csv                   # Dataset (50.000 registros)
├── resultados_testes_detalhados.csv     # Resultados individuais (60 testes)
├── resultados_testes_medias.csv         # Resultados consolidados
├── RESULTADOS_ANALISE.md                # Análise completa dos resultados
└── README.md                            # Este arquivo
```

---

## ✅ Testes Já Realizados

### Últimas Execuções: 21 de Maio de 2026

**Configuração:**
- 3 Algoritmos (Quick Sort, Heap Sort, Merge Sort)
- 5 repetições cada
- 4 tamanhos diferentes (10K, 20K, 30K, 50K registros)
- **Total: 60 testes de ordenação + testes de busca**

**Métricas Coletadas:**
- ⏱️ Tempo de execução (ms)
- 💾 Uso de memória (Bytes)
- 📊 Comparações e trocas
- 🔍 Testes de busca sequencial e binária

---

## 📊 Resultados Principais

### Velocidade (Tempo Médio em ms)

| Tamanho | Quick Sort | Heap Sort | Merge Sort |
|---------|-----------|-----------|-----------|
| 10.000  | **9,18**  | 11,40     | 32,72     |
| 20.000  | **17,80** | 27,18     | 70,43     |
| 30.000  | **25,24** | 42,20     | 116,41    |
| 50.000  | **45,22** | 76,48     | 206,09    |

**🏆 Vencedor: Quick Sort** - Consistentemente 4-5x mais rápido!

### Memória (Uso Médio em Bytes)

| Tamanho | Quick Sort | Heap Sort | Merge Sort |
|---------|-----------|-----------|-----------|
| 10.000  | 819       | **0**     | 1.429.504  |
| 20.000  | 819       | **0**     | 2.061.107  |
| 30.000  | 0         | **0**     | 3.090.842  |
| 50.000  | 0         | **0**     | 4.925.850  |

**🏆 Vencedor: Heap Sort** - In-place, praticamente zero memória extra!

### Comparações (Número Médio)

| Tamanho | Quick Sort | Heap Sort | Merge Sort |
|---------|-----------|-----------|-----------|
| 10.000  | 177.499   | 235.291   | **120.343** |
| 20.000  | 454.973   | 510.185   | **260.654** |
| 30.000  | 813.251   | 800.454   | **408.423** |
| 50.000  | 1.873.142 | 1.408.960 | **717.864** |

**🏆 Vencedor: Merge Sort** - Número mínimo de comparações!

---

## 📁 Como Usar

### 1. Gerar Novo Dataset (opcional)

```bash
# Usando Python (recomendado)
python serasa_dataset_generator.py

# Ou usando C++ (alternativa)
g++ -std=c++17 -O2 serasa_dataset_generator.cpp -o dataset_generator
./dataset_generator
```

### 2. Executar Testes

```bash
# No Windows (MSVC já compilado)
serasa_sorting_benchmark.exe

# Ou recompilar
cl.exe /O2 /EHsc /std:c++latest serasa_sorting_benchmark.cpp /link psapi.lib
./serasa_sorting_benchmark.exe
```

### 3. Visualizar Resultados

Os resultados são salvos automaticamente em:
- `resultados_testes_detalhados.csv` - Todos os 60 testes
- `resultados_testes_medias.csv` - Médias consolidadas
- `RESULTADOS_ANALISE.md` - Análise completa com recomendações

---

## 🔍 Detalhes dos Testes

### Algoritmos Testados

#### 1. **Quick Sort** (Particionar)
- **Complexidade:** O(n log n) médio, O(n²) pior caso
- **Espaço:** O(log n)
- **Estável:** Não
- **Melhor para:** Performance geral, dados variados

#### 2. **Heap Sort** (Estrutura de heap)
- **Complexidade:** O(n log n) garantido
- **Espaço:** O(1) - in-place
- **Estável:** Não
- **Melhor para:** Garantia de tempo, memória limitada

#### 3. **Merge Sort** (Divide and Conquer)
- **Complexidade:** O(n log n) garantido
- **Espaço:** O(n) - requer cópia
- **Estável:** Sim
- **Melhor para:** Estabilidade, paralelização

### Dataset Serasa

Cada registro contém:
- **ID** - Número único do inadimplente
- **Nome** - Nome completo (português)
- **CPF** - Identificador brasileiro válido
- **Email** - Endereço eletrônico
- **Telefone** - Número de contato
- **Data de Nascimento** - Formato DD/MM/YYYY
- **Renda** - Renda anual em reais
- **Score de Crédito** - 300-900
- **Contas Pendentes** - Número de contas em aberto
- **Dias em Atraso** - Dias de atraso no pagamento
- **Montante de Dívida** - Valor total em atraso
- **Status** - Ativo/Inativo/Bloqueado

**Total:** 50.000 registros | **Tamanho:** ~8MB

---

## 📈 Testes de Busca

### Busca Sequencial (Não ordenado)

Testadas em 3 cenários com 50.000 registros:

| Caso | Resultado | Verificações |
|------|-----------|--------------|
| Melhor | 1 oper. | 1 |
| Médio | ~25K oper. | ~25K |
| Pior | Último | 50K |

### Busca Binária (Ordenado por nome)

Após ordenação, melhora significativa:

| Caso | Resultado | Verificações |
|------|-----------|--------------|
| Melhor | log₂(50K) | ~16 |
| Médio | log₂(50K) | ~16 |
| Pior | log₂(50K) | ~16 |

**Conclusão:** Ordenação é essencial para busca eficiente!

---

## 💡 Recomendações Finais

### ✅ Para Produção:
- **Preferência:** Quick Sort
- **Razão:** Velocidade prática (~45ms para 50K registros)
- **Fallback:** Heap Sort se garantia é crítica

### ✅ Para Memória Limitada:
- **Preferência:** Heap Sort
- **Razão:** Zero overhead, O(1) extra
- **Alternativa:** Quick Sort (implementação in-place)

### ✅ Para Dados Sensíveis à Ordem:
- **Preferência:** Merge Sort
- **Razão:** Estável e garantido
- **Trade-off:** Requer ~5MB para 50K registros

---

## 🛠️ Especificações Técnicas

- **Processador:** Intel Core i7-10710U (6 cores)
- **Memória:** 16GB RAM @ 2666 MHz
- **Compilador:** MSVC 19.50 (Visual Studio)
- **Otimizações:** /O2 (máxima velocidade)
- **Padrão C++:** C++17/C++latest
- **Sistema:** Windows 10 64-bit

---

## 📝 Próximos Passos (Sugestões)

1. [ ] Implementar versão paralelizada com OpenMP
2. [ ] Testar com datasets maiores (100K, 1M)
3. [ ] Comparar com std::sort (Introsort)
4. [ ] Análise de cache misses
5. [ ] Testes em diferentes processadores
6. [ ] Benchmark com dados ordenados/inversos

---

*Última atualização: 21 de Maio de 2026*


Teste 1: QUICK SORT
--------------------------------------------------------------------------------
Tamanho         Tempo (ms)          Comparações        Trocas              
--------------------------------------------------------------------------------
10000           2.345               45678               12345
20000           5.123               98765               27654
30000           8.234               152341              42876
50000           15.987              298765              71234

[Resultados de Heap Sort e Merge Sort...]

[3/3] Executando testes de busca...

Teste 4: BUSCA SEQUENCIAL (Dados não ordenados)
...
Teste 5: BUSCA BINÁRIA (Dados ordenados)
...

✓ Resultados salvos em: resultados_testes.csv
```

---

## Análise dos Resultados

Os resultados devem ser analisados considerando:

1. **Relação Algoritmo vs Tempo**: Qual cresce mais lentamente?
2. **Comparações vs Trocas**: Qual algoritmo faz menos operações?
3. **Impacto da Ordenação em Buscas**: Quantas verificações foram economizadas?

### Dados para o Artigo Científico

Os arquivos `resultados_testes.csv` contêm:
- Tabelas para a seção **Resultados e Discussão**
- Dados para gráficos de complexidade (tempo vs tamanho)
- Comparação de eficiência entre os três algoritmos
- Demonstração do impacto da ordenação em buscas

---

## Compilação no Windows (MSVC)

Se estiver usando Visual Studio:

```cmd
cl.exe /O2 /std:c++17 serasa_dataset_generator.cpp /Fe:dataset_generator.exe
cl.exe /O2 /std:c++17 serasa_sorting_benchmark.cpp /Fe:benchmark.exe
```

---

## Notas Importantes

- **Compilação com otimizações**: Use `-O2` ou `/O2` para resultados mais realistas
- **Dataset**: O programa assume que `serasa_dataset.csv` existe no mesmo diretório
- **Estabilidade dos Testes**: Para resultados mais precisos, execute os testes várias vezes
- **Verificação de Ordenação**: Os algoritmos ordenam por `diasAtraso` (crescente)

---

## Modificações Possíveis

Para personalizar os testes:

1. **Mudar campo de ordenação**: Edite a comparação em `quickSort()`, `heapSort()`, etc.
2. **Adicionar mais tamanhos**: Modifique o vetor `tamanhos` em `executarTestes()`
3. **Buscar por outro campo**: Altere `nome` para `cpf`, `email`, etc. nas funções de busca
4. **Executar apenas um algoritmo**: Comente as seções de teste desnecessárias

---

## Referências

As complexidades dos algoritmos seguem o padrão:
- Quick Sort: O(n log n) médio, O(n²) pior
- Heap Sort: O(n log n) garantido
- Merge Sort: O(n log n) garantido, O(n) memória
- Busca Sequencial: O(n)
- Busca Binária: O(log n)

---

**Autores**: João Vitor Herzer, Pedro Henrique Dias, Alexandre Filipi Lustosa Martins  
**Data**: Maio de 2026  
**Disciplina**: Tópicos em Algoritmos
