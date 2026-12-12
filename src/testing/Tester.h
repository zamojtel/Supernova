

class TestInterpreterListener : public IRInterpreterListener {
private:
	size_t m_assertions_failed;
	size_t m_assertions_succeeded;
	std::vector<std::string> m_printed_messages;
	std::vector<bool> m_results;
public:
	TestInterpreterListener() : m_assertions_failed{ 0 }, m_assertions_succeeded{ 0 } {}
	void assertion_failed(size_t line_number, const std::string& error_msg) override {
		m_assertions_failed++;
		std::string msg = std::format("{}: {}", line_number, error_msg);
		std::cout << msg << std::endl;
	}
	void assertion_succeeded() override { m_assertions_succeeded++; }
	std::vector<bool>& get_results() { return m_results; }
	void print_called(const std::string& v) override { m_printed_messages.push_back(v); }
	void function_call_start(const std::vector<ConstantValue>& args, IRFunction* fn) override {}
	void function_call_end(IRFunction* fn, const ConstantValue& val) override {}
	size_t get_number_of_assertions_failed() { return m_assertions_failed; }
	std::vector<std::string>& get_messages() { return m_printed_messages; }
};

enum class TestMode {
	INTERPRETER_OUTPUT,
	JIT_OUTPUT,
};

namespace fs = std::filesystem;
class Tester {
private:
	TestMode m_mode;
	std::string m_source_dir;
	std::string m_expected_dir;
	std::map<std::string, ErrorType> m_error_name_to_error_type;
	static PrintMessageCollector m_print_msg_collector;
public:
	std::vector<std::string> read_expected_lines(const fs::path& file_path);
	Tester(const std::string& s_d, const std::string& e_d,TestMode m);
	bool run_single_test(const fs::path& source_file, const fs::path& expected_path,bool flag);
	bool run_all_tests(const std::vector<std::string>& test_names, const std::vector<std::string>& test_error_names);
	static std::string read_entire_file(const fs::path& file_path);
	static PrintMessageCollector& get_message_collector();
	bool compare_test_output(const fs::path& source_file, const std::vector<std::string>& actual_outputs, const std::vector<std::string>& expected_outputs);
};
