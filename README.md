# Compressão de Imagens Binárias com Quadtree

Projeto desenvolvido para a disciplina de **Estrutura de Dados**, implementando o Tipo Abstrato de Dados (TAD) **Quadtree** em linguagem C para representação e compressão espacial de matrizes binárias ($N \times N$, onde $N$ é uma potência de 2).

* **Aluno:** Andre Luis Soares Ferreira
* **Matrícula:** 20250114428
* **Algoritmo / Estrutura:** Quadtree (Árvore Quaternária)
* **Link do Vídeo de Apresentação:** *https://youtu.be/EcwB-ObocOk*

---

## Estrutura do Repositório

* `Quadtree.h`: Interface pública do TAD `Quadtree`, contendo as assinaturas das funções de criação, contagem, reconstrução, cálculo de memória e liberação.
* `Quadtree.c`: Implementação encapsulada das estruturas (`No` e `Submatriz`) e da lógica recursiva da Quadtree.
* `main.c`: Programa principal responsável pela leitura da entrada, validação da dimensão ($N$ como potência de 2), alocação/liberação dinâmica das matrizes e exibição dos resultados.
* `exemplo.txt`, `exemplo2.txt`, `exemplo3.txt`: Arquivos de teste demonstrando diferentes cenários de divisão espacial e eficiência de compressão de memória.

---

## Como Compilar

No terminal (Linux/GCC), navegue até a pasta do projeto e execute:

```bash
gcc -Wall -Wextra -std=c11 main.c Quadtree.c -o quadtree
```

---

## Como Executar

### 1. Utilizando os arquivos de teste (Redirecionamento de Entrada)
O programa lê a dimensão $N$ seguida dos $N \times N$ valores da entrada padrão (`stdin`). Você pode executar diretamente com os exemplos incluídos no repositório:

```bash
./quadtree < exemplo.txt
```
Ou testar com as matrizes $16 \times 16$:
```bash
./quadtree < exemplo2.txt
./quadtree < exemplo3.txt
```

### 2. Entrada Manual
Execute o binário e informe os dados via teclado conforme solicitado:
```bash
./quadtree
```

### 3. Verificação de Gerenciamento de Memória (Valgrind)
Para confirmar a ausência de vazamentos de memória (*memory leaks*):
```bash
valgrind --leak-check=full ./quadtree < exemplo3.txt
```

---

## Exemplo de Entrada e Saída

### Entrada (`exemplo.txt`)
```text
4
0 0 1 1
0 0 1 1
1 0 0 0
0 1 0 0
```

### Saída Esperada
```text
Digite a dimensao N da matriz (potencia de 2): Digite os valores da matriz (4x4 com 0 e 1):

|Matriz Original|
0 0 1 1 
0 0 1 1 
1 0 0 0 
0 1 0 0 

Quantidade de nos: 9
Quantidade de folhas: 7

|Matriz Reconstruida|
0 0 1 1 
0 0 1 1 
1 0 0 0 
0 1 0 0 
Memória ocupada pela Quadtree: 360 bytes
Memória ocupada pela Matriz: 96 bytes
```