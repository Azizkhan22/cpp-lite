# ============================================================
#  Makefile — C++ Lite Compiler
# ============================================================

CXX      = g++
CC       = gcc
CFLAGS   = -Wall -Wno-unused-function -Wno-implicit-function-declaration
CXXFLAGS = -Wall -std=c++17

# Bison / Flex output files
BISON_C  = parser.tab.c
BISON_H  = parser.tab.h
FLEX_C   = lex.yy.c

.PHONY: all clean run test

# ---- Default target: build everything ----
all: compiler main_driver

# ---- Step 1: Run Bison on parser.y ----
$(BISON_C) $(BISON_H): parser.y
	bison -d parser.y -o $(BISON_C)

# ---- Step 2: Run Flex on lexer.l ----
$(FLEX_C): lexer.l $(BISON_H)
	flex -o $(FLEX_C) lexer.l

# ---- Step 3: Compile the compiler binary ----
compiler: $(BISON_C) $(FLEX_C)
	$(CC) $(CFLAGS) -o compiler $(BISON_C) $(FLEX_C) -lm

# ---- Step 4: Compile the C++ driver ----
main_driver: main.cpp
	$(CXX) $(CXXFLAGS) -o main_driver main.cpp

# ---- Run sample ----
run: all
	./main_driver sample.cpl output.txt

# ---- Test with sample file ----
test: all
	./compiler sample.cpl output.txt
	@echo ""
	@echo "=== Generated output.txt ==="
	@cat output.txt

# ---- Clean generated files ----
clean:
	rm -f $(BISON_C) $(BISON_H) $(FLEX_C)
	rm -f compiler main_driver
	rm -f output.txt
	@echo "Cleaned."
