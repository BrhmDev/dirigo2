
#include "LRParser.h" // "includes" and "using" will be preserved
#include "AST.h"
using PARSER = LRParser;
using enum Label;

void OnReduce(size_t production, const std::vector<ParseFrame*>& frames, ParseFrame* resultFrame) {
	switch (production) {
		case 7:
			resultFrame->node = PARSER::createNode(STMT_MULTI, frames[1]->node);
			break;
		case 8:
			resultFrame->node = PARSER::addNodeToFront(frames[2]->node, frames[1]->node);
			break;
		case 17:
			resultFrame->node = frames[1]->node;
			break;
		case 18:
			resultFrame->node = PARSER::createNode(EXPR_OR, frames[1]->node, frames[3]->node);
			break;
		case 20:
			resultFrame->node = PARSER::createNode(EXPR_AND, frames[1]->node, frames[3]->node);
			break;
		case 22:
			resultFrame->node = PARSER::createNode(EXPR_EQ, frames[1]->node, frames[3]->node);
			break;
		case 25:
			resultFrame->node = PARSER::createNode(EXPR_REL, frames[1]->node, frames[3]->node);
			break;
		case 28:
			resultFrame->node = PARSER::createNode(EXPR_ADD, frames[1]->node, frames[3]->node);
			break;
		case 31:
			resultFrame->node = PARSER::createNode(EXPR_MUL, frames[1]->node, frames[3]->node);
			break;
		case 47:
			resultFrame->node = PARSER::createNode(FUNCTION_CALL, frames[1]->node, frames[3]->node);
			break;
		case 48:
			resultFrame->node = PARSER::createNode(STMT_FUNCTION_DEC, frames[2]->node, frames[4]->node, frames[6]->node);
			break;
		case 49:
			resultFrame->node = frames[1]->node;
			break;
		case 50:
			resultFrame->node = PARSER::addNodeToBack(frames[2]->node, PARSER::createNode(STMT_RETURN, frames[4]->node));
			break;
		case 51:
			resultFrame->node = frames[1]->node;
			break;
		case 52:
			resultFrame->node = PARSER::createNode(STMT_MULTI);
			break;
		case 53:
			resultFrame->node = PARSER::createNode(STMT_DEC, frames[2]->node);
			break;
		case 54:
			resultFrame->node = PARSER::createNode(STMT_ASSIGN, frames[1]->node, frames[3]->node);
			break;
		default:
			break;
	}
}
