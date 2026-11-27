# SAU-NC
SAU-NC | Sistema de Atendimento de Urgência de Nova Cruz

# Para Execução

## Windows
```Shell
mingw32-make run
```

## Linux
```Bash
make run
```

# main.cpp
    - Servirá apenas como um inicializador do sistema.

# Controller
    - Recebe os dados;
    - Valida os dados quando for salvar, atualizar e remover;
    - Retorna dados salvos.

# Model
    - Contém a estrutura/molde das estruturas.

# View
    - Irá conter as telas principais do sistema;
    - Elas vão exibir dados salvos como também pedir ao usuário os dados necessários para salvar, atualizar ou excluir;
    - O mainMenu terá as instâncias das estruturas, logo as subtelas vão receber as instâncias necessárias.