# Algoritmo Genético para o Problema de Escalonamento de Equipes de Enfermagem

Código-fonte do Algoritmo Genético (AG) desenvolvido no Trabalho de Conclusão de Curso
*Desenvolvimento de um Algoritmo Genético para o Problema de Escalonamento de Equipes de Enfermagem*,
de **Cauã Felipe Ziotti Tamiozzo**, com orientação de **Árton Pereira Dorneles**, no Instituto
Federal Farroupilha – Campus Frederico Westphalen (2026).

O AG monta escalas de trabalho de 28 dias para equipes de 60 enfermeiros, seguindo os requisitos
definidos por Portella e Dorn (2014) para os hospitais públicos de Porto Alegre. Nas 33 instâncias
da NSPLib usadas no trabalho, ele obteve escalas factíveis em 19 das 21 instâncias que admitem
solução, com desvio médio de 4,40% em relação ao ótimo do CPLEX.

## O problema

Em cada dia, cada enfermeiro recebe um de quatro turnos: manhã (M), tarde (T), noite (N) ou
folga (–). Os requisitos fortes precisam ser atendidos para que a escala seja factível; os fracos
devem ser atendidos o tanto quanto possível.

| Requisito | Descrição | Tipo |
|---|---|---|
| H1 | cada enfermeiro trabalha em no máximo um turno por dia | forte |
| H2 | a cobertura mínima de cada turno deve ser atendida | forte |
| H3 | o enfermeiro que trabalha no turno da noite não trabalha no dia seguinte | forte |
| H4 | cada enfermeiro tem ao menos uma folga não obrigatória a cada sete dias | forte |
| S1 | as preferências dos enfermeiros devem ser atendidas | fraco |
| S2 | o número de enfermeiros em um turno não deve exceder a cobertura mínima | fraco |

A função objetivo, que deve ser minimizada, é calculada em `Solucao::fitness()`:

```math
f = \pi \cdot S_1 + \lambda \cdot S_2 + \theta \cdot (H_2 + H_3 + H_4), \qquad \pi = 0{,}46,\quad \lambda = 0{,}54,\quad \theta = 10^5
```

- **S1** é a soma das preferências de todas as alocações. Quanto maior a preferência, menos o
  enfermeiro deseja aquele turno.
- **S2** e **H2** somam, para cada dia e turno, o quadrado do excesso e do déficit de enfermeiros
  em relação à cobertura mínima, respectivamente.
- **H3** e **H4** contam as violações das regras do turno da noite e da folga semanal.
- **H1** não aparece na função porque é garantido pela representação.

Como cada violação de requisito forte soma 100.000 ao custo, um valor acima de 100.000 indica
uma escala infactível.

## Como o AG funciona

Cada indivíduo é uma escala completa, codificada como uma matriz de enfermeiros × dias (60 × 28
nas instâncias usadas) em que cada posição guarda um turno.

| Etapa | Como é feita | No código |
|---|---|---|
| População inicial | turnos sorteados ao acaso, sem heurística construtiva ou de reparo | construtor de `Solucao` |
| Avaliação | função objetivo acima; escalas infactíveis continuam na população, penalizadas | `Solucao::fitness()` |
| Seleção | torneio binário; empates são decididos por sorteio | `Populacao::torneio()` |
| Cruzamento | dois pontos de corte sobre os dias; o trecho do meio é trocado entre os pais e gera dois filhos | `Populacao::cruzamento_dois_pontos()` |
| Mutação | com probabilidade *p<sub>m</sub>* por filho, sorteia um enfermeiro e um dia e troca o turno por outro | `Solucao::mutacao()` |
| Elitismo | os ⌈*e* · *n*⌉ melhores indivíduos passam direto para a próxima geração | `Populacao::melhoresIndices()` |
| Parada | tempo limite de 300 s; retorna a melhor escala encontrada | laço principal em `main.cpp` |

