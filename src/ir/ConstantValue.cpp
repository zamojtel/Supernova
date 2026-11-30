

ConstantValue::ConstantValue() {}

ConstantValue::ConstantValue(IRBasicType type, const void* address) : m_data_type{ type } {
    switch (type)
    {
    case IRBasicType::CHAR: {
        char value = *reinterpret_cast<const char*>(address);
        m_value = value;
        *reinterpret_cast<char*>(&m_data) = value;
        break;
    }
    case IRBasicType::INT8: {
        int8_t value = *reinterpret_cast<const int8_t*>(address);
        m_value = value;
        *reinterpret_cast<int8_t*>(&m_data) = value;
        break;
    }
    case IRBasicType::INT16: {
        int16_t value = *reinterpret_cast<const int16_t*>(address);
        m_value = value;
        *reinterpret_cast<int16_t*>(&m_data) = value;
        break;
    }
    case IRBasicType::INT32:
    {
        int32_t value = *reinterpret_cast<const int32_t*>(address);
        m_value = value;
        *reinterpret_cast<int32_t*>(&m_data) = value;
        break;
    }
    case IRBasicType::INT64:
    {
        int64_t value = *reinterpret_cast<const int64_t*>(address);
        m_value = value;
        *reinterpret_cast<int64_t*>(&m_data) = value;
        break;
    }
    case IRBasicType::UINT8:
    {
        uint8_t value = *reinterpret_cast<const uint8_t*>(address);
        m_value = value;
        *reinterpret_cast<uint8_t*>(&m_data) = value;
        break;
    }
    case IRBasicType::UINT16:
    {
        uint16_t value = *reinterpret_cast<const uint16_t*>(address);
        m_value = value;
        *reinterpret_cast<uint16_t*>(&m_data) = value;
        break;
    }
    case IRBasicType::UINT32:
    {
        uint32_t value = *reinterpret_cast<const uint32_t*>(address);
        m_value = value;
        *reinterpret_cast<uint32_t*>(&m_data) = value;
        break;
    }
    case IRBasicType::UINT64:
    {
        uint64_t value = *reinterpret_cast<const uint64_t*>(address);
        m_value = value;
        *reinterpret_cast<uint64_t*>(&m_data) = value;
        break;
    }
    case IRBasicType::FLOAT:
    {
        float value = *reinterpret_cast<const float*>(address);
        m_value = value;
        *reinterpret_cast<float*>(&m_data) = value;
        break;
    }
    case IRBasicType::DOUBLE:
    {
        double value = *reinterpret_cast<const double*>(address);
        m_value = value;
        *reinterpret_cast<double*>(&m_data) = value;
        break;
    }
    case IRBasicType::STRING: {
        const uint8_t* ptr;
        memcpy(&ptr, address, sizeof(ptr));

        m_value = StringRef{ ptr };
        m_data = 0;
        memcpy(&m_data, &ptr, sizeof(ptr));
        break;
    }
    case IRBasicType::BOOL:
    {
        bool value = *reinterpret_cast<const bool*>(address);
        m_value = value;
        *reinterpret_cast<bool*>(&m_data) = value;
        break;
    }
    case IRBasicType::VOID:
        break;
    case IRBasicType::NUMBER_OF_TYPES:
        break;
    default:
        throw std::runtime_error("type is not allowed");
        break;
    }
}

ConstantValue::ConstantValue(char v) :m_data_type{ IRBasicType::CHAR }, m_value{ v } { *reinterpret_cast<char*>(&m_data) = v; }
ConstantValue::ConstantValue(uint8_t v) :m_data_type{ IRBasicType::UINT8 }, m_value{ v } { *reinterpret_cast<uint8_t*>(&m_data) = v; }
ConstantValue::ConstantValue(uint16_t v) :m_data_type{ IRBasicType::UINT16 }, m_value{ v } { *reinterpret_cast<uint16_t*>(&m_data) = v; }
ConstantValue::ConstantValue(uint32_t v) :m_data_type{ IRBasicType::UINT32 }, m_value{ v } { *reinterpret_cast<uint32_t*>(&m_data) = v; }
ConstantValue::ConstantValue(uint64_t v) :m_data_type{ IRBasicType::UINT64 }, m_value{ v } { *reinterpret_cast<uint64_t*>(&m_data) = v; }
ConstantValue::ConstantValue(int8_t v) :m_data_type{ IRBasicType::INT8 }, m_value{ v } { *reinterpret_cast<int8_t*>(&m_data) = v; }
ConstantValue::ConstantValue(int16_t v) :m_data_type{ IRBasicType::INT16 }, m_value{ v } { *reinterpret_cast<int16_t*>(&m_data) = v; }
ConstantValue::ConstantValue(int32_t v) :m_data_type{ IRBasicType::INT32 }, m_value{ v } { *reinterpret_cast<int32_t*>(&m_data) = v; }
ConstantValue::ConstantValue(int64_t v) :m_data_type{ IRBasicType::INT64 }, m_value{ v } { *reinterpret_cast<int64_t*>(&m_data) = v; }
ConstantValue::ConstantValue(float v) :m_data_type{ IRBasicType::FLOAT }, m_value{ v } { *reinterpret_cast<float*>(&m_data) = v; }
ConstantValue::ConstantValue(double v) :m_data_type{ IRBasicType::DOUBLE }, m_value{ v } { *reinterpret_cast<double*>(&m_data) = v; }
ConstantValue::ConstantValue(bool v) :m_data_type{ IRBasicType::BOOL }, m_value{ v } { *reinterpret_cast<bool*>(&m_data) = v; }
ConstantValue::ConstantValue(StringRef v) : m_data_type{ IRBasicType::STRING }, m_value{ v }, m_data{ 0 } {
    const uint8_t* ptr = v.get_pointer_address();
    memcpy(&m_data, ptr, sizeof(ptr));
}

