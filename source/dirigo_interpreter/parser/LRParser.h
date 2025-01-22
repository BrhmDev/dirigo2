//
// Created by arnok on 19/11/2024.
//

#ifndef MB_PROJECT_LRPARSER_H
#define MB_PROJECT_LRPARSER_H

#include "../../parser_generator/LRTable.h"
#include "../AST.h"
#include "../../FileReader.h"
#include <utility>
#include <vector>
#include <filesystem>
#include <variant>

class LRParser {
public:
    LRParser(std::string source);
private:

    enum class SymbolType {
        TOKEN,
        VARIABLE,
    };

    struct Symbol {
        SymbolType type;
        std::variant<Token, VariableType> value;
        static Symbol token(const Token &t) {return Symbol(SymbolType::TOKEN, t);}
        static Symbol variable(VariableType v) {return Symbol(SymbolType::VARIABLE, v);}
    };

    struct ParseFrame {
        State state = -1;
        Symbol symbol;
        void* node = nullptr;
    };

    LRTable table;
    std::unique_ptr<MultiStatement> parsedAST = nullptr;
    std::string source;

    void OnReduce(size_t production, const std::vector<ParseFrame>& frames, ParseFrame* resultFrame);

    void OnShift(void** result, Token &token);

    static void* createNode(Label label,void* n1 = nullptr, void* n2 = nullptr, void* n3 = nullptr, void* n4 = nullptr); // a maximum of 4 pointers

    static void *addNodeToFront(void *parent, void *child);

    static ASTNode *addNodeToBack(ASTNode *parent, ASTNode *child);

    void throwParserError(const Token& errorToken, State currentState);

    void saveAST(void * multistatement);

    static std::vector<std::string> * createIdentifierList(void *identifierToken);

    static void *addToIdentifierList(void *identifierList, void *identifierToken);

    static std::vector<std::unique_ptr<Expression>> * addToExpressionList(void *expressionList, void *expression);

    static std::vector<std::unique_ptr<Expression>> * createExpressionList(void *expression);

    static MultiStatement *addToMultiStatement(void *multiStatement, void *statement);

    static MultiStatement *createMultiStatement(void *statement);

    static IfStatement *createIfStatement(void *expression, void *bodyMultiStatement, void *elseMultiStatement);

    static ForStatement *createForStatement(void *identifierToken, void *expression, void *bodyMultiStatement);

    static FunctionCallExpression *createFunctionCallExpression(void *function);

    static BinaryOperatorExpression *
    createBinaryExpression(BinaryOperatorExpression::Operation operation, void *lhsExpression, void *rhsExpression);

    static WhileStatement *createWhileStatement(void *expression, void *bodyMultiStatement);

    static AssignStatement *createAssignStatement(void *identifierToken, void *expression);

    static DeclareStatement *createDeclareStatement(void *assignStatement);

    static ReturnStatement *createReturnStatement(void *expression);

    static FunctionDecStatement *
    createFunctionDecStatement(void *identifierToken, void *identifierList, void *bodyMultiStatement);

    static FunctionCall *createFunctionCall(void *identifierToken, void *expressionList);

    static FunctionCallStatement *createFunctionCallStatement(void *functionCall);

    static SingleTokenExpression *createSingleTokenExpression(void *token);

public:
    std::unique_ptr<MultiStatement> getAST();

    void loadTableFromFile(const std::filesystem::__cxx11::path &filePath);

    bool parse(const std::vector<Token> &tokens);
};


#endif //MB_PROJECT_LRPARSER_H
