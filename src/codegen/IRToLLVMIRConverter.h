
class IRToLLVMIRConverter {
private:
	enum class Win64AbiKind {
		DIRECT, // primitive types, pointers,references, void and SIMD vectors float[N]
		COERC_INT, // small struct/union of size 1,2,4,8 bytes
		INDIRECT, // struct/union of size > 8 or 3,5,6,7 B
		SRET, // result returned by the other hidden parameter
	};

	struct Win64AbiType {
		Win64AbiKind m_kind;
		llvm::Type* m_abi_type;
		llvm::Type* m_orig_type;
	};

	std::unique_ptr<llvm::LLVMContext> m_context;
	std::unique_ptr<llvm::Module> m_module;
	llvm::Function* m_current_fn{};
	llvm::IRBuilder<>* m_builder{};
	std::vector<llvm::BasicBlock*> m_llvm_basic_blocks;
	std::unordered_map<IRBasicBlock*, llvm::BasicBlock*> m_llvm_block_map;
	std::vector<llvm::Function*> m_llvm_functions;
	IRProgram *m_ir_program;
	const std::string m_prefix_for_function;
	std::vector<llvm::Constant*> m_llvm_constants;
	std::vector<llvm::GlobalVariable*> m_global_variables;
	std::vector<llvm::Value*> m_variables;
	std::vector<llvm::Value*> m_triple_values;
	std::vector<llvm::FunctionCallee> m_function_callees;
	bool m_verbose = true;
	IRFunction* m_current_ir_fn = nullptr;
	llvm::Value* m_current_sret_ptr = nullptr;
public:
	IRToLLVMIRConverter(IRProgram* ir_prog);
	llvm::orc::ThreadSafeModule convert(const llvm::DataLayout& data_layout,bool verbose = true);
	void convert_function(IRFunction* current_fn);
	void create_llvm_function(IRBaseFunction* current_fn);
	void create_llvm_basic_blocks(IRFunction* current_fn);
	llvm::Value* get_operand_value(const IROperand& op);
	llvm::Value* get_operand_address(const IROperand& op);
	llvm::Value* auto_cast(llvm::Value* src, llvm::Type* dstTy,bool srcIsSigned, bool dstIsSigned);
	void convert_arithmetic_operation(llvm::Instruction::BinaryOps op_code, IRTriple* triple);
	llvm::Type* get_llvm_type(IRBasicType type) const;
	llvm::Type* get_llvm_type(const TypeRef& type) const;
	llvm::CallInst* get_function_call_instance(IRTriple* triple, void* fn_address);
	llvm::CallInst* get_function_call_instance_array(IRTriple* triple, void* fn_address);
	llvm::FunctionType* get_llvm_function_type(IRBaseFunction* base_fn);
	llvm::Value* expand_vector(llvm::Value* val, const TypeRef& type, size_t count, size_t result_count);
	llvm::CmpInst::Predicate get_cmp_predicate(IROperation operation, bool is_float, bool is_signed);
	Win64AbiType classify_param_abi(const TypeRef& type) const;
	Win64AbiType classify_return_abi(const TypeRef& type) const;
	Win64AbiType classify_abi(const TypeRef& type, bool is_return) const;
	llvm::Type* get_abi_type(size_t size) const;
	llvm::AllocaInst* create_entry_alloca(llvm::Type* ty, const char* name);
};