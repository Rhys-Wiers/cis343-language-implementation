#include "ast-printer.h"
#include "token.h"

std::string AstPrinter::print(const Expr &expression) {
	// start the recursion by calling accept on expression
	return to_string(expression.accept(*this));
}

std::string AstPrinter::print(const Stmt &stmt) {
	out_.clear();
	stmt.accept(*this);
	return out_;
}

std::string AstPrinter::print(const std::vector<StmtPtr> &statements) {
	out_.clear();
	for (size_t i = 0; i < statements.size(); ++i) {
		if (statements[i] != nullptr) {
			out_ += "\n";
		}
		statements[i]->accept(*this);
	}
	return out_;
}

Value AstPrinter::visit_binary(const BinaryExpr &expression) {
	// parenthesize using the operator's lexeme and both children
	std::vector<const Expr *> children = {expression.left.get(), expression.right.get()};
	return parenthesize(expression.op.lexeme, children);
}

Value AstPrinter::visit_unary(const UnaryExpr &expression) {
	// parenthesize using the operator's lexeme and the one child
	std::vector<const Expr *> child = {expression.right.get()};
	return parenthesize(expression.op.lexeme, child);
}

Value AstPrinter::visit_grouping(const GroupingExpr &expression) {
	// parenthesize using the fixed name "group" and the inner expression
	std::vector<const Expr *> expressionession = {expression.expr.get()};
	return parenthesize("group", expressionession);
}

Value AstPrinter::visit_literal(const LiteralExpr &expression) {
	return to_string(expression.val);
}

Value AstPrinter::visit_variable(const VariableExpr &expr) {
	return expr.name.lexeme;
}

Value AstPrinter::visit_assign(const AssignExpr &expr) {
	return parenthesize("= " + expr.name.lexeme, {expr.value.get()});
}

void AstPrinter::visit_var_stmt(const VariableStmt &stmt) {
	out_ += "(var " + stmt.name.lexeme;
	if (stmt.initializer != nullptr) {
		out_ += " " + to_string(stmt.initializer->accept(*this));
	}
	out_ += ")";
}

void AstPrinter::visit_expression_stmt(const ExpressionStmt &stmt) {
	out_ += to_string(stmt.expression->accept(*this));
}

void AstPrinter::visit_print_stmt(const PrintStmt &stmt) {
	out_ += "(print " + to_string(stmt.expression->accept(*this)) + ")";
}

void AstPrinter::visit_if(const IfStmt &stmt) {
	out_ += "(if " + to_string(stmt.condition->accept(*this)) + " ";
	stmt.then_branch->accept(*this);
	if (stmt.else_branch != nullptr) {
		out_ += " ";
		stmt.else_branch->accept(*this);
	}
	out_ += ")";
}

void AstPrinter::visit_while(const WhileStmt &stmt) {
	out_ += "(while " + to_string(stmt.condition->accept(*this)) + " ";
	stmt.body->accept(*this);
	out_ += ")";
}

Value AstPrinter::visit_call(const CallExpr &expr) {
	std::vector<const Expr *> children;
	children.push_back(expr.callee.get());
	for (const auto &arg : expr.arguments) {
		children.push_back(arg.get());
	}
	return parenthesize("call", children);
}

void AstPrinter::visit_route(const RouteStmt &stmt) {
	out_ += "(route " + stmt.name.lexeme + "(";
	for (size_t i = 0; i < stmt.params.size(); ++i) {
		if (i > 0)
			out_ += " ";
		out_ += stmt.params[i].lexeme;
	}
	out_ += ")";
	for (const auto &s : stmt.body) {
		if (s != nullptr) {
			out_ += " ";
			s->accept(*this);
		}
	}
	out_ += ")";
}

void AstPrinter::visit_return(const ReturnStmt &stmt) {
	out_ += "(return";
	if (stmt.value != nullptr) {
		out_ += " " + to_string(stmt.value->accept(*this));
	}
	out_ += ")";
}

void AstPrinter::visit_block(const Block &stmt) {
	out_ += "(block";

	for (const auto &s : stmt.statements) {
		if (s != nullptr) {
			out_ += " ";
			s->accept(*this);
		}
	}
	out_ += ")";
}

std::string AstPrinter::parenthesize(const std::string &name, const std::vector<const Expr *> &children) {
	// build string with "(name child1 child2)" format
	std::string str = "(" + name;
	// call accept of each child
	for (const Expr *c : children) {
		str.append(" ");
		str.append(to_string(c->accept(*this)));
	}
	return str + ")";
}
