# detecta se o sistema é de 32 ou 64 bits
BITS_OPTION = -m64

#### define o compilador
CPPC = g++
#############################

#### opcoes de compilacao e includes
# Adicionado -MMD -MP para que o proprio g++ gere os arquivos .d (evitando o comando sed e mv do Linux)
CCOPT = $(BITS_OPTION) -O3 -fPIC -fexceptions -DNDEBUG -DIL_STD -std=c++0x
CONCERTINCDIR = $(CONCERTDIR)/include
CCFLAGS = $(CCOPT) -MMD -MP
#############################

#### flags do linker
CCLNFLAGS = 
#############################

#### diretorios com os source files e com os objs files
SRCDIR = src
OBJDIR = obj
#############################

#### lista de todos os srcs e todos os objs
SRCS = $(wildcard $(SRCDIR)/*.cpp)
OBJS = $(patsubst $(SRCDIR)/%.cpp, $(OBJDIR)/%.o, $(SRCS))
#############################

#### Nome do executável no Windows
EXEC = bnb.exe

#### regra principal, gera o executavel
bnb: $(EXEC)

$(EXEC): $(OBJS) 
	@echo.
	@echo Linking all objects files:
	$(CPPC) $(BITS_OPTION) $(OBJS) -o $@ $(CCLNFLAGS)
############################

# inclui os arquivos de dependencias
-include $(OBJS:.o=.d)

# regra para cada arquivo objeto: compila e gera dependencias no mesmo passo via GCC
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	@if not exist $(OBJDIR) mkdir $(OBJDIR)
	@echo.
	@echo Compiling $<:
	$(CPPC) $(CCFLAGS) -c $< -o $@

# delete objetos e arquivos de dependencia
# Comandos nativos do Windows (cmd/PowerShell) com barras invertidas
clean:
	@echo Cleaning obj directory and executable...
	@if exist $(OBJDIR)\*.o del /Q /F $(OBJDIR)\*.o
	@if exist $(OBJDIR)\*.d del /Q /F $(OBJDIR)\*.d
	@if exist $(EXEC) del /Q /F $(EXEC)

# A regra rebuild original chamava "tsp", corrigido para chamar a compilação principal
rebuild: clean $(EXEC)