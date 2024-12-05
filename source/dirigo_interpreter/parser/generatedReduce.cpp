
#include "LRParser.h" // "includes" and "using" will be preserved
#include "AST.h"
using PARSER = LRParser;
using LABEL = Label;

ParseFrame* OnReduce(int production, const std::vector<ParseFrame*>& frames) {
	ParseFrame* newFrame;
	switch (production) {
		case 0:
			newFrame->node = PARSER::createNode(LABEL::EPXR_ADD, frames[1]->node, frames[3]->node, nullptr, nullptr);
			break;
		case 1:
			newFrame->node = PARSER::createNode(LABEL::EPXR_ADD, frames[1]->node, frames[2]->node, frames[3]->node, nullptr);
			break;
		default:
			break;
	}
	return newFrame;
}
