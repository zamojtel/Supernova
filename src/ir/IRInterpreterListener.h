class IRInterpreterListener {
public:
	virtual void assertion_failed(size_t line_number, const std::string& error_msg) {}
	virtual void assertion_succeeded() {}
	virtual void print_called(const std::string& v) {}
	virtual void function_call_start(const std::vector<ConstantValue>& args, IRFunction* fn) {}
	virtual void function_call_end(IRFunction* fn,const ConstantValue& r_value) {}
	virtual ~IRInterpreterListener() = default;
};