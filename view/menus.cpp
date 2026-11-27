// exibe todos os pedidos da lista
void DoublyLinkedList::showOrders() const {
    if (isEmpty()) {
        cerr << "Erro: Lista vazia!" << endl;
        return;
    }

    NodeList* current = head;
    int quantatyOrders = 0, invoicing = 0;

    cout << "============== LISTAGEM DE PEDIDOS ==============" << endl;
    while (current != nullptr) {
        
        // Visualização detalhada de cada pedido presente na lista
        cout << "-------------------------------------------------" << endl;
        current->data.showOrder();
        cout << "-------------------------------------------------" << endl;
        
        // Faturamento - somatório dos valores totais dos pedido
        invoicing += current->data.getTotal();
        
        // Quantitade total de pedidos
        quantatyOrders++;
        
        // Navega para o proximo pedido
        current = current->next;
    }
    
    cout << "=-=-=-=-=-=-=-=-= RELATORIO GERAL =-=-=-=-=-=-=-=" << endl;
    cout << " > Quantidade Total de Pedidos: " << quantatyOrders << endl;
    cout << " > Faturamento: R$" << invoicing << endl;
    cout << "=================================================" << endl;

}

void DoublyLinkedList::menuSearchOrder() {
    if (this->isEmpty()) {
        cout << "\n # o de pedidos vazio! #" << endl;
        TerminalUtils::pause();
        return;
    }

    int numberOrder;

    cout << "\n > Informe o pedido: ";
    cin >> numberOrder;

    NodeList* node = this->search(numberOrder);

    // Verifica se o pedido foi encontrado
    if (node == nullptr) {
        cout << "\n # Erro: Pedido nao encontrado! #" << endl;
        TerminalUtils::pause();
        return;
    }

    TerminalUtils::clear();
    cout << "=-=-=-=-=-=-=-=-=-=-=-==-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
    node->data.showOrder();
    cout << "=-=-=-=-=-=-=-=-=-=-=-==-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
    TerminalUtils::pause();
}

void DoublyLinkedList::menuRemoveOrder() {
    int optionRemove, numberOrder;
    
    cout << "\n > Informe o pedido: ";
    cin >> numberOrder;

    NodeList* node = this->search(numberOrder);

    if (node != nullptr) {
        do {
            TerminalUtils::clear();
            cout << "================ REMOVER PEDIDO ================" << endl;
            node->data.showOrder();
            cout << "------------------------------------------------" << endl;
            cout << " #    Deseja confirmar a remocao do pedido?   # " << endl;
            cout << "------------------------------------------------" << endl;
            cout << "| [1] Confirmar Acao             [0] Cancelar  |" << endl;
            cout << "================================================" << endl;
            cout << " > Escolha uma opcao: ";
    
            cin >> optionRemove;
    
            switch (optionRemove) {
                case 1: {
                    this->removeOrder(numberOrder);
                    return;
                }
                case 0:
                    cout << "\nOperacao cancelada." << endl;
                    TerminalUtils::pause();
                    break;
                    
                default:
                    cout << "\n # Erro: Opcao invalida!" << endl;
                    TerminalUtils::pause();
                    break;
            }
        } while (optionRemove != 0);
    } else {
        TerminalUtils::pause();
        return;
    }
}

// Funções de Exibição de Menu

void DoublyLinkedList::menuExibirOrders() {
    cout << "============= O DE PEDIDOS =============" << endl;
    if (this->isEmpty()) {
        cout << "        # o de Pedidos Vazio #       " << endl;
        cout << "================================================" << endl;
        TerminalUtils::pause();
        return;
    }

    int option;
    int index = head->data.getNumber();

    do {
        TerminalUtils::clear();
        cout << "============= O DE PEDIDOS =============" << endl;
        this->search(index);
        cout << "------------------------------------------------" << endl;
        cout << "| [1] Anterior     [0] Voltar     [2] Proximo  |" << endl;
        cout << "| [3] Deletar      [4] Relatorio  [5] Buscar   |" << endl;
        cout << "================================================" << endl;
        cout << " > Escolha uma opcao: ";

        cin >> option;

        switch (option) {
            case 1: {
                int prev = this->previousOrder(index);
                if (prev > 0) {
                    index = prev;
                }
                break;
            }

            case 2: {
                int next = this->nextOrder(index);
                if (next > 0) {
                    index = next;
                }
                break;
            }

            case 3: {
                // Guarda o próximo pedido antes de remover o atual
                int next = this->nextOrder(index);

                menuRemoveOrder();

                // Se o pedido atual foi removido, atualiza a navegação
                if (this->search(index) == nullptr) {
                    if (this->isEmpty()) {
                        break;
                    }

                    // Se ainda houver pedidos, seleciona um válido
                    if (this->search(next) != nullptr) {
                        index = next;
                    } else {
                        index = head->data.getNumber();
                    }
                }
                break;
            }

            case 4: {
                TerminalUtils::clear();
                this->showOrders();
                TerminalUtils::pause();
                break;
            }
            
            case 5: {
                menuSearchOrder();
                break;
            }

            case 0:
                break;

            default:
                cerr << "\n # Erro: Opcao invalida!" << endl;
                break;
        }

    } while (option != 0);
}






















