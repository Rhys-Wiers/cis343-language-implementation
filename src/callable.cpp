#include "callable.h"

int LoxFunction::arity() const {
	return static_cast<int>(declaration->params.size());
}

std::string LoxFunction::to_string() const {
	return "<fn " + declaration->name.lexeme + ">";
}

Value LoxFunction::call(Evaluator &evaluator, const std::vector<Value> &arguments) {
	auto env = std::make_shared<Environment>(closure);
	for (size_t i = 0; i < declaration->params.size(); ++i) {
		env->define(declaration->params[i].lexeme, arguments[i]);
	}

	try {
		evaluator.execute_block(declaration->body, env);
	} catch (const ReturnException &ret) {
		return ret.value;
	}

	return nullptr; // Implicit nil return
}
