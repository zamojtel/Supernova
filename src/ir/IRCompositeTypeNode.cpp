
void IRCompositeTypeNode::add_field(const TypeRef &ref_type,const std::string &f_name) {
	m_field_list.push_back(new IRMember{ref_type,f_name,m_field_list.size()});
}

IRCompositeTypeNode::IRCompositeTypeNode(IRDataTypeManager* dtm, const std::string& name) : IRDataTypeNode{ dtm }, m_name{ name }, m_is_finished{ false } {}

std::string IRCompositeTypeNode::get_name() const {
	return m_name;
}

llvm::StructType* IRCompositeTypeNode::get_cached_llvm_type() const {
	return m_cached_llvm_type;
}

void IRCompositeTypeNode::set_cached_llvm_type(llvm::StructType* llvm_type) {
	m_cached_llvm_type = llvm_type;
}

size_t IRCompositeTypeNode::calculate_size() {
	size_t total_size = 0;
	IRDataTypeNodeType type_node = get_node_type();

	if ( type_node == IRDataTypeNodeType::STRUCT ) {
		for (auto* member : m_field_list) {
			TypeRef ref = member->get_data_type();
			if(ref.has_size()) {
				size_t size = ref.get_size();
				member->set_offset(total_size);
				total_size += size;
			}
			else
				throw std::runtime_error("field size is not set");
		}
	}
	else if (type_node == IRDataTypeNodeType::UNION) {
		size_t max_field_size = 0;
		for (IRMember* member : m_field_list) {
			TypeRef ref = member->get_data_type();
			if (ref.has_size()) {
				size_t size = ref.get_size();
				member->set_offset(0);
				max_field_size = std::max(max_field_size,size);
			}
			else
				throw std::runtime_error("field size is not set");
		}
		total_size = max_field_size;
	}

	return total_size;
}

void IRCompositeTypeNode::close() {
	m_is_finished = true;
	get_size();
}

IRMember* IRCompositeTypeNode::get_member(const std::string& field_name) const {
	for (size_t i = 0; i < m_field_list.size();i++) {
		if (m_field_list[i]->get_field_name() == field_name)
			return m_field_list[i];
	}

	return nullptr;
}

const std::vector<IRMember*>& IRCompositeTypeNode::get_members() const { return m_field_list; }