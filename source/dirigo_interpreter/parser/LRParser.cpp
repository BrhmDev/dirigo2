#include "LRParser.h"
#include "stack"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <utility>

void LRParser::loadTableFromFile(const std::filesystem::path& filePath) {
    std::ifstream inputFileStream;
    inputFileStream.open(filePath, std::ios::in|std::ios::binary);
    table = LRTable::load(inputFileStream);
    inputFileStream.close();
}

bool LRParser::parse(const std::vector<Token> &tokens) {
    std::stack<ParseFrame> stack;
    stack.push(ParseFrame {0, Symbol {SymbolType::TOKEN, {}}});
    int tokenIndex = 0; // incremented after consuming an input token

    Token token = tokens[0];
    LRTable::Action action;

    while (true){
        State currentState = stack.top().state;
        action = table.getAction(currentState, token.type);

        if (action.actionType == LRTable::ActionType::SHIFT){
            auto newFrame = ParseFrame(action.getShift(), Symbol::token(token));
            OnShift(&newFrame.node, token);
            stack.push(newFrame);
            token = tokens[++tokenIndex];
        } else if (action.actionType == LRTable::ActionType::REDUCE){
            auto reduction = action.getReduction(table);
            std::vector<ParseFrame> reduced(reduction.getSize());
            for (int i = 0; i < reduction.getSize(); ++i){
                reduced[reduction.getSize() - i - 1] = stack.top();
                stack.pop();
            }
            VariableType v = reduction.getVariable();
            auto newFrame = ParseFrame(table.getGoto(stack.top().state, v), Symbol::variable(v));
            OnReduce(action.getReductionIdx(), reduced,&newFrame);
            stack.push(newFrame);
        } else if (action.actionType == LRTable::ActionType::ACCEPT) {
            return true;
        } else {
            throwParserError(token, currentState);
        }
    }
}

void LRParser::OnShift(void** result, const Token& token) {
    *result = new Token(token.type, token.value, token.line);
}

BinaryOperatorExpression* LRParser::createBinaryExpression(const BinaryOperatorExpression::Operation operation, void* lhsExpression, void* rhsExpression) {
    return new BinaryOperatorExpression {
        operation,
        std::unique_ptr<Expression>(static_cast<Expression *>(lhsExpression)),
        std::unique_ptr<Expression>(static_cast<Expression *>(rhsExpression)),
    };
}

FunctionCallExpression* LRParser::createFunctionCallExpression(void* function) {
    return new FunctionCallExpression(std::unique_ptr<FunctionCall>(static_cast<FunctionCall *>(function)));
}

SingleTokenExpression* LRParser::createSingleTokenExpression(void* token) {
    const auto t = static_cast<Token *>(token);
    SingleTokenExpression::ExpressionToken exprType;
    switch (t->type) {
        case TokenType::NUMBER:
            exprType = SingleTokenExpression::ExpressionToken::NUMBER;
            break;
        case TokenType::IDENTIFIER:
            exprType = SingleTokenExpression::ExpressionToken::IDENTIFIER;
            break;
        case TokenType::KEYWORD_TRUE:
            exprType = SingleTokenExpression::ExpressionToken::TRUE;
            break;
        case TokenType::KEYWORD_FALSE:
            exprType = SingleTokenExpression::ExpressionToken::FALSE;
            break;
        case TokenType::STRING:
            exprType = SingleTokenExpression::ExpressionToken::STRING;
            break;
        default:
            throw;
    }
    const auto expr = new SingleTokenExpression(exprType, t->value);
    delete t;
    return expr;
}

ListDeclarationExpression* LRParser::createListDeclarationExpression(void* expressionList) {
    auto* list = static_cast<std::vector<std::unique_ptr<Expression>> *>(expressionList);
    return new ListDeclarationExpression(std::move(*list));
}

std::vector<std::unique_ptr<Expression>> * LRParser::createExpressionList(void* expression) {
    const auto list = new std::vector<std::unique_ptr<Expression>>();
    if (expression != nullptr) {
        list->push_back(std::unique_ptr<Expression>(static_cast<Expression *>(expression)));
    }
    return list;
}

