#ifndef INCLUDES_H
#define INCLUDES_H

#include "benchmarks/Stopwatch.h"
#include "benchmarks/Benchmarker.h"
#include "ir/IRInvalidTypeConstructionException.h"
#include "ast/TreeNodeType.h"
#include "ast/OperationType.h"

#include "compiler/ReferencePtr.h"
#include "compiler/FunctionNames.h"

#include "compiler/DataType.h"

#include "compiler/StringLayout.h"
#include "compiler/StringRef.h"
#include "compiler/StringStorage.h"
#include "compiler/StringLiteralPool.h"
#include "testing/StringTests.h"

#include "frontend/ErrorType.h"
#include "ir/IRIncludes.h"

#include "ast/AbstractSyntaxTreeNode.h"
#include "ast/ListNode.h"
#include "ast/IdentifierNode.h"
#include "ast/NamedListElementNode.h"
#include "ast/NamedInitializationListNode.h"
#include "ast/UnnamedInitializationListNode.h"
#include "ast/BasicTypeNode.h"

#include "ast/BreakNode.h"
#include "ast/ContinueNode.h"


#include "ast/PrintNode.h"
#include "ast/PrintTypeNode.h"

#include "ast/QualifierNode.h"
#include "ast/ArrayNode.h"
#include "ast/ArrayAccessNode.h"
#include "ast/PointerNode.h"

#include "ast/TypeModifierNode.h"
#include "ast/DataTypeNode.h"
#include "ast/SizeOfNode.h"

#include "ast/AssertNode.h"

#include "ast/DeclarationListItemNode.h"
#include "ast/DeclarationNode.h"
#include "ast/AssignmentNode.h"

#include "ast/MemberAccessNode.h"
#include "ast/MemberDeclarationNode.h"
#include "ast/CompositeNode.h"
#include "ast/StructNode.h"
#include "ast/UnionNode.h"

#include "ast/FunctionParameterNode.h"
#include "ast/FunctionDefNode.h"

#include "ast/StatementNode.h"
#include "ast/BlockNode.h"
#include "ast/IfNode.h"

#include "ast/FunctionNode.h"
#include "ast/FunctionCallNode.h"

#include "ast/ProgNode.h"
#include "ast/BinaryOperatorNode.h"

#include "ast/ConstantNode.h"

#include "ast/ReinterpretNode.h"
#include "ast/CastNode.h"
#include "ast/IncrementationNode.h"
#include "ast/DecrementationNode.h"
#include "ast/ReferenceNode.h"

#include "ast/AndNode.h"
#include "ast/OrNode.h"
#include "ast/BooleanNotNode.h"


#include "ast/ForNode.h"
#include "ast/WhileNode.h"
#include "ast/DoWhileNode.h"
#include "ast/ReturnNode.h"
#include "ast/TreePrinter.h"
#include "ast/AddressOfNode.h"
#include "ast/DereferenceNode.h"
#include "ast/SelectNode.h"
#include "ast/BitwiseNotNode.h"
#include "ast/UnaryMinusNode.h"
#include "ast/MallocNode.h"
#include "ast/FreeNode.h"
#include "ast/StringLiteralNode.h"
#include "ast/CharLiteralNode.h"
#include "ast/MemcpyNode.h"

#include "ir/IRPrinter.h"
#include "ir/IRDataTypeTraits.h"

#include "codegen/IRToLLVMIRIncludes.h"

#include "frontend/Error.h"
#include "frontend/ErrorList.h"
#include "frontend/ErrorTraits.h"

#include "testing/PrintListener.h"
#include "testing/PrintMessageCollector.h"
#include "ast/ParserHelper.h"
#include "ir/UselessControlFlowEliminator.h"
#include "frontend/CandidateComparison.h"
#include "frontend/OverloadMatch.h"
#include "frontend/OverloadResolver.h"
#include "ir/IRExternalFunction.h"

#include "frontend/ASTConvIncludes.h"
#include "testing/Tester.h"
#include "compiler/SupernovaCompiler.h"
#include "testing/TestSuites.h"
#include "benchmarks/BenchmarkAlgorithms.h"

#include "benchmarks/RandomNumberGenerator.h"
#include "benchmarks/Test1.h"
#include "benchmarks/Test2.h"
#include "benchmarks/Biquad.h"
#include "benchmarks/Test3.h"
#include "benchmarks/Test4.h"

#include "benchmarks/BenchmarkSuite.h"
#include "cli/SupernovaCLI.h"

#endif INCLUDES_H