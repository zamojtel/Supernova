#include <iostream>
#include <vector>
#include <set>
#include <array>
#include <variant>
#include <queue>
#include <string>
#include <format>
#include <fstream>
#include <typeinfo>
#include <optional>
#include <type_traits>
#include <functional>
#include <unordered_map>
#include <filesystem>
#include <sstream>
#include <algorithm>
#include <memory>
#include <cmath>
#include <chrono>
#include <random>
#include <numbers>
#include <windows.h>
#include <psapi.h>
#undef ERROR
#undef VOID
#undef CONST
#include <ParserRuleContext.h>
#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/BasicBlock.h"
#include "llvm/IR/Type.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/IR/Verifier.h"

#include <llvm/ExecutionEngine/Orc/ThreadSafeModule.h>
#include <llvm/ExecutionEngine/Orc/LLJIT.h>
#include <llvm/Support/TargetSelect.h>
#include <llvm/Support/Error.h>
#include <llvm/Passes/PassBuilder.h>
#include <lua.hpp>
#include "Includes.h"

class MyContextSuperClass : public antlr4::ParserRuleContext {
public:
	ReferencePtr<AbstractSyntaxTreeNode> m_node;
	MyContextSuperClass() = default;
	MyContextSuperClass(ParserRuleContext* parent, size_t invoking_state) : ParserRuleContext{ parent,invoking_state } {}
};

#include <string_view>
#include "grammar/generated/GrammarBaseListener.h"
#include "grammar/generated/GrammarLexer.h"
#include "grammar/generated/GrammarListener.h"
#include "grammar/generated/GrammarParser.h"

#include "grammar/generated/GrammarBaseListener.cpp"
#include "grammar/generated/GrammarLexer.cpp"
#include "grammar/generated/GrammarParser.cpp"

#include <Tree/ParseTreeListener.h>
#include <Tree/IterativeParseTreeWalker.h>
#include <tree/ErrorNode.h>

#include <llvm/MC/TargetRegistry.h>
#include <llvm/Target/TargetMachine.h>
#include <llvm/Target/TargetOptions.h>
#include <llvm/IR/LegacyPassManager.h>
#include <llvm/Support/CommandLine.h>
#include <llvm/TargetParser/Host.h>
#include "Includes.cpp"

int main(int argc, char* argv[]) {

	if (llvm::InitializeNativeTarget() || llvm::InitializeNativeTargetAsmPrinter()) {
		std::cout << "failed to initialize LLVM native target\n";
		return 1;
	}

	SupernovaCLI cli;
	return cli.run(argc,argv);

}
