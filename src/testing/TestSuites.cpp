
#define CHECK(expr)																				\
	do {																						\
		if (!(expr)){																			\
			throw std::runtime_error(															\
			std::string("Check failed: ") + #expr + " (line " + std::to_string(__LINE__) + ")"	\
			);																					\
		}																						\
	} while (0)

void TestSuites::run_language_tests(const fs::path& tests_path) {

	if (!fs::is_directory(tests_path)) {
		std::cout << "test directory not found: " << fs::absolute(tests_path) << '\n';
		throw std::runtime_error("running language tests failed");
	}

	const std::string test_folder = tests_path.string();
	const std::string expected_outputs_folder = test_folder;

	std::vector<std::string> test_names{
		"member_1",
		"member_access_1",
		"implicit_type_widening",
		"useless_statements_1",
		"implicit_unsigned_widening",
		"implicit_assignment_widening",
		"implicit_float_to_double",
		"implicit_reference_widening",
		"add_function_call",
		"many_blocks",
		"inline_expanding_1",
		"inline_function_1",
		"inline_recursive_call_1",
		"inline_reference_1",
		"inline_one_return_1",
		"inline_function_2",
		"recursion_limit_1",
		"unreachable_blk_1",
		"bitwise_operations_1",
		"constant_replacement_1",
		"post_incrementation_1",
		"post_incrementation_2",
		"pre_incrementation_1",
		"constant_conversion_1",
		"modulo_division",
		"return_promotion_1",
		"promotion_core_logic_1",
		"return_pointer_1",
		"character_1",
		"pointer_const_to_non_const_1",
		"left_bitwise_shift_1",
		"left_bitwise_shift_with_cast_1",
		"right_bitwise_shift_1",
		"logical_vs_arithmetical_shift_1",
		"overload_4",
		"overloading_1",
		"overloading_2",
		"overloading_3",
		"overloading_single_argument_1",
		"overloading_single_argument_2",
		"overloading_multiple_arguments_1",
		"overloading_multiple_arguments_2",
		"string_1",
		"string_2",
		"string_5",
		"string_6",
		"string_7",
		"string_8",
		"string_10",
		"string_11",
		"address_of_3",
		"print_char_1",
		"array_to_pointer_1",
		"array_to_pointer_2",
		"array_3",
		"memcpy_1",
		"malloc_1",
		"member_point_1",
		"print_array_2",
		"member_access_jit_1",
		"struct_return_1",
		"struct_return_2",
		"struct_return_3",
		"table_return_1",
		"simple_cast_1",
		"array_cast_1",
		"array_cast_2",
		"table_return_2",
		// -------- works --------------
		//"domination_frontiers_1"
		// -------- broadcasting tests--------------
		"array_operation_1",
		"select_7",
		"select_8",
		"bool_value_1",
		"bool_value_2",
		"broadcasting_1",
		"broadcasting_2",
		"broadcasting_3",
		"broadcasting_4", // shorter vector than 7
		"broadcasting_5", // shorter vector than 9
		// ----------- select tests ------------------
		"basic_select_1",
		"basic_select_1_v2",
		"basic_select_1_v3",
		"basic_select_1_v4",
		"basic_select_4",
		"basic_select_5",
		"basic_select_2",
		"intermediate_select_1",
		"intermediate_select_2",
		"advanced_select_1",
		"reference_1",
		"reference_2",
		"reference_3",
		"reference_5",
		"initialization_list_1",
		"initialization_list_2",
		"initialization_list_3",
		"initialization_list_4",
		"initialization_list_5",
		"initialization_list_6",
		"initialization_list_7",
		"domination_frontiers_1",
		"domination_frontiers_2",
		"domination_frontiers_3",
		"domination_frontiers_4",
		"domination_frontiers_simple_test_1"
	};

	std::vector<std::string> test_errors{
		"implicit_error_1",
		"implicit_cast_not_allowed_error_1",
		"implicit_narrowing_error",
		"implicit_signed_to_unsigned_error",
		"implicit_double_to_float_error",
		"implicit_assignment_error",
		"no_return_1",
		"return_promotion_error",
		"pointer_const_to_non_const_2",
		"pointer_const_to_non_const_3",
		"invalid_conversion_1",
		"left_bitwise_shift_cast_error_1",
		"right_bitwise_shift_cast_error_1",
		"overloading_single_argument_error_1",
		"overloading_ambiguous_1",
		"overloading_no_match_1",
		"overloading_single_argument_error_2",
		"string_3",
		"string_4",
		"string_9",
		"pointer_to_reference_error_1",
		"table_of_references_error_1",
		"reference_4"
	};


	std::cout << "Interpreter Tests: " << std::endl;
	Tester interpreter_tester(
		test_folder,
		expected_outputs_folder,
		TestMode::INTERPRETER_OUTPUT
	);

	std::cout << "JIT Tests: " << std::endl;
	Tester jit_tester(
		test_folder,
		expected_outputs_folder,
		TestMode::JIT_OUTPUT
	);

	interpreter_tester.run_all_tests(test_names, test_errors);
	jit_tester.run_all_tests(test_names, {});

}