// Funções de Exibição de Menu
void LinkedQueue::menuOperacoesBalcao() {
    int option;

    do {
        TerminalUtils::clear();

        cout << "============ GERENCIAR FILA PEDIDOS ============" << endl;
        this->showOrders();
        cout << "------------------------------------------------" << endl;
        cout << "| [1] Adicionar Novo Pedido  [4] Buscar Pedido |" << endl;
        cout << "| [2] Remover Pedido         [0] Sair          |" << endl;
        cout << "| [3] Gerenciar Pedido                         |" << endl;
        cout << "================================================" << endl;
        cout << " > Escolha uma opcao: ";
        cin >> option;

        switch (option) {
            case 1:
                // Adicionar Novo Pedido
                menuRegisterOrder();
                break;
            case 2:
                // Inativa um pedido
                menuRemoveOrder();
                break;
            case 3:
                menuManageOrder();
                break;
            case 4:
                menuSearchOrder();
                break;
            case 0:
                cout << "\nOperacao cancelada." << endl;
                TerminalUtils::pause();
                break;
            default:
                cerr << "\n # Erro: Opcao invalida!" << endl;
                TerminalUtils::pause();
                break;
        }
    } while (option != 0);
}

void LinkedQueue::carrinho(const vector<int>& quantatyItems) {
    vector<string> menuNames = {"Cachorro Quente", "Batata Frita", "Hamburguer", "Pizza", "Coca Zero"};

    cout << "=-=-=-=-=-=-=-=  CARRINHO ATUAL  =-=-=-=-=-=-=-=" << endl;
    bool vazio = true;
    for (size_t i = 0; i < menuNames.size(); ++i) {
        if (i < quantatyItems.size() && quantatyItems[i] > 0) {
            cout << "   - " << menuNames[i] << ": " << quantatyItems[i] << endl;
            vazio = false;
        }
    }
    if (vazio) {
        cout << "           (Nenhum item no carrinho)" << endl;
    }
    cout << "=-=-=-=-=-=-=-=-=-=-=-==-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
}

void LinkedQueue::menuRegisterOrder() {
    vector<string> items;
    vector<int> quantatyItems = {0, 0, 0, 0, 0};
    string client;

    TerminalUtils::clear();
    cout << "=-=-=-=-=-=-= NOVO PEDIDO =-=-=-=-=-=-=" << endl;
    cout << " > Nome Cliente: ";
    cin >> ws;
    getline(cin, client);

    int optionCadastrar;
    do {
        TerminalUtils::clear();

        // Exibe o carrinho simples
        carrinho(quantatyItems);

        cout << "=============== CADASTRAR PEDIDO ===============" << endl;
        cout << "| [1] Cachorro Quente         R$ 8.00          |" << endl;
        cout << "| [2] Batata Frita            R$ 6.00          |" << endl;
        cout << "| [3] Hamburguer              R$ 20.00         |" << endl;
        cout << "| [4] Pizza                   R$ 46.00         |" << endl;
        cout << "| [5] Coca Zero               R$ 12.00         |" << endl;
        cout << "------------------------------------------------" << endl;
        cout << "| [10] Finalizar   [9] Desfazer  [0] Cancelar  |" << endl;
        cout << "================================================" << endl;
        cout << " > Escolha uma opcao: ";
        cin >> optionCadastrar;

        switch (optionCadastrar) {

            case 1:
                items.push_back("Cachorro Quente");
                quantatyItems[0]++; // Incrementa direto na opcao escolhida
                break;

            case 2:
                items.push_back("Batata Frita");
                quantatyItems[1]++;
                break;

            case 3:
                items.push_back("Hamburguer");
                quantatyItems[2]++;
                break;

            case 4:
                items.push_back("Pizza");
                quantatyItems[3]++;
                break;

            case 5:
                items.push_back("Coca Zero");
                quantatyItems[4]++;
                break;

            case 9: {
                if (items.empty()) {
                    cerr << "\n # Erro: Nao ha itens no carrinho para desfazer!" << endl;
                    TerminalUtils::pause();
                } else {
                    // O último item é pego para exibição
                    string lastItem = items.back();
                    // O último item inserido é removido
                    items.pop_back();

                    // Decrementa a quantidade correspondente ao item removido
                    if (lastItem == "Cachorro Quente") quantatyItems[0]--;
                    else if (lastItem == "Batata Frita") quantatyItems[1]--;
                    else if (lastItem == "Hamburguer") quantatyItems[2]--;
                    else if (lastItem == "Pizza") quantatyItems[3]--;
                    else if (lastItem == "Coca Zero") quantatyItems[4]--;

                    cout << "\n" << lastItem << " removido" << endl;
                    TerminalUtils::pause();
                }
                break;
            }

            case 10: {
                if (items.empty()) {
                    cerr << "\n # Erro: Adicione pelo menos um item ao pedido!" << endl;
                    TerminalUtils::pause();
                } else {
                    Order order(client, items, quantatyItems);
                    this->enqueue(order);

                    TerminalUtils::clear();
                    cout << "=-=-=-=-=-=-=-=-=-=-=-==-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                    cout << "          Pedido cadastrado com sucesso!        " << endl;
                    cout << "=-=-=-=-=-=-=-=-=-=-=-==-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
                    TerminalUtils::pause();
                    optionCadastrar = 0;
                }
                break;
            }

            case 0:
                cout << "\nCadastro cancelado." << endl;
                TerminalUtils::pause();
                break;

            default:
                cout << "\n # Erro: Opcao invalida!" << endl;
                TerminalUtils::pause();
                break;
        }

    } while (optionCadastrar != 0);
}


