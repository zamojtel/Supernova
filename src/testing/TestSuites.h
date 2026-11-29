
class TestSuites {
public:
	void run_language_tests(const fs::path& tests_path);
	void run_supernova_jit_tests(const fs::path& tests_path);
	void run_win64_abi_tests(const fs::path& tests_path);
};