void TestSuites::run_supernova_jit_tests(const fs::path& tests_path) {
	std::string source_code = Tester::read_entire_file(tests_path);
	SupernovaCompiler supernova{};
	supernova.compile(source_code);

	auto dtm = supernova.m_ir_program.get_dtm_manager();
	using function = int (*)(int);
	std::vector<TypeRef> parameters{ dtm->get_int() };
	auto compiled_function = supernova.get_function<function>("func_4", parameters);
	if (compiled_function)
		std::cout << "SupernovaCompiler: " << compiled_function(2) << std::endl;

	std::cout << compiled_function(2) << std::endl;
	CHECK(compiled_function(2) == 1);

	struct A {
		int m_a;
		int m_b;
	};

	A a;
	a.m_a = 10;
	a.m_b = 20;
	uint8_t* p = (uint8_t*)&a;
	uint8_t* member_b = (uint8_t*)&a.m_b;
	int diff = member_b - p;
	std::cout << "Address diff: " << diff << std::endl;

	using function_2 = int (*)(A);
	auto structure_type = dtm->get_struct("A");
	size_t size = structure_type.get_size();
	std::vector<TypeRef> parameters_2{ structure_type };
	auto compiled_function_2 = supernova.get_function<function_2>("func_1", parameters_2);
	if (compiled_function_2) {
		std::cout << "SupernovaCompiler: " << compiled_function_2(a) << std::endl;
	}
	CHECK(compiled_function_2(a) == 10);

	struct B {
		int m_t[10];
	};
	B b;
	b.m_t[0] = 1;
	b.m_t[1] = 1;
	b.m_t[2] = 1;
	b.m_t[3] = 1;
	b.m_t[4] = 1;
	b.m_t[5] = 1;
	b.m_t[6] = 1;
	b.m_t[7] = 1;
	b.m_t[8] = 1;
	b.m_t[9] = 10;

	int a_v = 10;
	int b_v = 20;
	int c_v = 30;
	using function_4 = int (*)(int, int, int);
	std::vector<TypeRef> parameters4{ dtm->get_int(),dtm->get_int(),dtm->get_int() };
	auto compiled_function_5 = supernova.get_function<function_4>("function_three_arguments", parameters4);
	if (compiled_function_5) {
		std::cout << "SupernovaCompiler: " << compiled_function_5(a_v, b_v, c_v) << std::endl;
	}
	CHECK(compiled_function_5(a_v, b_v, c_v) == 30);

	int x = 1;
	using function_6 = void (*)(int&);
	std::vector<TypeRef> parameters6{ dtm->add_reference(dtm->get_int()) };
	auto compiled_function_6 = supernova.get_function<function_6>("reference1_test", parameters6);

	if (compiled_function_6)
		compiled_function_6(x);

	CHECK(x == 4);

	A item;
	using function_7 = void (*)(A&);
	const TypeRef struct_A = dtm->add_reference(dtm->get_struct("A"));
	std::vector<TypeRef> parameters7{ struct_A };
	auto compiled_function_7 = supernova.get_function<function_7>("reference2_test", parameters7);
	if (compiled_function_7)
		compiled_function_7(item);
	CHECK(item.m_a == 10 && item.m_b == 20);

	int val1 = 10;
	int val2 = 20;
	dtm->add_reference(dtm->get_struct("C"));
	using function_8 = void (*)(int&, int&);
	std::vector<TypeRef> parameters8{ dtm->add_reference(dtm->get_int()),dtm->add_reference(dtm->get_int()) };
	auto compiled_function_8 = supernova.get_function<function_8>("reference3_test", parameters8);
	if (compiled_function_8)
		compiled_function_8(val1, val2);
	CHECK(val1 == 20 && val2 == 10);

	struct C {
		int m_tab[3];
	};

	C c;
	c.m_tab[0] = 1;
	c.m_tab[1] = 2;
	c.m_tab[2] = 3;

	using function_9 = void (*)(C&);
	const TypeRef struct_C = dtm->add_reference(dtm->get_struct("C"));
	std::vector<TypeRef> parameters9{ struct_C };
	auto compiled_function_9 = supernova.get_function<function_9>("reference4_test", parameters9);
	if (compiled_function_9)
		compiled_function_9(c);
	CHECK(c.m_tab[1] == 10);

	int test_value = 0;
	using function_10 = void (*)(int&);
	std::vector<TypeRef> parameters10{ dtm->add_reference(dtm->get_int()) };
	auto compiled_function_10 = supernova.get_function<function_10>("reference5_test", parameters10);
	if (compiled_function_10)
		compiled_function_10(test_value);
	CHECK(test_value == 5);

	A test6_item_a;
	C test6_item_c;
	const TypeRef test_struct_a = dtm->get_struct("A");
	const TypeRef test_struct_c = dtm->get_struct("C");
	using function_11 = void (*)(A&, C&);
	std::vector<TypeRef> parameters11{ dtm->add_reference(test_struct_a) ,dtm->add_reference(test_struct_c) };
	auto compiled_function_11 = supernova.get_function<function_11>("reference6_test", parameters11);
	if (compiled_function_11)
		compiled_function_11(test6_item_a, test6_item_c);
	CHECK(test6_item_a.m_a == 33 && test6_item_c.m_tab[2] == 100);

	A test7_item_a;
	test7_item_a.m_a = 10;
	test7_item_a.m_b = 20;
	const TypeRef test7_struct_a = dtm->get_struct("A");
	using function_12 = void (*)(A&);
	std::vector<TypeRef> parameters12{ dtm->add_reference(test7_struct_a) };
	auto compiled_function_12 = supernova.get_function<function_12>("reference7_test", parameters12);
	if (compiled_function_12)
		compiled_function_12(test7_item_a);
	CHECK(test7_item_a.m_a == 20 && test7_item_a.m_b == 10);

	struct D {
		A m_inner;
		int m_element;
	};

	D test8_item_d;
	test8_item_d.m_inner.m_a = 1;
	test8_item_d.m_inner.m_b = 2;
	test8_item_d.m_element = 30;

	const TypeRef test8_struct_d = dtm->get_struct("D");
	using function_13 = void (*)(D&);
	std::vector<TypeRef> parameters13{ dtm->add_reference(test8_struct_d) };
	auto compiled_function_13 = supernova.get_function<function_13>("reference8_test", parameters13);
	if (compiled_function_13)
		compiled_function_13(test8_item_d);
	CHECK(test8_item_d.m_inner.m_a == 10 && test8_item_d.m_inner.m_b == 20);

	C test9_item_c;
	test9_item_c.m_tab[0] = 1;
	test9_item_c.m_tab[1] = 2;
	test9_item_c.m_tab[2] = 3;

	const TypeRef test9_struct_c = dtm->get_struct("C");
	using function_14 = void (*)(C&);
	std::vector<TypeRef> parameters14{ dtm->add_reference(test9_struct_c) };
	auto compiled_function_14 = supernova.get_function<function_14>("reference9_test", parameters14);
	if (compiled_function_14)
		compiled_function_14(test9_item_c);
	CHECK(test9_item_c.m_tab[0] == 11 && test9_item_c.m_tab[1] == 12 && test9_item_c.m_tab[2] == 13);

	int inc = 0;
	using function_15 = void (*)(int&);
	std::vector<TypeRef> parameters15{ dtm->add_reference(dtm->get_int()) };
	auto compiled_function_15 = supernova.get_function<function_15>("reference10_test", parameters15);
	if (compiled_function_15)
		compiled_function_15(inc);
	CHECK(inc == 1);

	int dec = 1;
	using function_16 = void (*)(int&);
	std::vector<TypeRef> parameters16{ dtm->add_reference(dtm->get_int()) };
	auto compiled_function_16 = supernova.get_function<function_16>("reference11_test", parameters16);
	if (compiled_function_16)
		compiled_function_16(dec);
	CHECK(dec == 0);

	int passed_value = 0;
	using function_17 = void (*)(int&);
	std::vector<TypeRef> parameters17{ dtm->add_reference(dtm->get_int()) };
	auto compiled_function_17 = supernova.get_function<function_17>("reference12_test", parameters17);
	if (compiled_function_17)
		compiled_function_17(passed_value);
	CHECK(passed_value == 20);
}

