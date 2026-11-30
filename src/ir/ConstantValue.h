
class ConstantValue {
private:
	std::optional<IRBasicType> m_data_type;
	std::variant<char,uint8_t, uint16_t, uint32_t, uint64_t, int8_t, int16_t, int32_t, int64_t, float, double,bool,StringRef> m_value;
	uint64_t m_data;
public:
	ConstantValue();
	ConstantValue(IRBasicType type, const void* address);
	ConstantValue(char v);
	ConstantValue(uint8_t v);
	ConstantValue(uint16_t v);
	ConstantValue(uint32_t v);
	ConstantValue(uint64_t v);
	ConstantValue(int8_t v);
	ConstantValue(int16_t v);
	ConstantValue(int32_t v);
	ConstantValue(int64_t v);
	ConstantValue(float v);
	ConstantValue(double v);
	ConstantValue(bool v);
	ConstantValue(StringRef v);

	template <class T>
	static ConstantValue from_optional(const std::optional<T> &v) 
	{
		if (v.has_value())
			return ConstantValue(v.value());
		else
			throw std::runtime_error("can't convert from empty optional");
	}

	template <class To>
	std::optional<To> safe_convert_value_to() const {
		if (!is_empty())
			throw std::runtime_error("no type has been set");

		switch (m_data_type.value())
		{
		case IRBasicType::CHAR:
			return { safe_numeric_cast<To>(get_value<char>()) };
		case IRBasicType::INT8:
			return { safe_numeric_cast<To>(get_value<int8_t>()) };
		case IRBasicType::INT16:
			return { safe_numeric_cast<To>(get_value<int16_t>()) };
		case IRBasicType::INT32: {
			int32_t value = get_value<int32_t>();
			return { safe_numeric_cast<To>(value) };
		}
		case IRBasicType::INT64:
			return { safe_numeric_cast<To>(get_value<int64_t>()) };
		case IRBasicType::UINT8:
			return { safe_numeric_cast<To>(get_value<uint8_t>()) };
		case IRBasicType::UINT16:
			return { safe_numeric_cast<To>(get_value<uint16_t>()) };
		case IRBasicType::UINT32:
			return { safe_numeric_cast<To>(get_value<uint32_t>()) };
		case IRBasicType::UINT64:
			return { safe_numeric_cast<To>(get_value<uint64_t>()) };
		case IRBasicType::FLOAT:
			return { safe_numeric_cast<To>(get_value<float>()) };
		case IRBasicType::DOUBLE:
			return { safe_numeric_cast<To>(get_value<double>()) };
		case IRBasicType::BOOL:
			return { safe_numeric_cast<To>(get_value<bool>()) };
		case IRBasicType::VOID: {
			break;
		}
		default:
			break;
		}
		return std::nullopt;
	}

	template <class To>
	std::optional<To> unsafe_convert_value_to() const {
		if (!is_empty())
			throw std::runtime_error("no type has been set");

		switch (m_data_type.value())
		{
		case IRBasicType::CHAR:
			return { static_cast<To>(get_value<char>()) };
		case IRBasicType::INT8:
			return { static_cast<To>(get_value<int8_t>()) };
		case IRBasicType::INT16:
			return { static_cast<To>(get_value<int16_t>()) };
		case IRBasicType::INT32: {
			int32_t value = get_value<int32_t>();
			return { static_cast<To>(value) };
		}
		case IRBasicType::INT64:
			return { static_cast<To>(get_value<int64_t>()) };
		case IRBasicType::UINT8:
			return { static_cast<To>(get_value<uint8_t>()) };
		case IRBasicType::UINT16:
			return { static_cast<To>(get_value<uint16_t>()) };
		case IRBasicType::UINT32:
			return { static_cast<To>(get_value<uint32_t>()) };
		case IRBasicType::UINT64:
			return { static_cast<To>(get_value<uint64_t>()) };
		case IRBasicType::FLOAT:
			return { static_cast<To>(get_value<float>()) };
		case IRBasicType::DOUBLE:
			return { static_cast<To>(get_value<double>()) };
		case IRBasicType::BOOL:
			return { static_cast<To>(get_value<bool>()) };
		case IRBasicType::VOID: {
			break;
		}
		default:
			break;
		}

		return std::nullopt;
	}

	template <class T>
	T get_value() const {
		if(std::holds_alternative<T>(m_value))
			return std::get<T>(m_value);
		else {
			std::string msg = std::string("can't get value of type: ") + typeid(T).name();
			throw std::runtime_error(msg);
		}
	}

	bool is_empty() const;
	IRBasicType get_basic_type() const;
	ConstantValue safe_convert(IRBasicType convert_to) const;
	ConstantValue unsafe_convert(IRBasicType convert_to) const;
	std::string to_string() const;
	uint8_t* get_address();
};

std::ostream& operator<<(std::ostream& o, const ConstantValue& val) {
	o << val.to_string();
	return o;
}