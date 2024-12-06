
#include "LRParser.h" // "includes" and "using" will be preserved
#include "AST.h"
using PARSER = LRParser;
using enum Label;

void PARSER::OnReduce(size_t production, const std::vector<ParseFrame>& frames, ParseFrame* resultFrame) {
	switch (production) {
		case 0:
			saveAST(frames[0].node);
			break;
		case 1:
			resultFrame->node = createNode(STMT_FUNCTION_CALL, frames[0].node);
			break;
		case 2:
			resultFrame->node = frames[0].node;
			break;
		case 3:
			resultFrame->node = frames[0].node;
			break;
		case 4:
			resultFrame->node = frames[0].node;
			break;
		case 5:
			resultFrame->node = frames[0].node;
			break;
		case 6:
			resultFrame->node = frames[0].node;
			break;
		case 7:
			resultFrame->node = frames[0].node;
			break;
		case 8:
			resultFrame->node = createNode(STMT_MULTI, frames[0].node);
			break;
		case 9:
			resultFrame->node = addNodeToFront(frames[1].node, frames[0].node);
			break;
		case 10:
			resultFrame->node = frames[1].node;
			break;
		case 11:
			resultFrame->node = createNode(STMT_IF, frames[2].node, frames[4].node);
			break;
		case 12:
			resultFrame->node = createNode(STMT_IF, frames[2].node, frames[4].node, frames[6].node);
			break;
		case 13:
			resultFrame->node = createNode(STMT_FOR, frames[2].node, frames[4].node, frames[6].node);
			break;
		case 14:
			resultFrame->node = createNode(STMT_WHILE, frames[2].node, frames[4].node);
			break;
		case 15:
			resultFrame->node = createNode(EXPR, frames[0].node);
			break;
		case 16:
			resultFrame->node = frames[0].node;
			break;
		case 17:
			resultFrame->node = createNode(EXPR_OR, frames[0].node, frames[2].node);
			break;
		case 18:
			resultFrame->node = frames[0].node;
			break;
		case 19:
			resultFrame->node = createNode(EXPR_AND, frames[0].node, frames[2].node);
			break;
		case 20:
			resultFrame->node = frames[0].node;
			break;
		case 21:
			resultFrame->node = createNode(EXPR_EQ, frames[0].node, frames[2].node);
			break;
		case 23:
			resultFrame->node = frames[0].node;
			break;
		case 24:
			resultFrame->node = createNode(EXPR_REL, frames[0].node, frames[2].node);
			break;
		case 26:
			resultFrame->node = frames[0].node;
			break;
		case 27:
			resultFrame->node = createNode(EXPR_ADD, frames[0].node, frames[2].node);
			break;
		case 28:
			resultFrame->node = createNode(EXPR_SUB, frames[0].node, frames[2].node);
			break;
		case 29:
			resultFrame->node = frames[0].node;
			break;
		case 30:
			resultFrame->node = createNode(EXPR_MUL, frames[0].node, frames[2].node);
			break;
		case 31:
			resultFrame->node = createNode(EXPR_DIV, frames[0].node, frames[2].node);
			break;
		case 32:
			resultFrame->node = createNode(STRING, frames[0].node);
			break;
		case 33:
			resultFrame->node = frames[0].node;
			break;
		case 34:
			resultFrame->node = createNode(EXPR_NEGATIVE, frames[0].node);
			break;
		case 35:
			resultFrame->node = frames[0].node;
			break;
		case 36:
			resultFrame->node = createNode(EXPR_NOT, frames[0].node);
			break;
		case 37:
			resultFrame->node = createNode(NUMBER, frames[0].node);
			break;
		case 38:
			resultFrame->node = createNode(IDENTIFIER, frames[0].node);
			break;
		case 39:
			resultFrame->node = createNode(FUNCTION_CALL, frames[0].node);
			break;
		case 40:
			resultFrame->node = createNode(EXPR, frames[1].node);
			break;
		case 41:
			resultFrame->node = createNode(TRUE, frames[0].node);
			break;
		case 42:
			resultFrame->node = createNode(FALSE, frames[0].node);
			break;
		case 43:
			resultFrame->node = addNodeToFront(frames[2].node, frames[0].node);
			break;
		case 44:
			resultFrame->node = createNode(ARG_LIST, frames[0].node);
			break;
		case 45:
			resultFrame->node = createNode(FUNCTION_CALL, frames[0].node, frames[2].node);
			break;
		case 46:
			resultFrame->node = createNode(STMT_FUNCTION_DEC, frames[1].node, frames[3].node, frames[5].node);
			break;
		case 47:
			resultFrame->node = frames[0].node;
			break;
		case 48:
			resultFrame->node = addNodeToBack(frames[1].node, createNode(STMT_RETURN, frames[3].node));
			break;
		case 49:
			resultFrame->node = frames[0].node;
			break;
		case 50:
			resultFrame->node = createNode(STMT_MULTI);
			break;
		case 51:
			resultFrame->node = createNode(STMT_DEC, frames[1].node);
			break;
		case 52:
			resultFrame->node = createNode(STMT_ASSIGN, frames[0].node, frames[2].node);
			break;
		default:
			break;
	}
}
