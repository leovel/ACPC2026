# ACPC 2026 — Resolução dos Problemas

Soluções, em C++17, dos catorze problemas do **ACPC 2026** (*Africa & Arab Collegiate Programming Championship*).

**Autor:** Prof. Leovel Camilo Neto Arias

---

## Contexto

O ACPC é o campeonato universitário oficial de programação de África e do Mundo Árabe e constitui a etapa regional de apuramento para a final mundial do ICPC (*ICPC World Finals*). A edição de 2026 decorreu de 11 a 15 de Dezembro de 2026, em Luxor (Egipto), e contou também com equipas apuradas através do concurso nacional angolano (AoCPC 2026).

- Enunciados: <https://voidhub.co/cpc/acpc-2026>
- Limites comuns a todos os problemas: 2 s e 256 MB.

## Estrutura do repositório

```
ACPC2026.slnx              solução do Visual Studio
ACPC2026_X/
  ACPC2026_X.cpp           solução do problema X (A–N)
  ACPC2026_X.vcxproj       projecto do Visual Studio
```

## Compilação e execução

Todas as soluções foram compiladas e testadas com `g++ -O2 -std=c++17`:

```bash
g++ -O2 -std=c++17 ACPC2026_A/ACPC2026_A.cpp -o A
./A < entrada.txt
```

Cada programa lê da entrada padrão e escreve na saída padrão. Em alternativa, a solução `ACPC2026.slnx` pode ser aberta no Visual Studio.

## Quadro-resumo

| | Problema | Técnicas principais | Complexidade |
|:-:|---|---|---|
| A | Papyrus Banners | Pesquisa binária sobre a resposta, verificação gulosa | O(n log n) |
| B | Granary Roads | Decomposição heavy-light, árvores de Fenwick, pesquisa binária num caminho | O(n log n + q log² n) |
| C | The Hint Chain | Ordenação, simulação | O(m log m + n) |
| D | Bastet's Nap | Emparelhamento máximo bipartido, caminhos alternantes (geografia não orientada) | O((RC)²) |
| E | Royal Homework | Observação matemática | O(1) |
| F | Number Pyramid | Teorema de Kummer, programação dinâmica sobre bits | O(T · k · log n) |
| G | Night Watch on Aida 4 | Ordenação, pesquisa binária, probabilidade | O((n + m) log m) |
| H | Delta Canals | DSU, floresta geradora *offline*, LCA por *binary lifting*, fusão de blocos | O((n + m) log n) |
| I | Tomb Tunnels | Componentes biconexas (Tarjan, DFS iterativa) | O(n + m) |
| J | Unit Economics | Enumeração exaustiva com limites aritméticos | O(T · V^(2/3)) |
| K | Giza Workshops | Fecho de peso máximo, corte mínimo (Dinic), grafo residual | O(V² E) |
| L | Robot Lineup | Ordenação, mediana, pesquisa binária sobre função convexa | O(n log n + n log D) |
| M | Scroll Chain | Aho–Corasick, árvore virtual, HLD com árvore de segmentos, PD com contagem | O(Lσ + L log² L) |
| N | Chariot Tour | Programação dinâmica sobre máscaras de bits | O(2ⁿ · n³) |

---

## Descrição das soluções

### A — Papyrus Banners

**Problema.** Determinar o número máximo de subsequências disjuntas iguais a `ACPC` numa cadeia `s`.

**Solução.** A viabilidade de *k* faixas é monótona em *k*, o que permite uma pesquisa binária sobre a resposta no intervalo [0, |s|/4]. Para *k* fixo, uma passagem gulosa da esquerda para a direita aceita até *k* letras `A`; um `C` ocupa a segunda posição de uma faixa se existir um `A` disponível e, caso contrário, a quarta posição se existir um `P` disponível; um `P` exige um primeiro `C` disponível. O valor *k* é viável se forem completadas *k* faixas.

**Complexidade.** O(|s| log |s|) em tempo; O(|s|) em memória.

### B — Granary Roads

**Problema.** Numa árvore ponderada com celeiros que se activam e desactivam, calcular o mínimo, sobre os vértices *c* do caminho *a*–*b*, da soma das distâncias de *c* aos celeiros activos.

**Solução.**
- Com a árvore enraizada, f(c) = Σ dist(g) + t · dist(c) − 2 · Σ_{e ∈ raiz→c} w_e · cnt_e, onde *t* é o número de celeiros activos e cnt_e o número de celeiros na subárvore abaixo da aresta *e*.
- A decomposição heavy-light (HLD) reduz o caminho raiz→v a O(log n) intervalos contíguos. Duas árvores de Fenwick suportam a actualização de cnt num intervalo e a consulta de Σ w · cnt, com recurso aos prefixos dos pesos; uma terceira conta os celeiros por subárvore.
- f é convexa ao longo de qualquer caminho: avançar de *u* para o vizinho *x* só reduz o custo se o lado de *x* contiver mais de metade dos celeiros (mediana ponderada). O ponto óptimo é localizado por pesquisa binária sobre a posição no caminho, com o LCA e o *k*-ésimo antecessor obtidos pela própria HLD.

