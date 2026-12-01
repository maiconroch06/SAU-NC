# Variáveis de compilação
CXX      = g++
CXXFLAGS = -Wall -std=c++17 -I. -Imodels

# Nome do executável final
TARGET = programa.exe

# Arquivos .cpp do projeto
SRCS = main.cpp \
       controller/Patient.cpp \
       controller/Heap.cpp \
       controller/DoublyLinkedList.cpp \
       controller/LinkedQueue.cpp \
       controller/LinkedStack.cpp \
       view/mainMenu.cpp \
       view/serviceMenu.cpp \
       view/managePatientsMenu.cpp \
       view/onCallMenu.cpp \
       utils/TerminalUtils.cpp \

# Gerar automaticamente a lista de arquivos .o
OBJS = $(SRCS:.cpp=.o)

# Regra principal
all: $(TARGET)

# Linkar os objetos e gerar o executável
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)

# Compilar .cpp em .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Limpar arquivos temporários
clean:
	del /Q main.o controller\*.o view\*.o utils\*.o programa.exe 2>nul || exit 0

# Compilar e executar
run: all
	./$(TARGET)

