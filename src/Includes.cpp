

#ifndef INCLUDES_CPP
#define INCLUDES_CPP

#include "benchmarks/Stopwatch.cpp"
#include "benchmarks/Benchmarker.cpp"
#include "ir/IRInvalidTypeConstructionException.cpp"
#include "frontend/ASTConvIncludes.cpp"

#include "ir/IRIncludes.cpp"

#include "codegen/IRToLLVMIRConverter.cpp"
#include "ast/TreePrinter.cpp"
#include "ast/AbstractSyntaxTreeNode.cpp"
#include "ir/ConstantValue.cpp"
#include "testing/Tester.cpp"
#include "frontend/ErrorTraits.cpp"
#include "frontend/OverloadMatch.cpp"
#include "frontend/OverloadResolver.cpp"
#include "compiler/StringRef.cpp"
#include "compiler/StringStorage.cpp"
#include "compiler/StringLiteralPool.cpp"
#include "ir/IRExternalFunction.cpp"
#include "testing/PrintMessageCollector.cpp"
#include "testing/StringTests.cpp"
#include "testing/TestSuites.cpp"
#include "compiler/SupernovaCompiler.cpp"
#include "benchmarks/BenchmarkAlgorithms.cpp"

#include "benchmarks/RandomNumberGenerator.cpp"
#include "benchmarks/Biquad.cpp"
#include "benchmarks/Test1.cpp"
#include "benchmarks/Test2.cpp"
#include "benchmarks/Test3.cpp"
#include "benchmarks/Test4.cpp"
#include "benchmarks/BenchmarkSuite.cpp"

#include "cli/SupernovaCLI.cpp"

#endif INCLUDES_CPP