template <class To, class From>
std::optional<To> safe_numeric_cast(From value) {
    static_assert(std::is_arithmetic_v<From>, "From must be arithmetic");
    static_assert(std::is_arithmetic_v<To>, "To must be arithmetic");

    // bool -> bool
    if constexpr (std::is_same_v<From, bool> && std::is_same_v<To, bool>)
        return value;
    // bool -> numeric
    else if constexpr (std::is_same_v<From, bool>)
        return static_cast<To>(value ? 1 : 0);
    // numeric -> bool
    else if constexpr (std::is_same_v<To, bool>) {
        if constexpr (std::is_floating_point_v<From>) {
            if (!std::isfinite(value))
                return std::nullopt;
        }

        if (value != 0 && value != 1)
            return std::nullopt;

        return static_cast<bool>(value);
    }
    // integral -> integral
    else if constexpr (std::is_integral_v<From> && std::is_integral_v<To>) {
        if constexpr (std::is_signed_v<From> == std::is_signed_v<To>) {
            if constexpr (sizeof(From) > sizeof(To)) {
                const From min_value = static_cast<From>(std::numeric_limits<To>::min());
                const From max_value = static_cast<From>(std::numeric_limits<To>::max());

                if (value < min_value || value > max_value)
                    return std::nullopt;
            }
        }
        // signed -> unsigned
        else if constexpr (std::is_signed_v<From> && !std::is_signed_v<To>) {
            if (value < 0) 
                return std::nullopt;

            if constexpr (sizeof(From) > sizeof(To)) {
                using UFrom = std::make_unsigned_t<From>;

                if (static_cast<UFrom>(value) >
                    static_cast<UFrom>(std::numeric_limits<To>::max())) {
                    return std::nullopt;
                }
            }
        }
        // unsigned -> signed
        else {
            if constexpr (sizeof(From) >= sizeof(To)) {
                if (value > static_cast<From>(std::numeric_limits<To>::max()))
                    return std::nullopt;
            }
        }

        return static_cast<To>(value);
    }
    else if constexpr (std::is_floating_point_v<From> && std::is_integral_v<To>) {

        if (!std::isfinite(value))
            return std::nullopt;

        const long double v = static_cast<long double>(value);
        if constexpr (sizeof(To) == 8) {
            if constexpr (std::is_signed_v<To>) {
                const long double limit = std::ldexp(1.0L, std::numeric_limits<To>::digits);

                if (v < -limit || v >= limit)
                    return std::nullopt;
            }
            else {
                const long double limit = std::ldexp(1.0L, std::numeric_limits<To>::digits);
                if (v < 0.0L || v >= limit)
                    return std::nullopt;
            }
        }
        else {
            if (v < static_cast<long double>(
                std::numeric_limits<To>::min()) ||
                v > static_cast<long double>(
                    std::numeric_limits<To>::max())) {
                return std::nullopt;
            }
        }

        if (std::trunc(v) != v)
            return std::nullopt;

        return static_cast<To>(value);
    }
    else if constexpr (std::is_integral_v<From> &&
        std::is_floating_point_v<To>) {
        const long double v = static_cast<long double>(value);
        const long double max_value = static_cast<long double>(std::numeric_limits<To>::max());

        if (v > max_value || v < -max_value)
            return std::nullopt;

        return static_cast<To>(value);
    }
    // floating point -> floating point
    else {
        if (!std::isfinite(value))
            return std::nullopt;

        const long double v = static_cast<long double>(value);
        const long double max_value =
            static_cast<long double>(std::numeric_limits<To>::max());

        if (v > max_value || v < -max_value)
            return std::nullopt;

        return static_cast<To>(value);
    }
}

