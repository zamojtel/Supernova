
class IRCompositeTypeNode : public IRDataTypeNode {
private:
	std::string m_name;
	std::vector<IRMember*> m_field_list;
	llvm::StructType* m_cached_llvm_type = nullptr;
	bool m_is_finished;
public:
	IRCompositeTypeNode(IRDataTypeManager* dtm, const std::string& name);
	void add_field(const TypeRef& ref_type, const std::string& f_name);
	std::string get_name() const;
	llvm::StructType* get_cached_llvm_type() const;
	void set_cached_llvm_type(llvm::StructType* llvm_type);
	size_t calculate_size() override;
	IRMember* get_member(const std::string& field_name) const;
	const std::vector<IRMember*>& get_members() const;
	void close();
};