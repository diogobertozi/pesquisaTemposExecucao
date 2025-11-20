import numpy as np
import time

# Dimensões para o benchmark
dimensoes = [200, 500, 1000, 1500, 2000]
REPS = 5   # número de repetições

for n in dimensoes:
    print(f"\n=== MATRIZES {n}x{n} (NumPy / BLAS) ===")

    # Gera matrizes A e B com valores aleatórios entre 1 e 9
    A = np.random.randint(1, 10, size=(n, n)).astype(float)
    B = np.random.randint(1, 10, size=(n, n)).astype(float)

    # Soma das matrizes (equivalente ao código C)
    S = A + B
    print("Soma concluída.")

    # Benchmark da multiplicação A × B
    tempos = []

    for r in range(REPS):
        inicio = time.perf_counter()
        C = np.dot(A, B)
        fim = time.perf_counter()
        tempos.append(fim - inicio)

    tempo_medio = sum(tempos) / REPS
    print(f"Multiplicação concluída. Tempo médio ({REPS} reps): {tempo_medio:.6f} segundos.")