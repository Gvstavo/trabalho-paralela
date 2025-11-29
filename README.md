# Trabalho Prático: Cluster de Processamento Paralelo

## 🎯 Objetivo
O objetivo deste trabalho é, em **duplas**, explorar o potencial de uso dos computadores do laboratório como um pequeno *cluster* de processamento paralelo, utilizando os conteúdos abordados em aula.

Para isso, será utilizado como base um programa simples em **C** que realiza a multiplicação de matrizes de grandes dimensões. A tarefa principal dos grupos é paralelizar esse algoritmo de forma a **reduzir o tempo de execução ao máximo**, empregando os recursos de paralelização e otimização disponíveis.

### 🛠️ Ferramentas e Métodos
Os alunos devem utilizar os seguintes recursos (outros métodos podem ser usados mediante aprovação prévia):
* **Pthreads**
* **OpenMP**
* **OpenCL**
* **MPI** (Limitado a, no máximo, 8 PCs)
* Parâmetros específicos de compilação
* Técnicas de otimização de código

---

## 📊 Cenários de Avaliação
Serão consideradas diferentes dimensões de matrizes quadradas para a análise comparativa de desempenho:

1. Multiplicação de matrizes **4000×4000**
2. Multiplicação de matrizes **3000×3000**
3. Multiplicação de matrizes **2000×2000**

### Tempos de Referência para Speedup
*Condições: 3 execuções sequenciais, sem parâmetros de otimização de compilação.*

| Dimensão da Matriz | Tempo Médio | Desvio Padrão |
| :--- | :--- | :--- |
| **4000x4000** | 294,01s | 6,53 |
| **3000x3000** | 126,70s | 0,06 |
| **2000x2000** | 32,23s | 0,13 |

---

## ⚙️ Requisitos do Código

1. **Exibir Etapas:** O código deve exibir em tela as etapas de execução (estas podem ser mostradas apenas ao final da execução para não impactar a performance).
2. **Exibir Tempo de Cálculo:** Exibir em tela o tempo de execução estrito do cálculo da multiplicação das matrizes (objeto da paralelização).

