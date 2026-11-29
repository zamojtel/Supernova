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
#define ANTLR4CPP_STATIC
#pragma comment(lib,"antlr4-runtime.lib")

#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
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
#pragma comment(lib, "lua.lib")

#include "Includes.h"

#pragma comment(lib, "LLVMCore.lib")
#pragma comment(lib, "LLVMExecutionEngine.lib")
#pragma comment(lib, "LLVMIRReader.lib")
#pragma comment(lib, "LLVMJITLink.lib")
#pragma comment(lib, "LLVMObject.lib")
#pragma comment(lib, "LLVMOrcDebugging.lib")
#pragma comment(lib, "LLVMOrcJIT.lib")
#pragma comment(lib, "LLVMOrcShared.lib")
#pragma comment(lib, "LLVMOrcTargetProcess.lib")
#pragma comment(lib, "LLVMPasses.lib")
#pragma comment(lib, "LLVMRuntimeDyld.lib")
#pragma comment(lib, "LLVMSupport.lib")
#pragma comment(lib, "LLVMTargetParser.lib")
#pragma comment(lib, "LLVMX86CodeGen.lib")
#pragma comment(lib, "LLVMX86AsmParser.lib")
#pragma comment(lib, "LLVMX86Desc.lib")
#pragma comment(lib, "LLVMX86Disassembler.lib")
#pragma comment(lib, "LLVMX86Info.lib")
#pragma comment(lib, "LLVMCoroutines.lib")
#pragma comment(lib, "LLVMHipStdPar.lib")
#pragma comment(lib, "LLVMipo.lib")
#pragma comment(lib, "LLVMFrontendOpenMP.lib")
#pragma comment(lib, "LLVMFrontendOffloading.lib")
#pragma comment(lib, "LLVMObjectYAML.lib")
#pragma comment(lib, "LLVMLinker.lib")
#pragma comment(lib, "LLVMVectorize.lib")
#pragma comment(lib, "LLVMWindowsDriver.lib")
#pragma comment(lib, "LLVMOption.lib")
#pragma comment(lib, "LLVMCFGuard.lib")
#pragma comment(lib, "LLVMGlobalISel.lib")
#pragma comment(lib, "LLVMIRPrinter.lib")
#pragma comment(lib, "LLVMInstrumentation.lib")
#pragma comment(lib, "LLVMAsmPrinter.lib")
#pragma comment(lib, "LLVMSelectionDAG.lib")
#pragma comment(lib, "LLVMCodeGen.lib")
#pragma comment(lib, "LLVMTarget.lib")
#pragma comment(lib, "LLVMObjCARCOpts.lib")
#pragma comment(lib, "LLVMScalarOpts.lib")
#pragma comment(lib, "LLVMAggressiveInstCombine.lib")
#pragma comment(lib, "LLVMInstCombine.lib")
#pragma comment(lib, "LLVMTransformUtils.lib")
#pragma comment(lib, "LLVMBitWriter.lib")
#pragma comment(lib, "LLVMAnalysis.lib")
#pragma comment(lib, "LLVMProfileData.lib")
#pragma comment(lib, "LLVMSymbolize.lib")
#pragma comment(lib, "LLVMDebugInfoGSYM.lib")
#pragma comment(lib, "LLVMDebugInfoDWARF.lib")
#pragma comment(lib, "LLVMDebugInfoPDB.lib")
#pragma comment(lib, "LLVMAsmParser.lib")
#pragma comment(lib, "LLVMBitReader.lib")
#pragma comment(lib, "LLVMRemarks.lib")
#pragma comment(lib, "LLVMBitstreamReader.lib")
#pragma comment(lib, "LLVMTextAPI.lib")
#pragma comment(lib, "LLVMDebugInfoCodeView.lib")
#pragma comment(lib, "LLVMDebugInfoMSF.lib")
#pragma comment(lib, "LLVMDebugInfoBTF.lib")
#pragma comment(lib, "LLVMCodeGenTypes.lib")
#pragma comment(lib, "LLVMMCParser.lib")
#pragma comment(lib, "LLVMMCDisassembler.lib")
#pragma comment(lib, "LLVMMC.lib")
#pragma comment(lib, "LLVMBinaryFormat.lib")
#pragma comment(lib, "LLVMDemangle.lib")
#pragma comment(lib, "psapi.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "uuid.lib")
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "ntdll.lib")
#pragma comment(lib, "delayimp.lib")
#pragma comment(lib, "kernel32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "winspool.lib")
#pragma comment(lib, "oleaut32.lib")
#pragma comment(lib, "comdlg32.lib")
#pragma comment(lib, "zstd.lib")

#ifdef _DEBUG
#pragma comment(lib, "zlibd.lib")
#else
#pragma comment(lib, "zlib.lib")
#endif

class MyContextSuperClass : public antlr4::ParserRuleContext {
public:
	ReferencePtr<AbstractSyntaxTreeNode> m_node;
	MyContextSuperClass() = default;
	MyContextSuperClass(ParserRuleContext* parent, size_t invoking_state) : ParserRuleContext{ parent,invoking_state } {}
};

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

// for printing 
#include <llvm/MC/TargetRegistry.h>
#include <llvm/Target/TargetMachine.h>
#include <llvm/Target/TargetOptions.h>
#include <llvm/IR/LegacyPassManager.h>
#include <llvm/Support/CommandLine.h>
#include <llvm/TargetParser/Host.h>

#include "Includes.cpp"

int main(int argc, char* argv[]) {
	const fs::path tests_path = argc > 1 ? fs::path{ argv[1] } : fs::path{ "tests" };

	if (!fs::is_directory(tests_path)) {
		std::cout << "test directory not found: " << fs::absolute(tests_path) << '\n';
		return 1;
	}

	if (llvm::InitializeNativeTarget() || llvm::InitializeNativeTargetAsmPrinter()) {
		std::cout << "failed to initialize LLVM native target\n";
		return 1;
	}

	TestSuites test_suites;
	SupernovaCompiler supernova_compiler;
	test_suites.run_language_tests(tests_path);
	test_suites.run_supernova_jit_tests(tests_path / "supernova_tests.sn");
	test_suites.run_win64_abi_tests(tests_path / "win64_abi_tests.sn");

	BenchmarkSuite benchmark;
	benchmark.run_all(tests_path, "benchmark_results.csv");
	return 0;
}