void TestSuites::run_win64_abi_tests(const fs::path& tests_path) {
	struct S1 {
		char a;
	};
	static_assert(sizeof(S1) == 1);

	struct S2 {
		char a;
		char b;
	};
	static_assert(sizeof(S2) == 2);

	struct S3 {
		char a;
		char b;
		char c;
	};
	static_assert(sizeof(S3) == 3);

	struct S4 {
		int a;
	};
	static_assert(sizeof(S4) == 4);

	struct Pad8 {
		char a;
		int b;
	};
	static_assert(sizeof(Pad8) == 8 && alignof(Pad8) == 4);

	struct Point {
		int x;
		int y;
	};
	static_assert(sizeof(Point) == 8 && alignof(Point) == 4);

	struct S12 {
		int a;
		int b;
		int c;
	};
	static_assert(sizeof(S12) == 12);

	struct Vec3 {
		double x;
		double y;
		double z;
	};
	static_assert(sizeof(Vec3) == 24);
	std::string source_code = Tester::read_entire_file(tests_path);
	SupernovaCompiler supernova{};
	supernova.compile(source_code, false);

	auto dtm = supernova.m_ir_program.get_dtm_manager();

	const TypeRef type_s1 = dtm->get_struct("S1");
	const TypeRef type_s2 = dtm->get_struct("S2");
	const TypeRef type_s3 = dtm->get_struct("S3");
	const TypeRef type_s4 = dtm->get_struct("S4");
	const TypeRef type_pad8 = dtm->get_struct("Pad8");
	const TypeRef type_point = dtm->get_struct("Point");
	const TypeRef type_s12 = dtm->get_struct("S12");
	const TypeRef type_vec3 = dtm->get_struct("Vec3");

	const TypeRef ref_point = dtm->add_reference(type_point);
	const TypeRef ref_vec3 = dtm->add_reference(type_vec3);

	using FnTestS1 = S1(*)(S1);
	std::vector<TypeRef> params_s1{ type_s1 };
	auto test_s1 = supernova.get_function<FnTestS1>("test_s1", params_s1);
	CHECK(test_s1 != nullptr);
	CHECK(test_s1(S1{ 'a' }).a == 'z');
	CHECK(test_s1(S1{ 'x' }).a == 'e');

	using FnTestS2 = S2(*)(S2);
	std::vector<TypeRef> params_s2{ type_s2 };
	auto test_s2 = supernova.get_function<FnTestS2>("test_s2", params_s2);
	CHECK(test_s2 != nullptr);
	S2 s2_out = test_s2(S2{ 'L', 'R' });
	CHECK(s2_out.a == 'R' && s2_out.b == 'L');

	using FnTestS3 = S3(*)(S3);
	std::vector<TypeRef> params_s3{ type_s3 };
	auto test_s3 = supernova.get_function<FnTestS3>("test_s3", params_s3);
	CHECK(test_s3 != nullptr);
	S3 s3_in{ 'A', 'B', 'C' };
	S3 s3_out = test_s3(s3_in);
	CHECK(s3_out.a == 'B' && s3_out.b == 'C' && s3_out.c == 'A');
	CHECK(s3_in.a == 'A' && s3_in.b == 'B' && s3_in.c == 'C');

	using FnTestS4 = S4(*)(S4);
	std::vector<TypeRef> params_s4{ type_s4 };
	auto test_s4 = supernova.get_function<FnTestS4>("test_s4", params_s4);
	CHECK(test_s4 != nullptr);
	CHECK(test_s4(S4{ 21 }).a == 43);

	using FnTestPad8 = Pad8(*)(Pad8);
	std::vector<TypeRef> params_pad8{ type_pad8 };
	auto test_pad8 = supernova.get_function<FnTestPad8>("test_pad8", params_pad8);
	CHECK(test_pad8 != nullptr);
	Pad8 pad_out1 = test_pad8(Pad8{ 'k', 42 });
	CHECK(pad_out1.a == 'm' && pad_out1.b == 142);
	Pad8 pad_out2 = test_pad8(Pad8{ 'q', -10 });
	CHECK(pad_out2.a == 'e' && pad_out2.b == 90);

	using FnAddPoint = Point(*)(Point, Point);
	std::vector<TypeRef> params_add_point{ type_point, type_point };
	auto add_point = supernova.get_function<FnAddPoint>("add_point", params_add_point);
	CHECK(add_point != nullptr);
	Point pt_sum = add_point(Point{ 10, -3 }, Point{ 25, 13 });
	CHECK(pt_sum.x == 35 && pt_sum.y == 10);

	using FnMutateS12 = S12(*)(S12);
	std::vector<TypeRef> params_s12{ type_s12 };
	auto mutate_s12 = supernova.get_function<FnMutateS12>("mutate_s12", params_s12);
	CHECK(mutate_s12 != nullptr);
	S12 s12_orig{ 7, 10, 20 };
	S12 s12_out = mutate_s12(s12_orig);
	CHECK(s12_out.a == 999 && s12_out.b == 20 && s12_out.c == 40);
	CHECK(s12_orig.a == 7 && s12_orig.b == 10 && s12_orig.c == 20);

	using FnAddVec3 = Vec3(*)(Vec3, Vec3);
	std::vector<TypeRef> params_vec3_pair{ type_vec3, type_vec3 };
	auto add_vec3 = supernova.get_function<FnAddVec3>("add_vec3", params_vec3_pair);
	CHECK(add_vec3 != nullptr);
	Vec3 v1{ 1.5, 2.5, 3.5 };
	Vec3 v2{ 10.25, 20.5, 30.75 };
	Vec3 v_sum = add_vec3(v1, v2);
	CHECK(v_sum.x == 11.75 && v_sum.y == 23.0 && v_sum.z == 34.25);

	using FnChainVec3 = Vec3(*)(Vec3, Vec3);
	auto chain_vec3 = supernova.get_function<FnChainVec3>("chain_vec3", params_vec3_pair);
	CHECK(chain_vec3 != nullptr);
	Vec3 v_chain = chain_vec3(v1, v2);
	CHECK(v_chain.x == 12.75 && v_chain.y == 23.0 && v_chain.z == 34.25);
	CHECK(v1.x == 1.5 && v2.x == 10.25);

	using FnCopyPointRef = Point(*)(Point&);
	std::vector<TypeRef> params_ref_point{ ref_point };
	auto copy_point_ref = supernova.get_function<FnCopyPointRef>("copy_point_ref", params_ref_point);
	CHECK(copy_point_ref != nullptr);
	Point p_ref_in{ 7, -11 };
	Point p_copied = copy_point_ref(p_ref_in);
	CHECK(p_copied.x == 7 && p_copied.y == -11);

	using FnDoublePointRef = Point(*)(Point&);
	auto double_point_ref = supernova.get_function<FnDoublePointRef>("double_point_ref", params_ref_point);
	CHECK(double_point_ref != nullptr);
	Point p_doubled = double_point_ref(p_ref_in);
	CHECK(p_doubled.x == 14 && p_doubled.y == -22);
	CHECK(p_ref_in.x == 7 && p_ref_in.y == -11);

	using FnCopyVec3Ref = Vec3(*)(Vec3&);
	std::vector<TypeRef> params_ref_vec3{ ref_vec3 };
	auto copy_vec3_ref = supernova.get_function<FnCopyVec3Ref>("copy_vec3_ref", params_ref_vec3);
	CHECK(copy_vec3_ref != nullptr);
	Vec3 v_ref_in{ 4.5, -2.25, 8.0 };
	Vec3 v_copied = copy_vec3_ref(v_ref_in);
	CHECK(v_copied.x == 4.5 && v_copied.y == -2.25 && v_copied.z == 8.0);

	using FnDoubleVec3Ref = Vec3(*)(Vec3&);
	auto double_vec3_ref = supernova.get_function<FnDoubleVec3Ref>("double_vec3_ref", params_ref_vec3);
	CHECK(double_vec3_ref != nullptr);
	Vec3 v_doubled = double_vec3_ref(v_ref_in);
	CHECK(v_doubled.x == 9.0 && v_doubled.y == -4.5 && v_doubled.z == 16.0);
	CHECK(v_ref_in.x == 4.5 && v_ref_in.y == -2.25 && v_ref_in.z == 8.0);

	std::cout << "All 13 Win64 ABI tests passed!" << std::endl;
}