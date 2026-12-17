#pragma once
#include "statement.h"
#include "value.h"
#include <memory>
#include <string>
#include <vector>

class Evaluator;
class Environment;

struct ReturnException {
	Value value;
};

class Callable {
  public:
	virtual ~Callable() = default;
	virtual int arity() const = 0;
	virtual Value call(Evaluator &evaluator, const std::vector<Value> &arguments) = 0;
	virtual std::string to_string() const = 0;
};

class HbRoute : public Callable {
  public:
	const RouteStmt *declaration;
	std::shared_ptr<Environment> closure;

	HbRoute(const RouteStmt *declaration, std::shared_ptr<Environment> closure)
		: declaration(declaration), closure(std::move(closure)) {}

	int arity() const override;
	Value call(Evaluator &evaluator, const std::vector<Value> &arguments) override;
	std::string to_string() const override;
};
