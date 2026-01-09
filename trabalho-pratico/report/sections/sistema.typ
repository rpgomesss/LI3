= Sistema


#image("../images/Fase2.png", width: 13.5cm)

#v(2cm)

Após a conclusão da primeira fase do projeto e a análise dos resultados obtidos, identificámos diversos aspetos a melhorar e novos desafios a enfrentar na segunda fase. Foram detetados erros na implementação anterior, nomeadamente inconsistências no tratamento de certos dados e ineficiências em algumas estruturas de dados que comprometiam o desempenho em datasets de maior dimensão. Além disso, a falta de modularidade em determinados componentes dificultava a manutenção e extensão do código.

Os novos desafios propostos para esta segunda fase incluíam a implementação de queries adicionais mais complexas, que exigiam novas estruturas de dados e algoritmos mais sofisticados, bem como a criação de um programa interativo que permitisse ao utilizador executar queries de forma dinâmica e exploratória. Perante estes requisitos, tornou-se evidente a necessidade de reestruturar significativamente a arquitetura do sistema.
Após momentos de discussão e análise das lições aprendidas na primeira fase, determinámos que seria fundamental criar um diagrama de funcionamento melhorado que refletisse uma arquitetura mais modular e robusta. Ficaram assim estipulados os módulos essenciais para o comportamento da aplicação e também as dependências entre eles, resultando no diagrama acima apresentado.

O diagrama ilustra de forma estruturada o funcionamento geral do sistema desenvolvido. Nesta segunda fase, e de modo a melhorar a modularidade e organização do código, foram introduzidos novos módulos que centralizam responsabilidades específicas, nomeadamente o módulo de I/O e o módulo de Catálogo.
O processo inicia-se com a receção dos datasets contendo a informação base necessária para o povoamento. O módulo de I/O assume agora um papel central na arquitetura, sendo responsável por toda a comunicação entre o sistema e o exterior. Este módulo gere a leitura dos ficheiros de entrada (inputs e datasets), coordena o fluxo de informação entre os diferentes componentes do sistema e controla a escrita dos resultados (outputs). Esta centralização permite uma gestão mais eficiente e organizada de todas as operações de entrada e saída.

Os dados lidos são interpretados pelo módulo parser, responsável por filtrar, validar e transformar as entradas em formatos internos adequados conforme os parâmetros fornecidos de todos os atributos. Após o tratamento inicial, a informação é encaminhada para o módulo de Catálogo.

O módulo de Catálogo constitui uma camada de abstração que centraliza o acesso e a gestão de todas as estruturas de dados do sistema. Este módulo funciona como um intermediário entre o módulo de I/O e os gestores específicos, coordenando a distribuição da informação processada e fornecendo uma interface unificada para consulta e manipulação dos dados. O Catálogo comunica diretamente com os diferentes gestores do sistema: aeroportos, aeronaves, voos, passageiros e reservas. Esta organização promove o desacoplamento entre módulos e facilita futuras extensões ou modificações do sistema.

Cada gestor fica responsável por um conjunto distinto de entidades e funciona como componente especializado da aplicação, assegurando a criação, consulta e atualização dos dados de cada domínio específico. Cada gestor dispõe de estruturas próprias onde os dados processados são armazenados e organizados. Nesta segunda fase, foi igualmente criadas e otimizadas estruturas de dados para todos os gestores em questão, conforme as necessidades das novas queries propostas. A escolha de cada organização teve como norma a análise do que cada querie iria necessitar, permitindo que o programa execute operações de forma eficiente e modular.

Por fim, através do módulo de I/O, inicia-se a receção dos inputs e nomeadamente das queries fornecidas. O módulo de Queries processa, divide e interpreta cada pedido, comunicando com os diferentes gestores apropriados para buscar todas as informações necessárias  e produzindo os outputs que constituem os resultados pretendidos. 

O módulo de Utils fornece funções auxiliares transversais utilizadas por diversos componentes do sistema.

O programa principal, o programa de testes e o novo programa interativo funcionam sobre esta mesma estrutura modular. O programa interativo, desenvolvido especificamente para esta segunda fase, segue uma estrutura paralela ao programa principal, permitindo ao utilizador interagir com o sistema de forma dinâmica através de uma interface em modo de texto. Este programa possibilita a execução de queries individuais, a visualização imediata dos resultados e a exploração dos dados de forma flexível, sem a necessidade de preparar ficheiros de input previamente. O programa de testes estende a execução ao medir os tempos de processamento de cada query e avaliar a utilização de memória, permitindo assim uma análise detalhada da eficiência do sistema.

Em conjunto, o diagrama demonstra o fluxo completo de informação no programa, desde a leitura e preparação dos dados até à produção das respostas finais, evidenciando uma arquitetura organizada, modular e coerente com os objetivos do projeto. A introdução dos módulos de I/O e Catálogo reforça a separação de responsabilidades e melhora significativamente a manutenibilidade e escalabilidade da aplicação.
