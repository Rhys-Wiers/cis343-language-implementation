#include "ast-printer.h"
#include "error.h"
#include "evaluator.h"
#include "parser.h"
#include "scanner.h"
#include "token.h"
#include <cstring>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <unistd.h>
#include <vector>

static Evaluator evaluator;

void run(std::string &source) {
	Scanner scanner(source);
	Parser parser(scanner.scan_tokens());

	std::vector<StmtPtr> statements = parser.parse();
	if (parser.had_error())
		return;

	try {
		for (const auto &stmt : statements) {
			if (stmt) {
				evaluator.evaluate(*stmt);
			}
		}
	} catch (const RuntimeError &error) {
		std::cerr << "[line " << error.op_.line << "] " << error.what() << '\n';
	}
}

int run_file(char *file, int mode) {
	// locate file
	std::ifstream my_file(file);

	// check that it opened
	if (!my_file.is_open()) {
		std::cerr << "Error: Could not open the file." << '\n';
		return 66; // return exit code that indicates the error that occurred
	}

	// read whole file
	// start AI code
	std::string content((std::istreambuf_iterator<char>(my_file)), std::istreambuf_iterator<char>());
	// end AI code

	Scanner scanner(content);
	Parser parser(scanner.scan_tokens());
	AstPrinter printer;

	std::vector<StmtPtr> statements = parser.parse();
	if (parser.had_error()) {
		my_file.close();
		return 65;
	}

	try {
		for (const auto &stmt : statements) {
			if (stmt) {
				if (mode == 0)
					evaluator.evaluate(*stmt);
				else
					printer.print(*stmt);
			}
		}
	} catch (const RuntimeError &error) {
		std::cerr << "[line " << error.op_.line << "] " << error.what() << '\n';
		return 70;
	}
	if (had_error() || parser.had_error()) {
		my_file.close();
		return 65;
	}
	my_file.close();
	return 0;
}

void enter_repl() {
	// enter REPL mode
	bool interactive = isatty(STDIN_FILENO);

	std::string line;

	// read input
	while (true) {
		if (interactive)
			std::cout << "> " << std::flush;
		if (!std::getline(std::cin, line)) {
			if (interactive)
				std::cout << '\n';
			break;
		}

		run(line);
		std::cout << std::flush;
		reset_error();
	}
}

int main(int argc, char *argv[]) {

	// check mode
	if (argc == 1) {
		enter_repl();
		return 0;
	} else if (argc == 2) {
		return run_file(argv[1], 0);
	} else if (argc == 3) {
		if (std::strcmp(argv[1], "-ast")) {
			return run_file(argv[2], 1);
		} else if (std::strcmp(argv[2], "-ast")) {
			return run_file(argv[1], 1);
		}
	}

	std::cout << "Too many arguments. Only one file allowed at a time."
			  << '\n';
	return 64;
}
