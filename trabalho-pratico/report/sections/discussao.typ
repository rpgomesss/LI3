= Discussão

//Nesta secção 

== Modularidade e Encapsulamento
A implementação do sistema seguiu rigorosamente os princípios de modularidade e encapsulamento, fundamentais para garantir a manutenção, escalabilidade e robustez do código desenvolvido. O sistema foi estruturado em módulos bem definidos, cada um com responsabilidades específicas e isoladas. A separação entre ficheiros de interface (.h) e implementação (.c) foi mantida consistentemente, assegurando que os detalhes de implementação permanecem ocultos. Esta abordagem permitiu que alterações internas a um módulo não propagassem efeitos colaterais para outros componentes do sistema. Os gestores foram implementados como camadas de abstração que ocultam completamente as estruturas de dados subjacentes. Esta opacidade permite otimizações futuras sem impacto nos módulos dependentes. As estruturas de dados foram encapsuladas através do uso sistemático de tipos opacos. Nos ficheiros de interface, as estruturas são declaradas apenas como ponteiros incompletos (por exemplo, ```typedef struct flight_manager FlightManager;```), impedindo que código "cliente" aceda diretamente aos campos internos. O acesso aos dados é mediado exclusivamente por funções getter/setter, garantindo validação e controlo de acesso. Este padrão revelou-se particularmente valioso durante a transição da Fase 1 para a Fase 2, quando foi necessário fazer ajustes em determinados módulos.

== Estruturas de dados
A seleção de estruturas de dados foi orientada pela análise cuidadosa dos padrões de acesso exigidos por cada query, procurando otimizar o compromisso entre complexidade temporal, espacial e simplicidade de implementação. Assim, utilizamos diferentes estruturas de dados nos diversos módulos.

No *gestor dos aeroportos* utilizamos uma _hash table_. Esta escolha justifica-se pela necessidade de consultas frequentes por identificador nas queries Q1, Q3 e Q6.

No *gestor das aeronaves* utilizamos duas _hash tables_ e um _array_. Uma das tabelas é puramente auxiliar, sendo eliminada quando o array é criado. Ao pré-calcular este array, que é transversal na query 2, obtivemos um bom desempenho nesta mesma query.

No *gestor dos voos* utilizamos uma _hash table_, uma árvore e uma estrutura dedicada às estatísticas das companhias aéreas. Combina, assim, três estruturas complementares:
- *Hash table de voos*: indexação primária por `flight_id` para consultas diretas.
- *Árvore binária balanceada* (`GTree`): índice temporal `departures_by_day` que mapeia datas (formato inteiro `YYYYMMDD`) para hash tables de aeroportos, permitindo consultas por intervalo na Q3 com complexidade O(k + log n).
- *Estrutura de estatísticas de companhias* (`AirlineStatsManager`): combina hash table para agregação incremental durante parsing e array ordenado para materialização final do top N na Q5, com cálculo de médias pré-arredondadas a 3 casas decimais.


No *gestor dos passageiros* utilizamos três _hash tables_. A _Hash table_ principal mapeia `document_number` para objetos `Passenger`.
O índice por nacionalidade é uma estrutura de dois níveis onde cada nacionalidade mapeia para uma hash table de aeroportos e respetivas contagens, otimizando a Q6 para O(m) onde m é o número de passageiros dessa nacionalidade.
O índice temporal semanal mapeia `weekId` (inteiro derivado da data via `getWeekId()`) para estruturas `WeekTop10`, cada uma contendo um `GArray` ordenado dos 10 passageiros com maior gasto. Esta estrutura suporta a Q4, mantendo tops parciais que são agregados no processamento final da query.

Estas escolhas de estruturas de dados revelaram-se cruciais para um bom desempenho nas queries.

== Análise de desempenho

#image("../images/1.png", width: 10cm)
#v(2cm)
#image("../images/2.png", width: 10cm)
#v(2cm)
#image("../images/3.png", width: 10cm)
#v(2cm)


