
void SupernovaCLI::print_usage() const {
	std::cout << m_usage << std::endl;
}

int SupernovaCLI::run_sn_file(const fs::path& file_path, bool use_interpreter, bool verbose) {

	if (!fs::is_regular_file(file_path))
	{
		std::cerr << "not a regular file" << std::endl;
		return 1;
	}

	std::string source_code = Tester::read_entire_file(file_path);
	try {
		SupernovaCompiler sn_compiler;
		if (use_interpreter) {
			sn_compiler.compile_to_ir(source_code,verbose);
			sn_compiler.run_interpreter();
			return 0;
		}
		else {
			sn_compiler.compile(source_code,verbose);
			Tester::get_message_collector().clear();
			Tester::get_message_collector().set_print_to_console(true);
			sn_compiler.get_function<void(*)()>("_global_function", {})();
			IRFunction* main_fn = sn_compiler.m_ir_program.get_function(FunctionNames::m_main_fn, {});
			if (!main_fn)
				throw std::runtime_error("no main function found");

			if (main_fn->get_return_type().remove_qualifiers().is_void()) {
				sn_compiler.get_function<void(*)()>(FunctionNames::m_main_fn, {})();
				return 0;
			}
			else
				return sn_compiler.get_function<int(*)()>(FunctionNames::m_main_fn, {})();
		}
	}
	catch (const std::exception& e) {
		std::cerr << e.what() << std::endl;
		return 1;
	}
}

int SupernovaCLI::run(int argc, char* argv[]) {

	if (argc < 2) {
		print_usage();
		return 0;
	}

	std::string_view cmd = argv[1];
	
	if (cmd == "--help" || cmd == "-h") {
		print_usage();
		return 0;
	}
	else if (cmd == "--tests" || cmd == "--abi" || cmd == "--benchmarks" || cmd == "--all") {
		fs::path tests_path = (argc > 2) ? fs::path{ argv[2] } : fs::path{ "tests" };
		if (!fs::is_directory(tests_path)) {
			std::cerr << "could not find tests_path directory" << std::endl;
			return 1;
		}

		try
		{
			TestSuites test_suites;
			if (cmd == "--tests") {
				test_suites.run_language_tests(tests_path);
				return 0;
			}
			else if (cmd == "--abi") {
				test_suites.run_supernova_jit_tests(tests_path / "supernova_tests.sn");
				test_suites.run_win64_abi_tests(tests_path / "win64_abi_tests.sn");
				return 0;
			}
			else if (cmd == "--benchmarks") {
				BenchmarkSuite benchmark;
				benchmark.run_all(tests_path, "benchmark_results.csv");
				return 0;
			}
			else {
				test_suites.run_language_tests(tests_path);
				test_suites.run_win64_abi_tests(tests_path / "win64_abi_tests.sn");
				test_suites.run_supernova_jit_tests(tests_path / "supernova_tests.sn");
				BenchmarkSuite benchmark;
				benchmark.run_all(tests_path, "benchmark_results.csv");
				return 0;
			}
		}
		catch (const std::exception& e)
		{
			std::cerr << e.what() << std::endl;
			return 1;
		}
	}
	else if (cmd == "run" || !cmd.starts_with('-')) {
		fs::path file_path;
		int flag_start;
		std::vector<std::string> flags;

		if (cmd == "run") {
			if (argc < 3) {
				std::cerr << "missing file path" << std::endl;
				print_usage();
				return 1;
			}

			file_path = argv[2];
			flag_start = 3;
		}
		else {
			file_path = cmd;
			flag_start = 2;
		}

		bool is_interpret_flag = false;
		bool is_verbose_flag = false;
		for (size_t i = flag_start; i < argc; i++)
		{
			std::string_view flag = argv[i];
			if (flag == "--interpret")
				is_interpret_flag = true;
			else if (flag == "--verbose")
				is_verbose_flag = true;
			else {
				std::cerr << "unknown flag" << std::endl;
				print_usage();
				return 1;
			}
		}

		return run_sn_file(file_path, is_interpret_flag, is_verbose_flag);
	}
	else {
		std::cerr << "unknown command" << std::endl;
		print_usage();
		return 1;
	}

}