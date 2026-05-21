# 📊 SUMÁRIO VISUAL - TESTES DE ALGORITMOS DE ORDENAÇÃO

## 🏁 Conclusão Rápida

```
┌─────────────────────────────────────────────────────────────────┐
│                   RANKING GERAL                                  │
├─────────────────────────────────────────────────────────────────┤
│                                                                  │
│  🥇 VELOCIDADE:      Quick Sort    ⚡ ~4.5x mais rápido         │
│  🥇 MEMÓRIA:         Heap Sort     💾 Zero overhead             │
│  🥇 COMPARAÇÕES:     Merge Sort    📊 Algoritmo mais eficiente  │
│                                                                  │
└─────────────────────────────────────────────────────────────────┘
```

---

## ⚡ Comparação de Velocidade

### Tempo de Execução (milissegundos)

```
50.000 REGISTROS:
┌──────────────────────────────────────────────────────┐
│                                                      │
│ Quick Sort   ████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░  45.22ms
│ Heap Sort    ███████████████░░░░░░░░░░░░░░░░░░░░░░  76.48ms
│ Merge Sort   ██████████████████████████████████░░░ 206.09ms
│                                                      │
│ VENCEDOR: Quick Sort (4.6x mais rápido)             │
│                                                      │
└──────────────────────────────────────────────────────┘

30.000 REGISTROS:
┌──────────────────────────────────────────────────────┐
│                                                      │
│ Quick Sort   ██████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░  25.24ms
│ Heap Sort    █████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░  42.20ms
│ Merge Sort   ████████████████████░░░░░░░░░░░░░░░░  116.41ms
│                                                      │
└──────────────────────────────────────────────────────┘

20.000 REGISTROS:
┌──────────────────────────────────────────────────────┐
│                                                      │
│ Quick Sort   ██░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░  17.80ms
│ Heap Sort    ███░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░  27.18ms
│ Merge Sort   ███████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░  70.43ms
│                                                      │
└──────────────────────────────────────────────────────┘

10.000 REGISTROS:
┌──────────────────────────────────────────────────────┐
│                                                      │
│ Quick Sort   █░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░   9.18ms
│ Heap Sort    █░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░  11.40ms
│ Merge Sort   ███░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░  32.72ms
│                                                      │
└──────────────────────────────────────────────────────┘
```

---

## 💾 Comparação de Memória

### Uso de Memória Adicional (Bytes)

```
50.000 REGISTROS:
┌──────────────────────────────────────────────────────┐
│                                                      │
│ Heap Sort    ░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░   0 B
│ Quick Sort   ░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░   0 B
│ Merge Sort   █████████████████████████████░░░░░░░ 4.9 MB
│                                                      │
│ DIFERENÇA: Merge Sort usa 4.9 MILHÕES de bytes!!!   │
│            (resto usa praticamente ZERO)             │
│                                                      │
└──────────────────────────────────────────────────────┘

30.000 REGISTROS:
┌──────────────────────────────────────────────────────┐
│                                                      │
│ Heap Sort    ░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░   0 B
│ Quick Sort   ░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░   0 B
│ Merge Sort   ██████████████████░░░░░░░░░░░░░░░░░░ 3.1 MB
│                                                      │
└──────────────────────────────────────────────────────┘

20.000 REGISTROS:
┌──────────────────────────────────────────────────────┐
│                                                      │
│ Heap Sort    ░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░   0 B
│ Quick Sort   ░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░ 819 B
│ Merge Sort   ████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░ 2.1 MB
│                                                      │
└──────────────────────────────────────────────────────┘

10.000 REGISTROS:
┌──────────────────────────────────────────────────────┐
│                                                      │
│ Heap Sort    ░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░   0 B
│ Quick Sort   ░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░ 819 B
│ Merge Sort   ████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░ 1.4 MB
│                                                      │
└──────────────────────────────────────────────────────┘
```

---

## 🔢 Número de Comparações

### Quanto Menos, Melhor

```
50.000 REGISTROS:
┌────────────────────────────────────────────────────────────────┐
│                                                                │
│ Merge Sort       ██████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░  717K
│ Quick Sort       ██████████████████░░░░░░░░░░░░░░░░░░░░░░░░ 1.87M
│ Heap Sort        ████████████████░░░░░░░░░░░░░░░░░░░░░░░░░  1.41M
│                                                                │
│ VENCEDOR: Merge Sort (2.6x menos comparações)                 │
│                                                                │
└────────────────────────────────────────────────────────────────┘

30.000 REGISTROS:
┌────────────────────────────────────────────────────────────────┐
│                                                                │
│ Merge Sort       ████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░ 408K
│ Quick Sort       █████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░ 813K
│ Heap Sort        ████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░ 800K
│                                                                │
└────────────────────────────────────────────────────────────────┘

20.000 REGISTROS:
┌────────────────────────────────────────────────────────────────┐
│                                                                │
│ Merge Sort       ███░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░ 260K
│ Quick Sort       █████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░ 454K
│ Heap Sort        █████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░ 510K
│                                                                │
└────────────────────────────────────────────────────────────────┘

10.000 REGISTROS:
┌────────────────────────────────────────────────────────────────┐
│                                                                │
│ Merge Sort       █░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░ 120K
│ Quick Sort       ██░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░ 177K
│ Heap Sort        ██░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░ 235K
│                                                                │
└────────────────────────────────────────────────────────────────┘
```