Como a taxa de mutação vale para o indivíduo, e não para cada posição, valores que parecem altos
perturbam pouco a escala. Com *p<sub>m</sub>* = 50%, por exemplo, em média metade dos filhos tem
uma única posição trocada.

![Cruzamento de dois pontos](docs/cruzamento.png)

*Cruzamento de dois pontos em uma escala com 4 enfermeiros e 8 dias, com cortes em c1 = 3 e
c2 = 6. As cores indicam de qual dos pais cada dia foi herdado.*

## Requisitos

- Compilador `g++` com suporte a C++11. Os experimentos foram feitos no Windows 11, com o
  MinGW (GCC 6.3).
- PowerShell, para rodar os lotes de testes com `rodar_configs.ps1`.

## Instâncias

As instâncias não estão no repositório. Elas são do conjunto N60 da
[NSPLib](https://www.projectmanagement.ugent.be/research/personnel_scheduling/nsp) (Vanhoucke e
Maenhout, 2007). Para obtê-las, baixe o arquivo `NSPLib.zip` nessa página e copie os arquivos
`.nsp` do conjunto N60 para uma pasta `instancias/` na raiz do projeto.

O trabalho usa as mesmas 33 instâncias selecionadas por Portella e Dorn (2014). Na ordem dos Ids
1 a 33 da tabela de resultados do artigo, são elas:

```
138 507 849 365 869 749 505 512 494 25 144 646 418 298 439 302 290
798 665 906 58 177 229 441 710 593 832 340 818 575 946 681 232
```

Cada arquivo traz, nesta ordem:

1. o número de enfermeiros, de dias e de turnos (`60 28 4`);
2. a cobertura mínima de cada turno (M, T, N e folga), uma linha por dia;
3. as preferências de cada enfermeiro por cada turno, uma linha por enfermeiro e dia.

## Compilar e executar

```
g++ -std=c++11 -O3 main.cpp Crono.cpp -o teste.exe
```

```
.\teste.exe [instancia] [populacao] [mutacao] [elitismo] [arquivo_saida]
```

| Argumento | Padrão | Descrição |
|---|---|---|
| `instancia` | `instancias/138.nsp` | arquivo da instância |
| `populacao` | `700` | número de indivíduos |
| `mutacao` | `0.5` | probabilidade de mutação de cada filho, de 0 a 1 |
| `elitismo` | `0.01` | fração da população mantida como elite, de 0 a 1 |
| `arquivo_saida` | `convergencia.csv` | arquivo da curva de convergência |

Os valores padrão são os da configuração adotada no artigo: população de 700, mutação de 50% e
elitismo de 1%. As taxas usam ponto decimal. Para mudar o tempo limite, compile com, por exemplo,
`-DTEMPO_LIMITE=60` (em segundos).

### Saída

O terminal mostra a semente, a configuração e, a cada 100 gerações, o número da geração, o
melhor valor encontrado até ali e o melhor da população atual. Um exemplo, com
`.\teste.exe instancias/144.nsp`:

```
seed usada: 74791
config: pop=700 mut=0.5 elit=0.01 saida=convergencia.csv
100, 14514957.420000, 14514957.420000
200, 4216063.200000, 4216063.200000
...
13200, 13099.880000, 13099.880000

tempo total: 00:05:00.019
total de geracoes executadas: 13221

resultado final - melhor: 13099.880000
```

A semente é sorteada a partir do relógio a cada execução e não pode ser passada por argumento.

O arquivo de saída é um CSV separado por `;`, com as colunas `inst;geracao;melhor`. Ele traz uma
linha para a geração 0 e outra a cada 100 gerações, sempre com o melhor valor encontrado até
ali. O arquivo é aberto para acréscimo: várias execuções com o mesmo arquivo ficam uma depois da
outra, e o cabeçalho só é escrito quando o arquivo é criado.

## Reproduzir os experimentos

O script `rodar_configs.ps1` roda cada configuração da lista `$configs` três vezes nas 33
instâncias. Ele precisa ser executado na raiz do projeto, com o `teste.exe` compilado e a pasta
`instancias/` preenchida:

