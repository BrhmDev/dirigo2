
#include "LRParser.h" // "includes" and "using" will be preserved
#include "AST.h"
using PARSER = LRParser;
using LABEL = Label;

void OnReduce(size_t production, const std::vector<ParseFrame*>& frames, ParseFrame* resultFrame) {
	switch (production) {
		case 8:
			resultFrame->node = PARSER::createNode(LABEL::EXPR_OR, frames[1]->node, frames[3]->node, NULL, NULL);
			break;
		case 9:
			resultFrame->node = PARSER::createNode(LABEL::EXPR_AND, frames[1]->node, frames[3]->node, NULL, NULL);
			break;
		case 10:
			resultFrame->node = PARSER::createNode(LABEL::EXPR_EQ, frames[1]->node, frames[3]->node, NULL, NULL);
			break;
		case 11:
			resultFrame->node = PARSER::createNode(LABEL::EXPR_REL, frames[1]->node, frames[3]->node, NULL, NULL);
			break;
		case 12:
			resultFrame->node = PARSER::createNode(LABEL::EXPR_ADD, frames[1]->node, frames[3]->node, NULL, NULL);
			break;
		case 13:
			resultFrame->node = PARSER::createNode(LABEL::EXPR_MUL, frames[1]->node, frames[3]->node, NULL, NULL);
			break;
		default:
			break;
	}
}
