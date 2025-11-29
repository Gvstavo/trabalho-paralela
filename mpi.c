#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mpi.h> // Biblioteca MPI
#include <omp.h> // Biblioteca OpenMP

/**
 * Aloca uma matriz N x N como um vetor 1D contíguo
 */
int* allocate_matrix(int N) {
    return (int*)malloc(N * N * sizeof(int));
}

/**
 * Libera a matriz
 */
void free_matrix(int* M) {
    free(M);
}

/**
 * Função de multiplicação local (OTIMIZADA e HÍBRIDA)
 * Calcula C_local = A_local * B_T_global
 */
void multiply_local_hibrido(int *A_local, int *B_T_global, int *C_local, int N, int local_rows) {
    
    // Cada processo MPI (em sua própria máquina) agora usa OpenMP
    // para paralelizar seu próprio cálculo local.
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < local_rows; i++) {
        for (int j = 0; j < N; j++) {
            int sum = 0;
            for (int k = 0; k < N; k++) {
                sum += A_local[i * N + k] * B_T_global[j * N + k];
            }
            C_local[i * N + j] = sum;
        }
    }
}

int main(int argc, char *argv[]) {
    int N = 2000;
    int rank, P;

    // Pedimos ao MPI um nível de suporte a threads.
    // MPI_THREAD_FUNNELED: Apenas o thread principal fará chamadas MPI,
    // o que é exatamente o nosso caso.
    int provided;
    MPI_Init_thread(&argc, &argv, MPI_THREAD_FUNNELED, &provided);
    
    MPI_Comm_size(MPI_COMM_WORLD, &P);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    if (argc > 1) {
        N = atoi(argv[1]);
    } else {
        if (rank == 0) {
            printf("Uso: mpirun -np <processos> %s <N>\n", argv[0]);
        }
        MPI_Finalize();
        return 1;
    }
    
    if (rank == 0) {
        int num_threads = omp_get_max_threads(); // Pega threads do OpenMP
        printf("Iniciando HÍBRIDO %dx%d (MPI: %d procs, OpenMP: %d threads/proc)\n", 
               N, N, P, num_threads);
    }

    // --- 1. Cálculo da divisão de trabalho (Exatamente igual) ---
    int *counts = (int*)malloc(P * sizeof(int));
    int *displs = (int*)malloc(P * sizeof(int));
    int offset = 0;
    int base_rows = N / P;
    int extra_rows = N % P;
    int my_rows;

    for (int i = 0; i < P; i++) {
        int rows_for_this_proc = base_rows + (i < extra_rows ? 1 : 0);
        counts[i] = rows_for_this_proc * N;
        displs[i] = offset;
        offset += counts[i];
        if (i == rank) {
            my_rows = rows_for_this_proc;
        }
    }
    
    // --- 2. Alocação de Memória (Exatamente igual) ---
    int *A = NULL, *B = NULL, *C = NULL;
    int *B_T_global;
    int *A_local;
    int *C_local;

    B_T_global = allocate_matrix(N); 
    A_local = (int*)malloc(my_rows * N * sizeof(int));
    C_local = (int*)malloc(my_rows * N * sizeof(int));

    // --- Geração e Transposição (Exatamente igual) ---
    if (rank == 0) {
        printf("ETAPA: Gerando matrizes e transpondo B (Rank 0)...\n");
        A = allocate_matrix(N);
        B = allocate_matrix(N);
        C = allocate_matrix(N);
        srand(time(NULL));
        for (int i = 0; i < N * N; i++) {
            A[i] = rand() % 100;
            B[i] = rand() % 100;
        }
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                B_T_global[j * N + i] = B[i * N + j];
            }
        }
    }

    // --- 3. Distribuição de Dados (Exatamente igual) ---
    if (rank == 0) printf("ETAPA: Distribuindo dados (Scatter A, Bcast B_T)...\n");
    MPI_Scatterv(A, counts, displs, MPI_INT,
                 A_local, my_rows * N, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(B_T_global, N * N, MPI_INT, 0, MPI_COMM_WORLD);

    // --- Sincronização e Medição ---
    MPI_Barrier(MPI_COMM_WORLD);
    if (rank == 0) printf("ETAPA: Iniciando cálculo HÍBRIDO (MPI+OpenMP)...\n");

    double start_time = MPI_Wtime();

    // 4. Cálculo Local (Chamando a nova função HÍBRIDA)
    multiply_local_hibrido(A_local, B_T_global, C_local, N, my_rows);

    double end_time = MPI_Wtime();
    double local_elapsed = end_time - start_time;

    // --- 5. Coleta de Resultados (Exatamente igual) ---
    if (rank == 0) printf("ETAPA: Coletando resultados (Gather C)...\n");
    MPI_Gatherv(C_local, my_rows * N, MPI_INT,
                C, counts, displs, MPI_INT, 0, MPI_COMM_WORLD);

    // --- 6. Relatório de Tempo (Exatamente igual) ---
    double max_elapsed;
    MPI_Reduce(&local_elapsed, &max_elapsed, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("ETAPA: Cálculo concluído.\n");
        printf("Tempo de cálculo (HÍBRIDO MPI+OpenMP): %f segundos\n", max_elapsed);
    }

    // --- 7. Liberação de Memória (Exatamente igual) ---
    if (rank == 0) {
        free_matrix(A);
        free_matrix(B);
        free_matrix(C);
    }
    free(A_local);
    free(C_local);
    free(B_T_global);
    free(counts);
    free(displs);
    
    MPI_Finalize();
    return 0;
}