void LinkedQueue::menuRemoveOrder() {
    if (this->isEmpty()) {
        cout << "======================= REMOVER PEDIDO ======================" << endl;
        cout << "                       # Lista Vazia! #                      " << endl;
        cout << " # Adicione um novo pedido antes de fazer alguma operacao! # " << endl;
        cout << "=============================================================";
        TerminalUtils::pause();
        return;
    }

    int optionRemove, numberOrder;

    cout << "\n > Informe o pedido: ";
    cin >> numberOrder;

    do {
        TerminalUtils::clear();
        cout << "================ REMOVER PEDIDO ================" << endl;
        if (this->search(numberOrder) == nullptr) {
            cout << "            # Pedido nao encontrado! #          " << endl;
            cout << "================================================" << endl;
            TerminalUtils::pause();
            return;
        }

        this->search(numberOrder)->data.showOrder();
        cout << "------------------------------------------------" << endl;
        cout << " #    Deseja confirmar a remocao do pedido?   # " << endl;
        cout << "------------------------------------------------" << endl;
        cout << "| [1] Confirmar Acao             [0] Cancelar  |" << endl;
        cout << "================================================" << endl;
        cout << " > Escolha uma opcao: ";

        cin >> optionRemove;

        switch (optionRemove) {
            case 1: {
                this->removeOrder(numberOrder);
                return;
            }
            case 0:
                cout << "\nOperacao cancelada." << endl;
                TerminalUtils::pause();
                break;
                
            default:
                cout << "\n # Erro: Opcao invalida!" << endl;
                TerminalUtils::pause();
                break;
        }
    } while (optionRemove != 0);
    return;
}

void LinkedQueue::menuSearchOrder() {
    if (this->isEmpty()) {
        cout << "======================= BUSCAR PEDIDO =======================" << endl;
        cout << "                       # Lista Vazia! #                      " << endl;
        cout << " # Adicione um novo pedido antes de fazer alguma operacao! # " << endl;
        cout << "=============================================================";
        TerminalUtils::pause();
        return;
    }

    int numberOrder;

    cout << "\n > Informe o pedido: ";
    cin >> numberOrder;

    cout << "================= BUSCAR PEDIDO ================" << endl;
        if (this->search(numberOrder) == nullptr) {
            cout << "            # Pedido nao encontrado! #          " << endl;
            cout << "================================================" << endl;
            TerminalUtils::pause();
            return;
        }

    TerminalUtils::clear();
    cout << "=-=-=-=-=-=-=-= BUSCAR  PEDIDO =-=-=-=-=-=-=-=-=" << endl;
    this->search(numberOrder)->data.showOrder();
    cout << "=-=-=-=-=-=-=-=-=-=-=-==-=-=-=-=-=-=-=-=-=-=-=-=" << endl;
    TerminalUtils::pause();

}

