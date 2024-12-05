//
// Created by arnok on 5/12/2024.
//

#include "LRParser.h" // "include" and "using" statements will be preserved
using PARSER = LRParser;
using LABEL = VariableType;

ParseFrame* OnReduce(int production, const std::vector<ParseFrame*>& frames) {
	ParseFrame* newFrame;
	switch (production) {
		case 0:
			newFrame->node = PARSER::createNode(LABEL::FUNCTION_CALL, frames[1]->node, frames[3]->node, nullptr, nullptr);
			break;
		case 1:
			newFrame->node = PARSER::createNode(LABEL::FUNCTION_CALL, frames[1]->node, frames[2]->node, frames[3]->node, nullptr);
			break;
		default:
			break;
	}
	return newFrame;
}