ConstantValue ConstantValue::unsafe_convert(IRBasicType convert_to) const {
    IRBasicType to = convert_to;

    switch (to)
    {
    case IRBasicType::INT8:
        return from_optional<int8_t>(unsafe_convert_value_to<int8_t>());
    case IRBasicType::INT16:
        return from_optional<int16_t>(unsafe_convert_value_to<int16_t>());
    case IRBasicType::INT32:
        return from_optional<int32_t>(unsafe_convert_value_to<int32_t>());
    case IRBasicType::INT64:
        return from_optional<int64_t>(unsafe_convert_value_to<int64_t>());
    case IRBasicType::UINT8:
        return from_optional<uint8_t>(unsafe_convert_value_to<uint8_t>());
    case IRBasicType::UINT16:
        return from_optional<uint16_t>(unsafe_convert_value_to<uint16_t>());
    case IRBasicType::UINT32:
        return from_optional<uint32_t>(unsafe_convert_value_to<uint32_t>());
    case IRBasicType::UINT64:
        return from_optional<uint64_t>(unsafe_convert_value_to<uint64_t>());
    case IRBasicType::FLOAT:
        return from_optional<float>(unsafe_convert_value_to<float>());
    case IRBasicType::DOUBLE:
        return from_optional<double>(unsafe_convert_value_to<double>());
    case IRBasicType::BOOL:
        return from_optional<bool>(unsafe_convert_value_to<bool>());
    case IRBasicType::VOID:
    default:
        throw std::runtime_error("can't convert value of this type");
        break;
    }
}

ConstantValue ConstantValue::safe_convert(IRBasicType convert_to) const {
    IRBasicType to = convert_to;

    switch (to)
    {
    case IRBasicType::INT8:
        return from_optional<int8_t>(safe_convert_value_to<int8_t>());
    case IRBasicType::INT16:
        return from_optional<int16_t>(safe_convert_value_to<int16_t>());
    case IRBasicType::INT32:
        return from_optional<int32_t>(safe_convert_value_to<int32_t>());
    case IRBasicType::INT64:
        return from_optional<int64_t>(safe_convert_value_to<int64_t>());
    case IRBasicType::UINT8:
        return from_optional<uint8_t>(safe_convert_value_to<uint8_t>());
    case IRBasicType::UINT16:
        return from_optional<uint16_t>(safe_convert_value_to<uint16_t>());
    case IRBasicType::UINT32:
        return from_optional<uint32_t>(safe_convert_value_to<uint32_t>());
    case IRBasicType::UINT64:
        return from_optional<uint64_t>(safe_convert_value_to<uint64_t>());
    case IRBasicType::FLOAT:
        return from_optional<float>(safe_convert_value_to<float>());
    case IRBasicType::DOUBLE:
        return from_optional<double>(safe_convert_value_to<double>());
    case IRBasicType::BOOL:
        return from_optional<bool>(safe_convert_value_to<bool>());
    case IRBasicType::VOID:
    default:
        throw std::runtime_error("can't convert value of this type");
        break;
    }
}

std::string ConstantValue::to_string() const {
    if (!m_data_type.has_value())
        return "No value has been set";

    std::string msg;
    switch (get_basic_type())
    {
    case IRBasicType::BOOL: {
        msg = std::format("{}", std::to_string(get_value<bool>()));
        return msg;
    }
    case IRBasicType::DOUBLE: {

        double value = get_value<double>();
        if (std::floor(value) == value)
            return std::format("{:.0f}", value);

        msg = std::format("{}", value);
        return msg;
    }
    case IRBasicType::FLOAT: {
        float value = get_value<float>();
        if (std::floor(value) == value)
            return std::format("{:.0f}", value);

        msg = std::format("{}", value);
        return msg;
    }
    case IRBasicType::CHAR:
        return std::string(1, get_value<char>());
    case IRBasicType::INT8:
        return std::to_string(get_value<int8_t>());
    case IRBasicType::INT16:
        return std::to_string(get_value<int16_t>());
    case IRBasicType::INT32:
        return std::to_string(get_value<int32_t>());
    case IRBasicType::INT64:
        return std::to_string(get_value<int64_t>());
    case IRBasicType::UINT8:
        return std::to_string(get_value<uint8_t>());
    case IRBasicType::UINT16:
        return std::to_string(get_value<uint16_t>());
    case IRBasicType::UINT32:
        return std::to_string(get_value<uint32_t>());
    case IRBasicType::UINT64:
        return std::to_string(get_value<uint64_t>());
    case IRBasicType::STRING: {
        const StringRef ref = get_value<StringRef>();
        return std::string(reinterpret_cast<const char *>(ref.get_data()),ref.get_bytes_length());
    }
    default:
        throw std::runtime_error("unknown type can't convert to string");
    }
}
bool ConstantValue::is_empty() const { return m_data_type.has_value(); }
IRBasicType ConstantValue::get_basic_type() const { return m_data_type.value(); }
uint8_t* ConstantValue::get_address() {
    return reinterpret_cast<uint8_t*>(&m_data);
}