**Complexidade.** O(n log n) de pré-processamento; O(log² n) por evento; O(n) em memória.

### C — The Hint Chain

**Problema.** Propagar uma pista através de mensagens datadas, com o limite de *k* reenvios por emissor, e contar quantos formandos a conhecem no fim.

**Solução.** Ordenação das mensagens por instante e simulação directa: a mensagem (u, v) transmite a pista se *u* a conhece e ainda não esgotou as *k* utilizações.

**Complexidade.** O(m log m + n).

### D — Bastet's Nap

**Problema.** Numa grelha, a partir da célula *s*, dois jogadores movem alternadamente uma peça para uma célula livre adjacente e ainda não visitada; perde quem não puder mover. Para cada *s*, contar as células *b* cujo bloqueio dá a vitória ao segundo jogador.

**Solução.**
- O jogo é uma instância de geografia não orientada sobre vértices. Resultado clássico: o primeiro jogador vence se e só se *s* pertence a todos os emparelhamentos máximos. O segundo jogador vence, portanto, se existir um emparelhamento máximo que deixe *s* livre.
- A grelha é um grafo bipartido (coloração em xadrez). O emparelhamento máximo inicial é obtido por caminhos de aumento encontrados por BFS.
- Para cada célula *b*: remove-se *b* e repara-se o emparelhamento com um único caminho de aumento a partir do antigo par de *b*. Uma BFS alternante a partir de todos os vértices livres (x → vizinho y → par de y) determina os vértices livres em algum emparelhamento máximo de G − b; cada um destes vértices recebe +1.

**Complexidade.** Com V = R · C células e grau máximo 4: O(V) por célula bloqueada, O(V²) no total; O(V) em memória.

### E — Royal Homework

**Problema.** Escrever *n* na base *n*.

**Solução.** Como n = 1 · n¹ + 0 · n⁰, a representação é sempre `10`.

**Complexidade.** O(1).

### F — Number Pyramid

**Problema.** Contar, módulo 10⁹ + 7, os coeficientes binomiais C(r, i), com 0 ≤ i ≤ r < n, divisíveis por 2^k, para n ≤ 10¹⁸.

**Solução.**
- Teorema de Kummer: o expoente de 2 na factorização de C(a + b, a) é igual ao número de transportes na soma binária a + b.
- O problema reduz-se a contar pares (a, b) ≥ 0 com a + b ≤ n − 1 e pelo menos *k* transportes.
- Programação dinâmica sobre os bits, do menos para o mais significativo, com estado (transporte, número de transportes limitado a *k*, comparação de a + b com n − 1 nos bits já processados).

**Complexidade.** O(T · k · log n) em tempo; O(k) em memória.

### G — Night Watch on Aida 4

**Problema.** Calcular, como fracção irredutível, a probabilidade de vitória num confronto entre dois dados, com novo lançamento em caso de empate.

**Solução.** Com os empates eliminados por repetição, P = V / (V + D), em que *V* e *D* são os números de pares de faces vencedores e perdedores. As faces do segundo dado são ordenadas e, para cada face do primeiro, as contagens obtêm-se por pesquisa binária (`lower_bound` / `upper_bound`). A fracção é simplificada pelo máximo divisor comum; o caso V + D = 0 produz −1.

**Complexidade.** O((n + m) log m).

### H — Delta Canals

**Problema.** Após cada adição de uma aresta, indicar o número de pontos de articulação do grafo.

**Solução.**
- Processamento *offline*: um DSU sobre a ordem de inserção separa as arestas de árvore (que unem componentes distintas) das restantes. As primeiras formam uma floresta geradora do grafo final, enraizada por BFS, com LCA por *binary lifting*.
- Os blocos (componentes biconexas) são mantidos como conjuntos de arestas de árvore num segundo DSU. Para cada vértice *v*, cnt[v] é o número de blocos incidentes; *v* é ponto de articulação se e só se cnt[v] ≥ 2.
- Uma aresta de árvore cria um bloco novo. Uma aresta que não é de árvore (u, v) funde todos os blocos do caminho u–LCA–v; cada fusão decrementa cnt do vértice partilhado pelos blocos fundidos.
- Cada fusão reduz o número de blocos, pelo que o total de fusões é O(n).

**Complexidade.** O((n + m) log n) em tempo; O(n log n) em memória.

### I — Tomb Tunnels

**Problema.** Contar os pares {u, v} ligados que se tornam desligados com a remoção de algum terceiro vértice.

**Solução.** Dois vértices não separáveis por nenhum vértice são exactamente os que partilham um bloco (componente biconexa). Como dois blocos partilham no máximo um vértice, cada par é contado uma só vez:

> resposta = Σ_componentes C(|C|, 2) − Σ_blocos C(|B|, 2)

Os blocos são obtidos pelo algoritmo de Tarjan (`tin` / `low` com pilha de arestas), numa DFS iterativa; as arestas múltiplas são tratadas através do identificador da aresta para o pai.

