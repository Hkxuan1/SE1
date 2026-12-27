# Makefile для программы «Комплексное число» (ЛР №9)
# Компилятор и флаги компиляции
CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -g
LDFLAGS  =

# Имя исполняемого файла и список объектных файлов
TARGET   = app.exe
OBJ      = complex.o testcmp.o

# Цели-действия (не являются именами файлов)
.PHONY: all clean

all: $(TARGET)

# Сборка исполняемого файла из объектных модулей
$(TARGET): $(OBJ)
	$(CXX) $(LDFLAGS) -o $@ $(OBJ)

# Компиляция модулей (шаблонное правило)
%.o: %.cpp complex.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	-del /Q $(OBJ) $(TARGET)