std::vector<std::unique_ptr<Expression>> * LRParser::addToExpressionList(void* expressionList, void* expression) {
    auto* list = static_cast<std::vector<std::unique_ptr<Expression> > *>(expressionList);
    list->insert(list->begin(), std::unique_ptr<Expression>(static_cast<Expression *>(expression)));
    return list;
}

std::vector<std::string> * LRParser::createIdentifierList(void* identifierToken) {
    if (identifierToken == nullptr) {
        return new std::vector<std::string>();
    }
    const auto* identifier = static_cast<Token *>(identifierToken);
    const auto result = new std::vector {identifier->value};
    delete identifier;
    return result;
}

void* LRParser::addToIdentifierList(void* identifierList, void* identifierToken) {
    auto* list = static_cast<std::vector<std::string> *>(identifierList);
    const auto* identifier = static_cast<Token *>(identifierToken);
    list->insert(list->begin(), identifier->value);

    delete identifier;
    return list;
}

MultiStatement* LRParser::createMultiStatement(void* statement) {
    std::vector<std::unique_ptr<Statement>> statements;
    statements.push_back(std::unique_ptr<Statement>(static_cast<Statement *>(statement)));
    return new MultiStatement(std::move(statements));
}

MultiStatement* LRParser::addToMultiStatement(void* multiStatement, void* statement) {
    auto* mulStmt = static_cast<MultiStatement *>(multiStatement);
    mulStmt->statements.insert(mulStmt->statements.begin(), std::unique_ptr<Statement>(static_cast<Statement *>(statement)));
    return mulStmt;
}

IfStatement* LRParser::createIfStatement(void* expression, void* bodyMultiStatement, void* elseMultiStatement) {
    return new IfStatement {
        std::unique_ptr<Expression>(static_cast<Expression *>(expression)),
                std::unique_ptr<MultiStatement>(static_cast<MultiStatement *>(bodyMultiStatement)),
        std::unique_ptr<MultiStatement>(static_cast<MultiStatement *>(elseMultiStatement)),
    };
}

ForStatement* LRParser::createForStatement(void* identifierToken, void* expression, void* bodyMultiStatement) {
    const auto forStmt = new ForStatement {
            static_cast<Token *>(identifierToken)->value,
            std::unique_ptr<Expression>(static_cast<Expression *>(expression)),
            std::unique_ptr<MultiStatement>(static_cast<MultiStatement *>(bodyMultiStatement)),
    };
    delete static_cast<Token *>(identifierToken);
    return forStmt;
}

WhileStatement* LRParser::createWhileStatement(void* expression, void* bodyMultiStatement) {
    return new WhileStatement {
            std::unique_ptr<Expression>(static_cast<Expression *>(expression)),
            std::unique_ptr<MultiStatement>(static_cast<MultiStatement *>(bodyMultiStatement)),
    };
}

AssignStatement* LRParser::createAssignStatement(void* identifierToken, void* expression) {
    const auto* identifier = static_cast<Token *>(identifierToken);
    const auto stmt = new AssignStatement {
        identifier->value,
        std::unique_ptr<Expression>(static_cast<Expression *>(expression)),
    };
    delete identifier;
    return stmt;
}

DeclareStatement* LRParser::createDeclareStatement(void* assignStatement) {
    return new DeclareStatement {
        std::unique_ptr<AssignStatement>(static_cast<AssignStatement *>(assignStatement)),
    };
}

AssignSubscriptStatement* LRParser::createAssignSubscriptStatement(void* identifierToken, void* subscriptExpression, void* expression) {
    const auto* identifier = static_cast<Token *>(identifierToken);
    const auto stmt = new AssignSubscriptStatement {
            identifier->value,
            std::unique_ptr<Expression>(static_cast<Expression *>(subscriptExpression)),
            std::unique_ptr<Expression>(static_cast<Expression *>(expression)),
    };
    delete identifier;
    return stmt;
}

