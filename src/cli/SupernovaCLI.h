
class SupernovaCLI {
private:
	static constexpr std::string_view m_usage = R"(
  supernova.exe <file.sn> [--interpret] [--verbose]
  supernova.exe run <file.sn> [--interpret] [--verbose]
  supernova.exe --tests [directory]
  supernova.exe --abi [directory]
  supernova.exe --benchmarks [directory]
  supernova.exe --all [directory]
  supernova.exe --help
	)";
	void print_usage() const;
	int run_sn_file(const fs::path& file_path, bool use_interpreter, bool verbose);
public:
	int run(int argc, char* argv[]);
};