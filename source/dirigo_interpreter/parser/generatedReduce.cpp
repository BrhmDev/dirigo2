
#include "LRParser.h" // "includes" and "using" will be preserved
#include "AST.h"
using PARSER = LRParser;
using LABEL = Label;

void OnReduce(size_t production, const std::vector<ParseFrame*>& frames, ParseFrame* resultFrame) {
	switch (production) {
		case 0:
			resultFrame->node = PARSER::createNode(LABEL::EPXR_ADD, frames[1]->node, frames[3]->node, nullptr, nullptr);
			break;
		case 1:
			resultFrame->node = PARSER::createNode(LABEL::EPXR_ADD, frames[1]->node, frames[2]->node, frames[3]->node, nullptr);
			break;
		default:
			break;
	}
}
