#pragma once

#include "expression.h"
#include <memory>
#include <vector>

// Forward declarations
class Stmt;
class ExpressionStmt;
class PrintStmt;
class VariableStmt;
class IfStmt;
class WhileStmt;
class RouteStmt;
class ReturnStmt;
class Block;

using StmtPtr = std::unique_ptr<Stmt>;

class StmtVisitor {
  public:
	virtual ~StmtVisitor() = default;
	virtual void visit_expression_stmt(const ExpressionStmt &stmt) = 0;
	virtual void visit_print_stmt(const PrintStmt &stmt) = 0;
	virtual void visit_var_stmt(const VariableStmt &stmt) = 0;
	virtual void visit_if(const IfStmt &stmt) = 0;
	virtual void visit_while(const WhileStmt &stmt) = 0;
	virtual void visit_route(const RouteStmt &stmt) = 0;
	virtual void visit_return(const ReturnStmt &stmt) = 0;
	virtual void visit_block(const Block &stmt) = 0;
};

class Stmt {
  public:
	virtual ~Stmt() = default;
	virtual void accept(StmtVisitor &visitor) const = 0;
};

class ExpressionStmt : public Stmt {
  public:
	explicit ExpressionStmt(ExprPtr expression);

	void accept(StmtVisitor &visitor) const override;

	ExprPtr expression;
};

class PrintStmt : public Stmt {
  public:
	explicit PrintStmt(ExprPtr expression);

	void accept(StmtVisitor &visitor) const override;

	ExprPtr expression;
};

class VariableStmt : public Stmt {
  public:
	const Token name;
	const std::unique_ptr<Expr> initializer;

	VariableStmt(Token name, std::unique_ptr<Expr> initalizer);

	void accept(StmtVisitor &visito) const override;
};

class IfStmt : public Stmt {
  public:
	ExprPtr condition;
	StmtPtr then_branch;
	StmtPtr else_branch;

	IfStmt(ExprPtr condition, StmtPtr then_branch, StmtPtr else_branch)
		: condition(std::move(condition)),
		  then_branch(std::move(then_branch)),
		  else_branch(std::move(else_branch)) {}

	void accept(StmtVisitor &visitor) const override {
		visitor.visit_if(*this);
	}
};

class WhileStmt : public Stmt {
  public:
	ExprPtr condition;
	StmtPtr body;

	WhileStmt(ExprPtr condition, StmtPtr body)
		: condition(std::move(condition)),
		  body(std::move(body)) {}

	void accept(StmtVisitor &visitor) const override {
		visitor.visit_while(*this);
	}
};

class RouteStmt : public Stmt {
  public:
	Token name;
	std::vector<Token> params;
	std::vector<StmtPtr> body;

	RouteStmt(Token name, std::vector<Token> params, std::vector<StmtPtr> body)
		: name(std::move(name)),
		  params(std::move(params)),
		  body(std::move(body)) {}

	void accept(StmtVisitor &visitor) const override {
		visitor.visit_route(*this);
	}
};

class ReturnStmt : public Stmt {
  public:
	ExprPtr value;

	ReturnStmt(ExprPtr value)
		: value(std::move(value)) {}

	void accept(StmtVisitor &visitor) const override {
		visitor.visit_return(*this);
	}
};

class Block : public Stmt {
  public:
	explicit Block(std::vector<std::unique_ptr<Stmt>> statements);

	const std::vector<std::unique_ptr<Stmt>> statements;

	void accept(StmtVisitor &visitor) const override;
};