void LinkedQueue::menuManageOrder() {
    if (this->isEmpty()) {
        cout << "====================== GERENCIAR PEDIDO =====================" << endl;
        cout << "                       # Lista Vazia! #                      " << endl;
        cout << " # Adicione um novo pedido antes de fazer alguma operacao! # " << endl;
        cout << "=============================================================";
        TerminalUtils::pause();
        return;
    }

    int optionManagerOrder = -1, numberOrder;

    cout << "\n > Informe o pedido: ";
    cin >> numberOrder;

    do {
        TerminalUtils::clear();
        cout << "=============== GERENCIAR PEDIDO ===============" << endl;
        if (this->search(numberOrder) == nullptr) {
            cout << "            # Pedido nao encontrado! #          " << endl;
            cout << "================================================" << endl;
            TerminalUtils::pause();
            return;
        }
        this->search(numberOrder)->data.showOrder();

        cout << "------------------------------------------------" << endl;
        cout << "| [1] Adicionar Item           [3] Desfazer    |" << endl;
        cout << "| [2] Remover Item             [0] Voltar      |" << endl;
        cout << "================================================" << endl;
        cout << " > Escolha uma opcao: ";

        if (!(cin >> optionManagerOrder)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            optionManagerOrder = -1;
        }

        switch (optionManagerOrder) {
            case 1:
                menuAddItem(numberOrder);
                break;
            case 2:
                menuRemoveItem(numberOrder);
                break;
            case 3:
                // volta a uma versão anterior do pedido - acessando o nó
                undoOrder(numberOrder);
                break;
            case 0:
                cout << "\n Voltando ao menu anterior." << endl;
                TerminalUtils::pause();
                break;
            default:
                cout << "\n # Erro: Opcao invalida!" << endl;
                TerminalUtils::pause();
                break;
        }
    } while (optionManagerOrder != 0);

}

void LinkedQueue::menuAddItem(int numberOrder) {
    if (this->isEmpty()) {
        cout << "======================= ADICIONAR ITEM ======================" << endl;
        cout << "                       # Lista Vazia! #                      " << endl;
        cout << " # Adicione um novo pedido antes de fazer alguma operacao! # " << endl;
        cout << "=============================================================";
        TerminalUtils::pause();
        return;
    }

    // Busca o nó na fila
    NodeQueue* node = this->search(numberOrder);

    // Validação de ponteiro nulo
    if (node == nullptr) {
        cout << "\n # Erro: Pedido nao encontrado! #" << endl;
        TerminalUtils::pause();
        return;
    }

    int optionAddItem = -1;

    Order orderBackup = node->data;
    LinkedStack orderChangesBackup(node->orderChanges);

    int orderNumber = node->data.getNumber();
    vector<string> items = node->data.getItems();

    do {
        TerminalUtils::clear();
        carrinho(node->data.getQuantatyItems());

        cout << "================ ADICIONAR ITEM ================" << endl;
        cout << "| [1] Cachorro Quente         R$ 8.00          |" << endl;
        cout << "| [2] Batata Frita            R$ 6.00          |" << endl;
        cout << "| [3] Hamburguer              R$ 20.00         |" << endl;
        cout << "| [4] Pizza                   R$ 46.00         |" << endl;
        cout << "| [5] Coca Zero               R$ 12.00         |" << endl;
        cout << "------------------- PEDIDO #" << orderNumber << " ------------------" << endl;
        cout << "| [10] Finalizar Alteracao     [0] Cancelar    |" << endl;
        cout << "================================================" << endl;
        cout << " > Escolha uma opcao: ";

        if (!(cin >> optionAddItem)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            optionAddItem = -1;
        }
        
        if (optionAddItem >= 1 && optionAddItem <= 5) {
            node->orderChanges.push(node->data);
            node->data.addItem(optionAddItem - 1);

        } else if (optionAddItem == 0) {
            node->data = orderBackup;
            node->orderChanges = orderChangesBackup;

            return;
        } else if (optionAddItem == 10) {
            // alterações ja foram salvas quando adicionadas
            return;
        } else {
            cerr << "\n # Erro: Opcao invalida!" << endl;
            TerminalUtils::pause();
        }

    } while (optionAddItem != 0 && optionAddItem != 10);

}

