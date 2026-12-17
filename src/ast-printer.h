#pragma once
#include "expression.h"
#include "statement.h"
#include <string>
#include <vector>

class AstPrinter : public Visitor, public StmtVisitor {
  public:
	// entry point: takes the root of a tree and returns its printed form
	std::string print(const Expr &expr);
	std::string print(const Stmt &stmt);
	std::string print(const std::vector<StmtPtr> &statements);

	// one override per node type, matching Visitor exactly
	Value visit_binary(const BinaryExpr &expr) override;
	Value visit_unary(const UnaryExpr &expr) override;
	Value visit_literal(const LiteralExpr &expr) override;
	Value visit_grouping(const GroupingExpr &expr) override;
	Value visit_variable(const VariableExpr &expr) override;
	Value visit_assign(const AssignExpr &expr) override;

	void visit_expression_stmt(const ExpressionStmt &stmt) override;
	void visit_print_stmt(const PrintStmt &stmt) override;
	void visit_var_stmt(const VariableStmt &stmt) override;
	void visit_if(const IfStmt &stmt) override;
	void visit_while(const WhileStmt &stmt) override;
	void visit_block(const Block &stmt) override;

	Value visit_call(const CallExpr &expr) override;
	void visit_route(const RouteStmt &stmt) override;
	void visit_return(const ReturnStmt &stmt) override;

  private:
	// shared helper: "(" + name + " " + each child's printed form + ")"
	std::string parenthesize(const std::string &name,
							 const std::vector<const Expr *> &children);

	std::string out_;
};
