
void PrintMessageCollector::print_called(const std::string& s) {
	m_messages.push_back(s);
	if (m_print_to_console)
		std::cout << m_messages.back() << std::endl;
}

const std::vector<std::string> PrintMessageCollector::get_messages() const {
	return m_messages;
}

void PrintMessageCollector::set_print_to_console(bool enabled) {
	m_print_to_console = enabled;
}

void PrintMessageCollector::clear() {
	m_messages.clear();
}