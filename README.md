# SAU-NC
> **Sistema de Atendimento de Urgência de Nova Cruz**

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

---

## Estrutura do Projeto

### `main.cpp`
* Atua exclusivamente como **inicializador** do sistema.

### `Model`
* Contém a definição e o molde das entidades e estruturas de dados do sistema.

### `Controller`
* Recebe os dados enviados pelas telas;
* Valida as informações nas operações de **salvar**, **atualizar** e **remover**;
* Processa e retorna os dados armazenados.

### `View`
* Contém as telas e menus principais do sistema;
* Exibe os dados salvos e solicita ao usuário as entradas necessárias para **salvar**, **atualizar** ou **excluir** registros;
* Centraliza no `mainMenu` as instâncias das estruturas, repassando-as para as subtelas conforme necessário.