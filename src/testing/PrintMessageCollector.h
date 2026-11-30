
class PrintMessageCollector : public PrintListener {
public:
	bool m_print_to_console = false;
	std::vector<std::string> m_messages;
	void print_called(const std::string& s) override;
	const std::vector<std::string> get_messages() const;
	void set_print_to_console(bool enabled);
	void clear();
};