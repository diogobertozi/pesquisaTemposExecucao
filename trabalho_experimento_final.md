Trabalho: Experimento Computacional

## 1. Problema e escopo
Comparar o tempo de multiplicacao de matrizes quadradas usando BLAS em dois cenarios:
- **C com OpenBLAS (`versao_c.c`)**: usa `cblas_dgemm` (layout row-major), com medias tiradas em 5 repeticoes.
- **Python com NumPy (`versao_py.py`)**: usa `numpy.dot` (chama BLAS do NumPy) e tambem tira a media de 5 repeticoes.

Configuracao de dados adotada pelo codigo atual:
- Dimensoes testadas: 200, 500, 1000, 1500 e 2000.
- Matrizes com valores inteiros aleatorios entre 1 e 9, armazenados como double/float64.
- Tempo medido somente para a multiplicacao; a soma A+B e feita, mas nao entra na medicao.

Pergunta de pesquisa: existe diferenca observavel de tempo medio de multiplicacao de matrizes entre C+OpenBLAS e Python+NumPy para essas dimensoes?

## 2. Planejamento
- Hipoteses  
  - H0: o tempo medio em C/OpenBLAS e o tempo medio em Python/NumPy sao iguais para cada dimensao.  
  - H1: os tempos medios diferem (espera-se pouca diferenca, ja que ambos usam BLAS; Python pode ter pequeno overhead de chamada).

- Variaveis  
  - Independente: linguagem/stack (C+OpenBLAS vs Python+NumPy).  
  - Dependente: tempo medio de multiplicacao (s) por dimensao.  
  - Controles: mesmas dimensoes, mesma faixa de valores iniciais, mesmas repeticoes (REPS=5), uso de BLAS em ambos, flags de compilacao (-O2), mesmo hardware e SO.

- Amostragem e design  
  - Para cada dimensao (200, 500, 1000, 1500, 2000) sao executadas 5 repeticoes por linguagem.  
  - Total: 5 dimensoes * 5 repeticoes * 2 linguagens = 50 tempos individuais. O codigo ja imprime a media por dimensao.  
  - As amostras sao tratadas como independentes (matrizes novas a cada repeticao, sem reutilizacao).

- Instrumentacao  
  - GCC (ou equivalente) ligado ao OpenBLAS para compilar `versao_c.c` com `-O2` e `-lopenblas` (ou combinacao equivalente no sistema).  
  - Python 3.x + NumPy configurado com um backend BLAS funcional (OpenBLAS/MKL/BLIS).  
  - Temporizadores: `clock_gettime(CLOCK_MONOTONIC)` no C e `time.perf_counter()` no Python.

- Principais vieses e mitigacao  
  - Carga de CPU de outros processos: executar em ambiente ocioso.  
  - Variacao de frequencia/turbo: manter a maquina ligada na tomada, modo de alto desempenho.  
  - Diferencas de BLAS: confirmar se o C e o NumPy usam o mesmo backend (quando possivel).  
  - Aleatoriedade: se precisar de reproducao, fixar sementes em ambos.

## 3. Operacao do experimento
1) Instalar dependencias: OpenBLAS (ou BLAS equivalente), GCC/clang, Python 3, NumPy.  
2) Compilar o C (exemplo Linux):  
   `gcc -O2 versao_c.c -o versao_c -lopenblas`  
   Ajustar flags se o nome da biblioteca for diferente (ex.: `-lcblas -lblas` em alguns sistemas).  
3) Executar o C: `./versao_c` (ou `versao_c.exe` no Windows). O programa imprime o tempo medio (5 repeticoes) para cada dimensao.  
4) Executar o Python: `python versao_py.py`. O script imprime o tempo medio (5 repeticoes) para as mesmas dimensoes.  
5) Registrar saidas: copiar os tempos medios para a tabela de resultados. Se quiser automatizar, redirecione a saida ou edite os scripts para salvar CSV.

## 4. Resultados (preencher apos execucao)
Tabela sugerida com medias reportadas pelos programas (cada valor ja incorpora 5 repeticoes):

| Dimensao (n x n) | Tempo medio C/OpenBLAS (s) | Tempo medio Python/NumPy (s) |
|-----------------:|---------------------------:|-----------------------------:|
| 200              | [preencher]               | [preencher]                  |
| 500              | [preencher]               | [preencher]                  |
| 1000             | [preencher]               | [preencher]                  |
| 1500             | [preencher]               | [preencher]                  |
| 2000             | [preencher]               | [preencher]                  |

Opcional: guardar tambem o desvio-padrao das 5 repeticoes, se quiser comparar a estabilidade das execucoes.

## 5. Analise e discussao
- Verificar se ha diferenca consistente entre as medias. Como ambos chamam BLAS, espera-se proximidade; diferencas elevadas podem indicar overhead, configuracao de thread diferente ou uso de BLAS distintos.  
- Se desejar, aplicar teste t ou outro teste nao parametrico usando as 5 repeticoes de cada dimensao/linguagem.  
- Discutir escalabilidade: os tempos devem crescer aproximadamente com O(n^3); verificar se as curvas das duas linguagens mantem inclinacao similar.

## 6. Conclusao (template)
- Frase-sintese: "Para matrizes de 200 a 2000, [resumo do resultado observado] entre C+OpenBLAS e Python+NumPy."  
- Limites: o codigo mede apenas multiplicacao; nao ha escrita em disco nem versao com loops puros em C/Python; dimensoes avaliadas sao medias (nao ha caso muito pequeno ou muito grande).  
- Proximos passos: se necessario, variar numero de threads do BLAS, testar dimensoes maiores ou incluir salvamento em CSV para analise automatizada.

## 7. Referencia aos codigos
- `versao_c.c`: gera matrizes A e B, faz soma (nao cronometra), mede tempo medio de multiplicacao com `cblas_dgemm` em 5 repeticoes para n = 200, 500, 1000, 1500, 2000.  
- `versao_py.py`: gera matrizes com NumPy, soma A+B, e calcula tempo medio de `numpy.dot(A, B)` em 5 repeticoes para as mesmas dimensoes.