ReturnStatement* LRParser::createReturnStatement(void* expression) {
    return new ReturnStatement(std::unique_ptr<Expression>(static_cast<Expression *>(expression)));
}

FunctionDecStatement* LRParser::createFunctionDecStatement(void* identifierToken, void* identifierList, void* bodyMultiStatement) {
    const auto* identifier = static_cast<Token *>(identifierToken);
    const auto identifiers = static_cast<std::vector<Identifier> *>(identifierList);
    const auto stmt = new FunctionDecStatement {
        identifier->value,
        *identifiers,
        std::unique_ptr<MultiStatement>(static_cast<MultiStatement *>(bodyMultiStatement)),
    };
    delete identifier;
    delete identifiers;
    return stmt;
}

FunctionCallStatement* LRParser::createFunctionCallStatement(void* functionCall) {
    return new FunctionCallStatement {
        std::unique_ptr<FunctionCall>(static_cast<FunctionCall *>(functionCall)),
    };
}

FunctionCall* LRParser::createFunctionCall(void* identifierToken, void* expressionList) {
    const auto* identifier = static_cast<Token *>(identifierToken);
    auto* list = static_cast<std::vector<std::unique_ptr<Expression> > *>(expressionList);
    const auto func = new FunctionCall {
        identifier->value,
        std::move(*list),
    };
    delete identifier;
    delete list;
    return func;
}

void LRParser::saveAST(void *multistatement) {
    parsedAST = std::unique_ptr<MultiStatement>(static_cast<MultiStatement *>(multistatement));
}

std::unique_ptr<MultiStatement> LRParser::getAST() {
    return std::move(parsedAST);
}
LRParser::LRParser(std::string source) : source(std::move(source)) {}

void LRParser::throwParserError(const Token& errorToken, const State currentState) const {
    std::stringstream message;
    std::string messageStart = "Syntax error at line " + std::to_string(errorToken.line) + ": ";

    std::string errorLine;
    for (int i = 0; i < messageStart.size(); ++i){
        errorLine.push_back(' ');
    }
    size_t pos = 0;
    size_t line = 1;
    while (pos < source.size() && line <= errorToken.line){
        if (source[pos] == '\n') ++line;
        else if (source[pos] == '\r') {}
        else if (line == errorToken.line) {
            messageStart.push_back(source[pos]);
            if (pos < errorToken.startPos){
                errorLine.push_back('~');
            } else if (pos >= errorToken.startPos && pos <= errorToken.endPos){
                errorLine.push_back('^');
            }
        }
        ++pos;
    }
    message << std::endl << messageStart << std::endl;
    message << errorLine
            << std::endl << "Expected: ";
    LRTable::Entry entry = table.getEntries()[currentState];
    int expectedReduceAmount = 0; int expectedShiftAmount = 0;
    std::string expectedShifts;
    for (int i = 0; i < table.nrOfActions; ++i){
        auto actionType = entry.action(i).actionType;
        if (actionType == LRTable::ActionType::NONE) continue;
        const auto expectedTokenType = static_cast<TokenType>(i);
        std::string foundToken;
        for (const auto &[token, type] : TokenMap::fixedTokenMap) {
            if (type == expectedTokenType) foundToken = token;
        }
        for (const auto &[token, type] : TokenMap::keywordMap) {
            if (type == expectedTokenType) foundToken = token;
        }
        for (const auto &[token, type] : TokenMap::dynamicTokenMap) {
            if (type == expectedTokenType) foundToken = token;
        }
        if (actionType == LRTable::ActionType::REDUCE) {
            if (expectedReduceAmount != 0){
              message << ", ";
            }
            message << "'" << foundToken << "'";
            ++expectedReduceAmount;
        }
        if (actionType == LRTable::ActionType::SHIFT) {
            if (expectedShiftAmount != 0){
              expectedShifts += ", ";
            }
            expectedShifts += "'" + foundToken + "'";
            ++expectedShiftAmount;
        }
    }
    if (expectedReduceAmount == 0) message << expectedShifts;
    throw std::runtime_error(message.str());
}
