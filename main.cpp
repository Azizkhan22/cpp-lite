/*
 * ============================================================
 *  C++ LITE COMPILER — DRIVER  (main.cpp)
 *
 *  This file reads the input source file and invokes the
 *  flex/bison compiler pipeline.  It can also be used as
 *  a standalone driver that pre-processes the file before
 *  feeding it to the parser binary.
 *
 *  Usage:
 *      ./cpplite_driver  input.cpl  [output.txt]
 *
 *  The driver:
 *    1. Reads the .cpl (C++ Lite) source file
 *    2. Prints a pretty listing with line numbers
 *    3. Invokes the compiler (parser binary)
 *    4. Prints the output C++ code
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <cstring>

/* ANSI colour codes */
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define RED     "\033[31m"
#define MAGENTA "\033[35m"

/* ------------------------------------------------------------------ */
static void print_banner() {
    std::cout << BOLD << CYAN;
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════════════╗\n";
    std::cout << "  ║      C++ LITE COMPILER  v1.0                 ║\n";
    std::cout << "  ║      Auto Type Inference Engine              ║\n";
    std::cout << "  ╚══════════════════════════════════════════════╝\n";
    std::cout << RESET << "\n";
}

/* ------------------------------------------------------------------ */
static void print_source(const std::string &filename) {
    std::ifstream f(filename);
    if (!f.is_open()) return;

    std::cout << BOLD << YELLOW << "  ─── SOURCE  (" << filename << ")  ───\n" << RESET;

    int line_no = 1;
    std::string line;
    while (std::getline(f, line)) {
        printf("  %3d │  %s\n", line_no++, line.c_str());
    }
    std::cout << "\n";
}

/* ------------------------------------------------------------------ */
static void print_output(const std::string &filename) {
    std::ifstream f(filename);
    if (!f.is_open()) {
        std::cerr << RED << "  [Driver] Could not read output file.\n" << RESET;
        return;
    }

    std::cout << BOLD << GREEN << "  ─── GENERATED C++  (" << filename << ")  ───\n" << RESET;

    int line_no = 1;
    std::string line;
    while (std::getline(f, line)) {
        printf("  %3d │  %s\n", line_no++, line.c_str());
    }
    std::cout << "\n";
}

/* ------------------------------------------------------------------ */
int main(int argc, char *argv[]) {
    print_banner();

    if (argc < 2) {
        std::cerr << RED
                  << "  Usage: " << argv[0]
                  << " <input.cpl>  [output.txt]\n"
                  << RESET;
        return 1;
    }

    std::string input_file  = argv[1];
    std::string output_file = (argc >= 3) ? argv[2] : "output.txt";

    /* Verify input exists */
    {
        std::ifstream check(input_file);
        if (!check.is_open()) {
            std::cerr << RED << "  [Driver] Cannot open '" << input_file << "'\n" << RESET;
            return 1;
        }
    }

    /* Print source listing */
    print_source(input_file);

    /* Build command to invoke the compiler */
    std::string cmd = "./compiler " + input_file + " " + output_file;

    std::cout << BOLD << MAGENTA
              << "  [Driver] Invoking compiler...\n" << RESET;
    std::cout << "  Command: " << cmd << "\n\n";

    int ret = std::system(cmd.c_str());

    std::cout << "\n";

    if (ret == 0) {
        print_output(output_file);
        std::cout << GREEN << BOLD
                  << "  ✓ Compilation successful! Output → "
                  << output_file << "\n" << RESET;
    } else {
        std::cerr << RED << BOLD
                  << "  ✗ Compilation failed.\n" << RESET;
        return 1;
    }

    return 0;
}
