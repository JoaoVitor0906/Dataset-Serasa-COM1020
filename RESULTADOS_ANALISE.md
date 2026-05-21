# Análise Computacional de Algoritmos de Ordenação
## Dataset Serasa - 50.000 Registros de Inadimplentes

### Resumo Executivo

Foram executados testes comparativos de **3 algoritmos de ordenação** (Quick Sort, Heap Sort e Merge Sort) com **5 repetições cada**, em 4 diferentes tamanhos de dataset (10K, 20K, 30K e 50K registros).

**Métricas Coletadas:**
- ⏱️ Tempo de execução (milissegundos)
- 💾 Uso de memória (Bytes)
- 📊 Número de comparações
- 🔄 Número de trocas/movimentações

---

## Resultados Consolidados (Médias de 5 Execuções)

### Quick Sort - O(n log n) médio, O(n²) pior caso
| Tamanho | Tempo Médio (ms) | Memória Média (B) | Comparações | Trocas |
|---------|-----------------|------------------|-------------|--------|
| 10.000  | 9,181           | 819               | 177.499     | 72.239 |
| 20.000  | 17,796          | 819               | 454.973     | 143.227 |
| 30.000  | 25,236          | 0                 | 813.251     | 217.767 |
| 50.000  | 45,218          | 0                 | 1.873.142   | 351.153 |

**Características:**
- ✅ Mais rápido em conjuntos pequenos (10K)
- ✅ Melhor relação velocidade/memória
- ⚠️ Uso de memória inconsistente (variações entre 0 e 4KB)

---

### Heap Sort - O(n log n) garantido
| Tamanho | Tempo Médio (ms) | Memória Média (B) | Comparações | Trocas |
|---------|-----------------|------------------|-------------|--------|
| 10.000  | 11,402          | 0                 | 235.291     | 124.101 |
| 20.000  | 27,177          | 0                 | 510.185     | 267.922 |
| 30.000  | 42,197          | 0                 | 800.454     | 419.653 |
| 50.000  | 76,482          | 0                 | 1.408.960   | 736.769 |

**Características:**
- ✅ Excelente em termos de memória (praticamente zero uso adicional)
- ✅ Desempenho consistente
- ⚠️ Mais lento que Quick Sort em conjuntos pequenos
- ⚠️ Garantia O(n log n) em qualquer caso

---

### Merge Sort - O(n log n) garantido, estável
| Tamanho | Tempo Médio (ms) | Memória Média (B) | Comparações | Trocas |
|---------|-----------------|------------------|-------------|--------|
| 10.000  | 32,718          | 1.429.504         | 120.343     | 267.232 |
| 20.000  | 70,430          | 2.061.107         | 260.654     | 574.464 |
| 30.000  | 116,406         | 3.090.842         | 408.423     | 894.464 |
| 50.000  | 206,088         | 4.925.850         | 717.864     | 1.568.928 |

**Características:**
- ✅ Menor número de comparações
- ✅ Algoritmo estável (preserva ordem de iguais)
- ❌ Consumo de memória SIGNIFICATIVAMENTE MAIOR (~5MB para 50K)
- ❌ Mais lento que Quick Sort e Heap Sort

---

## Análise Comparativa

### Por Velocidade
```
10.000:  Quick Sort (9.18ms) < Heap Sort (11.40ms) < Merge Sort (32.72ms)
20.000:  Quick Sort (17.80ms) < Heap Sort (27.18ms) < Merge Sort (70.43ms)
30.000:  Quick Sort (25.24ms) < Heap Sort (42.20ms) < Merge Sort (116.41ms)
50.000:  Quick Sort (45.22ms) < Heap Sort (76.48ms) < Merge Sort (206.09ms)
```

**Conclusão:** Quick Sort é consistentemente o mais rápido, sendo ~4.5x mais rápido que Merge Sort em 50K registros.

### Por Memória
```
Merge Sort:    ~1.4MB a ~4.9MB (dependendo do tamanho)
Quick Sort:    ~0-4KB (praticamente nenhum)
Heap Sort:     ~0B (in-place)
```

**Conclusão:** Quick Sort e Heap Sort são muito eficientes em memória. Merge Sort consome até 4.9MB para 50K registros.

---

## Testes de Busca

### Busca Sequencial (Dados não ordenados)
| Caso | Nome | Posição | Verificações | Tempo |
|------|------|---------|--------------|-------|
| Melhor | Cristina Mendes | 0 | 1 | 0.000 ms |
| Médio | Jorge Maia | 101 | 102 | 0.000 ms |
| Pior | Lucas Medeiros | 360 | 361 | 0.000 ms |

### Busca Binária (Dados ordenados por nome)
| Caso | Nome | Posição | Verificações | Tempo |
|------|------|---------|--------------|-------|
| Melhor | Alessandra Aguiar | 23 | 11 | 0.000 ms |
| Médio | Gisele Medeiros | 24999 | 1 | 0.000 ms |
| Pior | Vanessa Vieira | 49975 | 11 | 0.000 ms |

---

## Recomendações Práticas

### ✅ Use Quick Sort quando:
- **Velocidade é prioridade**
- Dados estão em memória RAM
- Tamanho do dataset é variável
- Não precisa de estabilidade

### ✅ Use Heap Sort quando:
- **Memória é crítica**
- Precisa de garantia O(n log n) no pior caso
- Simplicidade de implementação
- Espaço em memória é limitado

### ✅ Use Merge Sort quando:
- **Estabilidade é necessária**
- Dados vêm de múltiplas fontes
- Paralelização é importante
- Memória extra disponível é suficiente

---

## Arquivos Gerados

- `resultados_testes_detalhados.csv` - Todas as 60 execuções individuais
- `resultados_testes_medias.csv` - Médias consolidadas por algoritmo e tamanho
- `serasa_dataset.csv` - Dataset com 50.000 registros sintéticos

---

## Especificações do Teste

- **Processador:** Intel Core i7 (6 cores)
- **Memória:** 16GB RAM
- **Compilador:** MSVC 19.50 com otimizações /O2
- **Linguagem:** C++17
- **Repetições:** 5 testes por configuração
- **Total de Testes:** 60 ordenações + testes de busca

---

*Análise realizada em 21 de Maio de 2026*