void LinkedQueue::menuRemoveItem(int numberOrder) {
    if (this->isEmpty()) {
        cout << "======================== REMOVER ITEM =======================" << endl;
        cout << "                       # Lista Vazia! #                      " << endl;
        cout << " # Adicione um novo pedido antes de fazer alguma operacao! # " << endl;
        cout << "=============================================================";
        TerminalUtils::pause();
        return;
    }

    // Busca o nó na fila
    NodeQueue* node = this->search(numberOrder);

    // Validação de ponteiro nulo
    if (node == nullptr) {
        cout << "\n # Erro: Pedido nao encontrado! #" << endl;
        TerminalUtils::pause();
        return;
    }

    int optionRemoveItem = -1;

    Order orderBackup = node->data;
    LinkedStack orderChangesBackup(node->orderChanges);

    int orderNumber = node->data.getNumber();
    vector<string> items = node->data.getItems();

    do {
        TerminalUtils::clear();
        if (node == nullptr) {
            cout << "================= REMOVER ITEM =================" << endl;
            cout << "               # Pedido Excluido #              " << endl;
            cout << "================================================" << endl;
            TerminalUtils::pause();
            return;
        }

        carrinho(node->data.getQuantatyItems());
        cout << "================= REMOVER ITEM =================" << endl;
        cout << "| [1] Cachorro Quente         R$ 8.00          |" << endl;
        cout << "| [2] Batata Frita            R$ 6.00          |" << endl;
        cout << "| [3] Hamburguer              R$ 20.00         |" << endl;
        cout << "| [4] Pizza                   R$ 46.00         |" << endl;
        cout << "| [5] Coca Zero               R$ 12.00         |" << endl;
        cout << "------------------- PEDIDO #" << orderNumber << " ------------------" << endl;
        cout << "| [10] Finalizar Alteracao     [0] Cancelar    |" << endl;
        cout << "================================================" << endl;
        cout << " > Escolha uma opcao: ";

        if (!(cin >> optionRemoveItem)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            optionRemoveItem = -1;
        }

        if (optionRemoveItem >= 1 && optionRemoveItem <= 5) {
            node->orderChanges.push(node->data);
            node->data.removeItem(optionRemoveItem - 1);

        } else if (optionRemoveItem == 0) {
            node->data = orderBackup;
            node->orderChanges = orderChangesBackup;

            return;
        } else if (optionRemoveItem == 10) {
            if (node->data.getTotal() == 0) {
                this->removeOrder(orderNumber);
            }
            return;
        } else {
            cerr << "\n # Erro: Opcao invalida!" << endl;
            TerminalUtils::pause();
        }

    } while (optionRemoveItem != 0 && optionRemoveItem != 10);

}

void LinkedQueue::prepareOrder(DoublyLinkedList& List) {
    if (this->isEmpty()) {
        cout << " # Fila Vazia! #" << endl;
        TerminalUtils::pause();
        return;
    }

    Order order = this->head->data;
    TerminalUtils::pause();
    counterOrders.push(order);
    List.insertEnd(order);
    this->dequeue();
}


void LinkedQueue::menu(DoublyLinkedList& List) {
    int option;

    do {
        TerminalUtils::clear();
        cout << "============== PEDIDOS EM PRODUCAO =============" << endl;
        
        if (this->isEmpty()) {
            cout << "    # Pilha de 'Pedidos em Producao' Vazia! #   " << endl;
            cout << "================================================" << endl;
            TerminalUtils::pause();
            return;
        }
        this->showOrders();

        cout << "------------------------------------------------" << endl;
        cout << "|  [1] Entregar                    [0] Sair    |" << endl;
        cout << "================================================" << endl;

        cout << " > Escolher uma opcao: ";
        cin >> option;

        switch (option) {
            case 1: {
                prepareOrder(List);
                break;
            }
            case 0:
                return;
        default:
            cerr << "\n # Erro: Opcao invalida!" << endl;
            TerminalUtils::pause();
            break;
        }

    } while (option != 0);
}


void LinkedQueue::menuCounterOrders() {
    int option;

    do {
        TerminalUtils::clear();
        cout << "=============== PEDIDOS PRONTOS ===============" << endl;

        if (this->counterOrders.isEmpty()) {
            cout << "        # Pilha de 'Pedidos Pronto' Vazia #       " << endl;
            cout << "===============================================" << endl;
            TerminalUtils::pause();
            return;
        }
        this->counterOrders.showCounterOrders();
            
        cout << "------------------------------------------------" << endl;
        cout << "|  [1] Entregar                    [0] Sair    |" << endl;
        cout << "================================================" << endl;

        cout << " > Escolher uma opcao: ";
        cin >> option;

        switch (option) {
            case 1: {
                this->counterOrders.pop();
                break;
            }
            case 0:
                return;
        default:
            cerr << "\n # Erro: Opcao invalida!" << endl;
            TerminalUtils::pause();
            break;
        }

    } while (option != 0);
}  