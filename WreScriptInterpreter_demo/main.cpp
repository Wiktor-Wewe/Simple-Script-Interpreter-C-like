#include <iostream>
#include "Lexer.h"
#include "Parser.h"
#include "Interpreter.h"
#include <fstream>
#include <string>

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("usage: WreScriptInterpreter_demo *scrptname*.wrescrpt\n");
        return 0;
    }

    std::fstream scrptFile(argv[1], std::ios::in);
    if (!scrptFile.good()) {
        printf("Unable to open file: %s\n", argv[1]);
        return 1;
    }

    scrptFile.seekg(0, std::ios::end);
    size_t fileSize = scrptFile.tellg();
    scrptFile.seekg(0, std::ios::beg);

    std::string source(fileSize, 0x00);
    scrptFile.read(source.data(), fileSize);
    scrptFile.close();

    Lexer lexer(source);
    std::vector<Token> tokens = lexer.scanTokens();

    Parser parser(tokens);
    auto statements = parser.parse();

    Interpreter interpreter;
    interpreter.interpret(statements);

    Value result = interpreter.getGlobals().get("result");

    std::cout << "result = " << std::get<double>(result) << std::endl;

    return 0;
}