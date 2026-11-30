
struct IRDataTypeTraits {
	int size;
	static bool can_implicitly_convert(const TypeRef& from, const TypeRef& to);
	static bool can_implicitly_convert_pointers(const TypeRef& from, const TypeRef& to);
	static bool can_implicitly_convert_basic_types(IRBasicType from, IRBasicType to);
	static bool can_explicitly_convert(const IROperand& op, const TypeRef& to);
	static bool can_implicitly_convert_argument(const IROperand& argument, const TypeRef& to);
	static bool can_implicitly_convert_array_to_pointer(const TypeRef& from,const TypeRef& to);
	static bool is_floating_point(IRBasicType type);
	static bool is_integer(IRBasicType type);
	static bool is_boolean(IRBasicType type);
	static bool is_unsigned(IRBasicType type);
	static bool is_signed_integer(IRBasicType type);

	static std::string get_name(const IRBasicType type);
};

extern std::array<const IRDataTypeTraits,(size_t)IRBasicType::NUMBER_OF_TYPES> ir_data_type_traits;