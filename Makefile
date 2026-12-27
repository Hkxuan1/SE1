# Makefile для программы «Комплексное число» (ЛР №9)
# Вариант 2: исполняемый файл в bin/, объектные файлы в bin/obj/
CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -g
LDFLAGS  =

# Каталоги для исполняемого файла и объектных модулей
BINDIR   = bin
OBJDIR   = $(BINDIR)/obj

TARGET   = $(BINDIR)/app.exe
OBJ      = $(OBJDIR)/complex.o $(OBJDIR)/testcmp.o

# Цели-действия (не являются именами файлов)
.PHONY: all clean

all: $(TARGET)

# Сборка исполняемого файла из объектных модулей
$(TARGET): $(OBJ)
	$(CXX) $(LDFLAGS) -o $@ $(OBJ)

# Компиляция модулей (шаблонное правило)
$(OBJDIR)/%.o: %.cpp complex.h | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Создание каталога bin/obj при необходимости
$(OBJDIR):
	if not exist "$(subst /,\,$(OBJDIR))" mkdir "$(subst /,\,$(OBJDIR))"

clean:
	-del /Q $(subst /,\,$(OBJ)) $(subst /,\,$(TARGET))
	-rmdir /S /Q $(subst /,\,$(BINDIR))
