
class ParserHelper {
public:

	CharLiteralNode* parse_char_literal(std::string text) {
		if (text.size() >= 2 && text.front() == '\'' && text.back() == '\'' ) {
			text.erase(0, 1);
			text.pop_back();
		}

		char c;
		if (text[0] == '\\') {
			switch (text[1]) {
			case 'n':  c = '\n'; break;
			case '"':  c = '"';  break;
			case '\\': c = '\\'; break;
			case '0':  c = '\0'; break;
			case 't':  c = '\t'; break;
			case 'r':  c = '\r'; break;
			default:   c = text[1]; break;
			}
		}
		else 
			c = text[0];

		return new CharLiteralNode{ c };
	}

	StringLiteralNode* parse_string_literal(std::string text) {
		if (text.size() >= 2 && text.front() == '"' && text.back() == '"') {
			text.erase(0,1);
			text.pop_back();
		}

		std::string processed_string;
		processed_string.reserve(text.size());

		for (size_t i = 0; i < text.size(); ++i) {
			if (text[i] == '\\' && i + 1 < text.size()) {
				++i;
				switch (text[i]) {
				case 'n':  processed_string += '\n'; break;
				case '"':  processed_string += '"';  break;
				case '\\': processed_string += '\\'; break;
				case '0':  processed_string += '\0'; break;
				case 't':  processed_string += '\t'; break;
				case 'r':  processed_string += '\r'; break;
				default:   processed_string += text[i]; break;
				}
			}
			else {
				processed_string += text[i];
			}
		}

		return new StringLiteralNode{ processed_string};
	}



	ConstantNode* parse_integer_literal(const std::string& str) {
		std::string cleaned_str;

		bool is_unsigned = false;
		bool is_long = false;

		for (char c : str) {
			if (c != '_')
				cleaned_str += c;
		}

		unsigned long long converted_value;
		std::string prefix = cleaned_str.substr(0, 2);
		size_t cleaned_str_size = cleaned_str.size();

		if (cleaned_str_size > 1)
		{
			char last_letter = cleaned_str[cleaned_str_size - 1];
			char next_to_last = cleaned_str[cleaned_str_size - 2];
			if (last_letter == 'u' || last_letter == 'U')
				is_unsigned = true;
			else if (last_letter == 'l' || last_letter == 'L')
				is_long = true;

			if (next_to_last == 'u' || next_to_last == 'U') {
				if (is_unsigned == true) {
					throw std::runtime_error("duplicate unsigned suffix in integer literal");
				}
				is_unsigned = true;
			}
			else if (next_to_last == 'l' || next_to_last == 'L') {
				if (is_long == true) {
					throw std::runtime_error("duplicate long suffix in integer literal");
				}
				is_long = true;
			}

		}

		try {
			if (prefix == "0b")
				converted_value = std::stoull(cleaned_str.substr(2), nullptr, 2);
			else if (prefix == "0o")
				converted_value = std::stoull(cleaned_str.substr(2), nullptr, 8);
			else if (prefix == "0x")
				converted_value = std::stoull(cleaned_str.substr(2), nullptr, 16);
			else
				converted_value = std::stoull(cleaned_str, nullptr, 10);
		}
		catch (const std::out_of_range&) {
			throw std::runtime_error("numeric literal out of range");
		}

		ConstantValue cv;
		if (is_long && is_unsigned)
			cv = ConstantValue{converted_value};
		else if (is_long) {
			if (converted_value <= std::numeric_limits<int64_t>::max()) {
				int64_t casted_value = static_cast<int64_t>(converted_value);
				cv = ConstantValue{ casted_value };
			}
			else if (converted_value <= std::numeric_limits<uint64_t>::max()) {
				uint64_t casted_value = static_cast<uint64_t>(converted_value);
				cv = ConstantValue{ casted_value };
			}
		}
		else if (is_unsigned) {
			if (converted_value <= std::numeric_limits<uint32_t>::max()) {
				uint32_t casted_value = static_cast<uint32_t>(converted_value);
				cv = ConstantValue{ casted_value };
			}
			else if (converted_value <= std::numeric_limits<uint64_t>::max()) {
				uint64_t casted_value = static_cast<uint64_t>(converted_value);
				cv = ConstantValue{ casted_value };
			}
		}
		else {
			if (converted_value <= std::numeric_limits<int32_t>::max()) {
				int32_t casted_value = static_cast<int32_t>(converted_value);
				cv = ConstantValue{ casted_value };
			}
			else if (converted_value <= std::numeric_limits<uint32_t>::max()) {
				uint32_t casted_value = static_cast<uint32_t>(converted_value);
				cv = ConstantValue{ casted_value };
			}
			else if (converted_value <= std::numeric_limits<int64_t>::max()) {
				int64_t casted_value = static_cast<int64_t>(converted_value);
				cv = ConstantValue{ casted_value };
			}
			else if (converted_value <= std::numeric_limits<uint64_t>::max()) {
				uint64_t casted_value = static_cast<uint64_t>(converted_value);
				cv = ConstantValue{ casted_value };
			}
		}

		return new ConstantNode{ cv };
	}
};
