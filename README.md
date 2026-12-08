# Sistema de Atendimento de Urgência de Nova Cruz (SAU-NC)

![C++](https://img.shields.io/badge/C%2B%2B-17-blue?style=&logo=c%2B%2B)
![Build](https://img.shields.io/badge/Build-Makefile-green?style=flat-square)
![Instituição](https://img.shields.io/badge/IFRN-ADS%204º%20Período-darkgreen)
![Status](https://img.shields.io/badge/status-EmAndamento-orange)

O **SAU-NC** é um sistema de gerenciamento de triagem e atendimento hospitalar desenvolvido em C++ para simular a rotina de uma Unidade de Pronto Atendimento (UPA). O sistema aplica o **Protocolo de Manchester** para classificar a gravidade clínica dos pacientes, gerenciar a fila de espera em tempo real e gerar indicadores de desempenho do plantão.

> **Contexto Acadêmico:** Projeto desenvolvido para a disciplina de **Estrutura de Dados Lineares (EDL)** do 4º período do curso de Tecnologia em Análise e Desenvolvimento de Sistemas (ADS) no **Instituto Federal do Rio Grande do Norte (IFRN)**, com foco na implementação manual de **Listas de Prioridade (Heap)** e estruturas encadeadas.

---

## Funcionalidades Principais

* **Triagem e Atendimento:** Cadastro de pacientes com classificação de risco (1 a 5), chamada automática por maior gravidade/tempo de chegada, consulta do próximo da fila e listagem ordenada sem alterar a fila original.
* **Gestão de Pacientes:** Reclassificação manual de prioridade, registro de desistências e opção de **Desfazer (Undo)** para reverter a última operação realizada no plantão.
* **Controle de Plantão e Protocolo de Manchester:** Avanço simulado do relógio com **escalonamento automático de prioridade** (pacientes que ultrapassam o tempo máximo recomendado sobem de nível de urgência).
* **Relatório Gerencial:** Consolidação de pacientes registrados, atendidos, desistentes e em aguardo, além do tempo médio de espera por nível de risco, maior tempo registrado e atendimentos fora do prazo ideal.

---

## Estruturas de Dados Utilizadas

| Estrutura | Arquivo | Aplicação no Sistema |
| :--- | :--- | :--- |
| **Min-Heap (Fila de Prioridade)** | `Heap` | Ordena os pacientes por gravidade (1 a 5), tempo de chegada e senha, com busca e remoção rápida por ID. |
| **Pilha Encadeada** | `LinkedStack` | Armazena o histórico de ações recentes (`ARRIVAL`, `RECLASSIFY`, `DROPOUT`) para a função *Desfazer*. |
| **Fila Encadeada** | `LinkedQueue` | Registra o histórico cronológico dos pacientes já atendidos para geração de relatórios. |
| **Lista Duplamente Encadeada** | `DoublyLinkedList` | Gerencia os pacientes que desistiram do atendimento antes de serem chamados. |

---

## 📁 Estrutura do Projeto

### `main.cpp`
* Atua exclusivamente como **ponto de entrada e inicializador** do sistema, invocando o menu principal.

### `Model`
* Contém os arquivos de cabeçalho (`.hpp`) que definem o molde das entidades (`Patient`) e das estruturas de dados lineares (`Heap`, `LinkedStack`, `LinkedQueue`, `DoublyLinkedList`) utilizadas pelo sistema.

### `Controller`
* Implementa os métodos e a lógica algorítmica das classes declaradas na camada `Model`;
* Recebe e processa os dados enviados pelas telas da `View`;
* Valida as regras de negócio e integridade nas operações de **inserir**, **atualizar** e **remover** registros;
* Gerencia a reorganização da memória e retorna os dados processados para exibição.

### `View`
* Contém as telas e menus interativos de terminal do sistema (`mainMenu`, `serviceMenu`, `managePatientsMenu`, `onCallMenu`);
* Exibe os relatórios e listagens ao usuário, além de capturar e tratar as entradas necessárias para **cadastrar**, **reclassificar** ou **remover** pacientes;
* Centraliza no `mainMenu` as instâncias principais das estruturas de dados, repassando-as por referência para os submenus conforme a necessidade de cada operação.

### `Enum`
* Define os tipos enumerados (`ActionType`) utilizados para categorizar as operações registradas na pilha de histórico e permitir a funcionalidade de desfazer ações.

### `Util`
* Reúne a classe utilitária `Util` com métodos estáticos auxiliares para interface no terminal, como limpeza de tela (`clear`) e pausa de execução (`pause`) compatíveis com Windows e Linux;
* Contém o arquivo de dados pré-cadastrados (`Data.hpp`) para inicializar o sistema com pacientes fictícios (Mock) e facilitar os testes de fluxo.

---

## Como Executar

### Windows
```powershell
mingw32-make run
```

### Linux
```bash
make run
```

### Pré-requisito
* Compilador **G++** com suporte a **C++17**

---

## Uso da IA para o Desenvolvimento

* Implementação da Heap;
* Correção dos erros (duplicaidade de declaração);
* Explicação de conceitos.