**Complexidade.** O(n + m).

### J — Unit Economics

**Problema.** Minimizar a área 2(ab + bc + ca), com *a*, *b*, *c* inteiros positivos e abc ≥ V.

**Solução.** Sem perda de generalidade, a ≤ b ≤ c. Daí resulta a ≤ ⌈∛V⌉ e b ≤ ⌈√(V/a)⌉; para cada par (a, b), o valor óptimo é c = max(b, ⌈V / (ab)⌉). Todos os pares admissíveis são enumerados.

**Complexidade.** Σ_{a ≤ ∛V} √(V/a) = O(V^(2/3)) por pedido, cerca de 2 · 10⁶ iterações para V = 10⁹.

### K — Giza Workshops

**Problema.** Seleccionar oficinas de lucro máximo, com dependências obrigatórias e dependências com penalização, e classificar cada oficina como presente em todas (`A`), em alguma (`S`) ou em nenhuma (`N`) das soluções óptimas.

**Solução.**
- Formulação como problema de selecção de projectos (fecho de peso máximo): s → i com capacidade p_i, se p_i > 0; i → t com capacidade −p_i, se p_i < 0; u → v com capacidade infinita (dependência obrigatória) ou *c* (penalização).
- Valor óptimo = Σ max(p_i, 0) − corte mínimo, calculado pelo algoritmo de Dinic.
- As soluções óptimas correspondem aos cortes mínimos. Os vértices alcançáveis a partir de *s* no grafo residual formam o menor lado-fonte e pertencem a todas as soluções (`A`); os vértices que alcançam *t* no grafo residual não pertencem a nenhuma (`N`); os restantes pertencem a pelo menos uma (`S`).

**Complexidade.** Dinic: O(V² E) no pior caso, com V = n + 2 e E = n + m; as duas BFS finais são O(V + E).

### L — Robot Lineup

**Problema.** Deslocar *n* robôs para as posições de uma progressão aritmética s, s + d, …, s + (n − 1)d, com d > 0, de modo a minimizar a distância total percorrida.

**Solução.**
- Com as posições ordenadas, a atribuição óptima associa o *i*-ésimo robô ao *i*-ésimo termo da progressão (argumento de troca).
- Para *d* fixo, o custo é Σ |y_i − s|, com y_i = x_i − i · d, minimizado quando *s* é a mediana de *y* (`nth_element`).
- g(d) = min_s Σ |x_i − i · d − s| é convexa em *d*. Uma pesquisa binária sobre o sinal de g(d + 1) − g(d) determina o mínimo em d ∈ [1, 4 · 10⁶].

**Complexidade.** O(n log n + n log D), com D = 4 · 10⁶.

### M — Scroll Chain

**Problema.** Numa lista de títulos com pesos, determinar a subsequência de peso máximo em que cada título ocorre exactamente uma vez como subcadeia do seguinte, e contar as cadeias óptimas módulo 998244353.

**Solução.**
- Programação dinâmica pela ordem da lista: best(i) = w_i + max(0, max{best(j) : j < i, s_j ocorre exactamente uma vez em s_i}), com o número de cadeias associado a cada valor (pares (valor, contagem)).
- Autómato de Aho–Corasick sobre todos os títulos. Para cada nó, `termL` indica o título mais longo que é sufixo do prefixo correspondente; os títulos formam uma árvore em que o pai de cada título é o seu maior sufixo próprio que também é título.
- O percurso de s_i no autómato produz uma marca por posição. O número de ocorrências de um título *t* em s_i é o número de marcas na subárvore de *t*. Os títulos com exactamente uma ocorrência situam-se no caminho que vai de cada marca de multiplicidade 1 até ao LCA mais profundo com as marcas vizinhas na ordem DFS, exclusive (técnica da árvore virtual).
- O máximo com contagem nesses caminhos obtém-se por HLD com árvore de segmentos iterativa; best(i) é depois inserido na posição do título s_i.

**Complexidade.** Com L = Σ |s_i| e σ = 26: O(Lσ + L log² L) em tempo; O(Lσ) em memória.

### N — Chariot Tour

**Problema.** Determinar o caminho hamiltoniano de pontuação máxima, em que a pontuação soma as estradas entre aldeias consecutivas e, adicionalmente, a estrada entre c_j e c_{j+2} sempre que exista.

**Solução.** Programação dinâmica sobre máscaras de bits com estado (conjunto visitado, penúltimo vértice, último vértice), necessário para contabilizar o bónus c_j–c_{j+2}. A transição para um novo vértice *c* acrescenta w(l, c) e, se existir, w(p, c). A resposta é o melhor estado com a máscara completa, ou −1 se não existir nenhum.

**Complexidade.** O(2ⁿ · n³) em tempo (cerca de 4,5 · 10⁷ operações para n = 14); O(2ⁿ · n²) em memória.

---

## Autor

**Prof. Leovel Camilo Neto Arias**
