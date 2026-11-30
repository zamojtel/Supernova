
class TreePrinter {
public:
	TreePrinter(){}
	void print_tree(const ReferencePtr<AbstractSyntaxTreeNode>& node,int space_between);
	void print_node(const ReferencePtr<AbstractSyntaxTreeNode>& node, int spaces_between);
	std::string get_binary_operator_symbol(OperationType op);
	std::string get_bool_string(bool value);
};