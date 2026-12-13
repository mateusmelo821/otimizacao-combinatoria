!IFNDEF CPLEX_STUDIO_DIR
CPLEX_STUDIO_DIR = C:\PROGRA~1\IBM\ILOG\CPLEX_Studio222
!ENDIF

CPLEX_DIR   = $(CPLEX_STUDIO_DIR)\cplex
CONCERT_DIR = $(CPLEX_STUDIO_DIR)\concert

# Ajuste conforme a pasta encontrada em cplex\lib\ (ex.: x64_windows_msvc14 ou x64_windows_msvc17)
SYSTEM    = x64_windows_msvc14
LIBFORMAT = stat_mda

CPLEX_LIB   = $(CPLEX_DIR)\lib\$(SYSTEM)\$(LIBFORMAT)
CONCERT_LIB = $(CONCERT_DIR)\lib\$(SYSTEM)\$(LIBFORMAT)

CC     = cl
TARGET = bnc.exe
SRCDIR = src
OBJDIR = obj

CFLAGS = /nologo /O2 /EHsc /MD /std:c++14 /DIL_STD \
         /I"$(CPLEX_DIR)\include" \
         /I"$(CONCERT_DIR)\include" \
         /I".\include"

LIBS = "$(CPLEX_LIB)\ilocplex.lib" \
       "$(CPLEX_LIB)\cplex2220.lib" \
       "$(CONCERT_LIB)\concert.lib" \
       ws2_32.lib psapi.lib

OBJS = $(OBJDIR)\main.obj \
       $(OBJDIR)\separation.obj \
       $(OBJDIR)\auxFunctions.obj \
       $(OBJDIR)\dataFunction.obj \
       $(OBJDIR)\MyBranchCallback.obj \
       $(OBJDIR)\MyCutCallback.obj \
       $(OBJDIR)\MyLazyCallback.obj \
       $(OBJDIR)\NodeInfo.obj

all: $(TARGET)

$(OBJDIR):
	@if not exist "$(OBJDIR)" mkdir "$(OBJDIR)"

{$(SRCDIR)}.cpp{$(OBJDIR)}.obj:
	@echo Compiling $<...
	$(CC) $(CFLAGS) /c $< /Fo$@

$(TARGET): $(OBJDIR) $(OBJS)
	@echo Linking $(TARGET)...
	$(CC) /nologo $(OBJS) /Fe$@ $(LIBS)

clean:
	@echo Cleaning...
	@if exist "$(OBJDIR)" rmdir /s /q "$(OBJDIR)"
	@if exist "$(TARGET)" del /q "$(TARGET)"

rebuild: clean all