---

## 📈 Escalabilidade (Tempo vs Tamanho)

```
TEMPO vs NÚMERO DE REGISTROS

Tempo (ms)
   250 │
       │                    ▲ Merge Sort
   200 │                   ╱│
       │                  ╱ │
   150 │                ╱   │
       │              ╱     │
   100 │            ╱       │
       │          ╱  ▲ Heap Sort
    50 │        ╱   ╱│
       │      ╱    ╱ │
     0 │────╱────╱───┴────────────── Quick Sort
       └─────────────────────────────────────────
         10K   20K   30K   40K   50K
                   Número de Registros

ANÁLISE:
- Quick Sort:  Crescimento praticamente LINEAR
- Heap Sort:   Crescimento LINEAR (sem surpresas)
- Merge Sort:  Crescimento LINEAR (mas com constante maior)

Para 10K:  3.5x diferença (9 vs 32 ms)
Para 50K:  4.5x diferença (45 vs 206 ms)
```

---

## 🎯 Matriz de Decisão

```
┌────────────────────────────────────────────────────────────────┐
│                     QUAL ALGORITMO USAR?                       │
├────────────────────────────────────────────────────────────────┤
│                                                                │
│ CRITÉRIO          │ QUICK SORT │ HEAP SORT │ MERGE SORT      │
│ ─────────────────┼────────────┼───────────┼─────────────────│
│ Velocidade        │ ★★★★★     │ ★★★★     │ ★★              │
│ Memória           │ ★★★★★     │ ★★★★★    │ ★               │
│ Estabilidade      │ ✗          │ ✗        │ ✓               │
│ Garantia O(n log) │ Não        │ ✓        │ ✓               │
│ Paralelização     │ Fácil      │ Difícil  │ Muito fácil     │
│ Simplificar       │ Moderado   │ Fácil    │ Moderado        │
│                                                                │
└────────────────────────────────────────────────────────────────┘

USE QUICK SORT quando:
  ✓ Velocidade é prioridade
  ✓ Dados em RAM
  ✓ Tamanho variável
  ✓ Não precisa estabilidade
  → RESULTADO: ~45ms para 50K

USE HEAP SORT quando:
  ✓ Memória é crítica
  ✓ Garantia de tempo necessária
  ✓ Simplicidade importa
  ✓ Espaço limitado
  → RESULTADO: 76ms com zero overhead

USE MERGE SORT quando:
  ✓ Estabilidade obrigatória
  ✓ Dados de múltiplas fontes
  ✓ Paralelização importante
  ✓ Memória extra disponível
  → RESULTADO: 206ms com 4.9MB extra
```

---

## 📊 Dados Brutos (para análise detalhada)

Consultar:
- `resultados_testes_detalhados.csv` - 60 execuções individuais
- `resultados_testes_medias.csv` - Médias consolidadas
- `RESULTADOS_ANALISE.md` - Análise completa

---

## ⏱️ Tempos de Execução Total

```
TEMPO TOTAL DOS TESTES
┌─────────────────────────────────────────┐
│                                          │
│ Quick Sort  (20 testes): ~0.45 segundos │
│ Heap Sort   (20 testes): ~0.76 segundos │
│ Merge Sort  (20 testes): ~2.06 segundos │
│                                          │
│ TOTAL: ~3.27 segundos para 60 testes    │
│ (5 repetições × 4 tamanhos × 3 algos)   │
│                                          │
└─────────────────────────────────────────┘
```

---

## 🔬 Notas Técnicas

1. **Variabilidade:** Pequenas variações entre execuções são normais
2. **Cache:** Processadores modernos usam caches L1/L2/L3 (afeta comparações)
3. **Medição de Memória:** GetProcessMemoryInfo() pode ser impreciso
4. **Otimizações:** Compilado com /O2 (otimizações máximas)
5. **Normalização:** Todos os testes com dados aleatórios

---

*Testes realizados: 21 de Maio de 2026*
*Processador: Intel Core i7-10710U | Memória: 16GB RAM*