```
powershell -ExecutionPolicy Bypass -File .\rodar_configs.ps1
```

- **Resultados:** cada configuração ganha uma pasta dentro de `$base`, com
  `convergencia_exec<N>.csv` e `log_exec<N>.txt`. O log guarda a saída completa do programa,
  inclusive a semente.
- **Interrupção:** se o script for interrompido, basta rodá-lo de novo. As execuções já
  terminadas são puladas e a que ficou pela metade recomeça do zero.
- **Suspensão:** enquanto roda, o script impede que o Windows entre em suspensão por
  inatividade, pois o tempo limite é medido no relógio.
- **Duração:** cada execução das 33 instâncias leva cerca de 2h45 (33 × 300 s), ou seja, cerca
  de 8h15 por configuração.

Para testar outras configurações, edite `$base` e a lista `$configs` no início do script.

## Resultados

Resumo da comparação feita no artigo. O *gap* é o desvio percentual da média das execuções em
relação ao ótimo do CPLEX, e a média considera, para cada método, apenas as instâncias em que ele
obteve escala factível.

| Método | Instâncias factíveis resolvidas (de 21) | *Gap* médio |
|---|---|---|
| CPLEX | 21 | ótimo |
| Busca Tabu (Portella e Dorn, 2014) | 20 | 4,75% |
| *Simulated Annealing* (Ferreira e Dorneles, 2019) | 21 | 2,94% |
| **AG (este repositório)** | 19 | 4,40% |

A Busca Tabu, o *Simulated Annealing* e o AG foram executados nas mesmas condições: no mesmo
computador, com 300 s de tempo limite e três execuções por instância. Os valores ótimos do CPLEX
são os reportados por Ferreira e Dorneles (2019). Os códigos da Busca Tabu e do *Simulated
Annealing* foram cedidos pelas autoras desses trabalhos e não fazem parte deste repositório.

## Estrutura do repositório

| Arquivo | Conteúdo |
|---|---|
| `main.cpp` | leitura dos argumentos, laço das gerações, elitismo, critério de parada e gravação da convergência |
| `solucao.h` | `Solucao` (escala, função objetivo e mutação) e `Populacao` (torneio, cruzamento e seleção da elite) |
| `instancia.h` | leitura dos arquivos `.nsp` |
| `Crono.h`, `Crono.cpp` | cronômetro do tempo limite e geração da semente |
| `rodar_configs.ps1` | execução em lote das configurações nas 33 instâncias |
| `docs/` | figura usada neste README |

## Referências

- FERREIRA, K. L. C.; DORNELES, Á. P. Escalonamento de equipes de enfermagem utilizando
  *simulated annealing*. In: Anais do 51.º Simpósio Brasileiro de Pesquisa Operacional (SBPO),
  Limeira, 2019.
- PORTELLA, V. S.; DORN, M. Escalonamento de equipes de enfermagem utilizando busca tabu. In:
  Anais do 46.º Simpósio Brasileiro de Pesquisa Operacional (SBPO), Salvador, 2014. p. 1879–1888.
- VANHOUCKE, M.; MAENHOUT, B. NSPLib – a nurse scheduling problem library: a tool to evaluate
  (meta-)heuristic procedures. In: Operational research for health policy: making better
  decisions, 2007. p. 151–165.

## Como citar

```bibtex
@misc{tamiozzo2026,
  author       = {Cauã Felipe Ziotti Tamiozzo and Árton Pereira Dorneles},
  title        = {Desenvolvimento de um Algoritmo Genético para o Problema de Escalonamento de Equipes de Enfermagem},
  year         = {2026},
  note         = {Trabalho de Conclusão de Curso, Instituto Federal Farroupilha -- Campus Frederico Westphalen},
  howpublished = {\url{https://github.com/CauaZiotti/algorithmGenetic-tcc}}
}
```
