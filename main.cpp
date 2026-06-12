#include <iostream>
#include <fstream>
#include <string>
#include "scanner.h"
#include "parser.h"
#include "ast.h"
#include "visitor.h"

using namespace std;

int main(int argc, const char* argv[]) {
    // Verificar número de argumentos
    if (argc != 2) {
        cout << "Número incorrecto de argumentos.\n";
        cout << "Uso: " << argv[0] << " <archivo_de_entrada>" << endl;
        return 1;
    }

    // Abrir archivo de entrada
    ifstream infile(argv[1]);
    if (!infile.is_open()) {
        cout << "No se pudo abrir el archivo: " << argv[1] << endl;
        return 1;
    }

    // Leer contenido completo del archivo en un string
    string input, line;
    while (getline(infile, line)) {
        input += line + '\n';
    }
    infile.close();

    // Crear instancias de Scanner 
    Scanner scanner1(input.c_str());
    Scanner scanner2(input.c_str());

    // Parsear y generar AST
    Parser parser(&scanner1);
    Program* ast = nullptr;
    
    try {
        ast = parser.parseProgram();
    } catch (const exception& e) {
        cerr << "Error al parsear: " << e.what() << endl;
        return 1;
    }

    // Construir nombre del archivo de salida (.s)
    string inputFile(argv[1]);
    size_t dotPos = inputFile.find_last_of('.');
    string baseName = (dotPos == string::npos) ? inputFile : inputFile.substr(0, dotPos);
    string outputFile = baseName + ".s";

    ofstream outfile(outputFile);
    if (!outfile.is_open()) {
        cout << "No se pudo crear el archivo de salida: " << outputFile << endl;
        delete ast;
        return 1;
    }

    // Redirigir cout al archivo .s para la generación de código
    streambuf* coutBuf = cout.rdbuf();
    cout.rdbuf(outfile.rdbuf());

    // Generar código ensamblador
    try {
        GencodeVisitor code;
        code.gencode(ast);
    } catch (const exception& e) {
        cout.rdbuf(coutBuf);
        cerr << "Error al generar código: " << e.what() << endl;
        outfile.close();
        delete ast;
        return 1;
    }

    cout.rdbuf(coutBuf);
    outfile.close();
    delete ast;
    return 0;
}
