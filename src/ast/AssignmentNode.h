
class AssignmentNode : public AbstractSyntaxTreeNode {
private:
	friend class TreePrinter;
	ReferencePtr<AbstractSyntaxTreeNode> m_left;
	ReferencePtr<AbstractSyntaxTreeNode> m_right;
public:
	AssignmentNode(const ReferencePtr<AbstractSyntaxTreeNode> &l_expr,const ReferencePtr<AbstractSyntaxTreeNode> &r_expr) : AbstractSyntaxTreeNode{ TreeNodeType::ASSIGNMENT }, m_left{l_expr}, m_right{r_expr} {
		add_child(m_left);
		add_child(m_right);
	}

	ReferencePtr<AbstractSyntaxTreeNode> get_left_expr_node() { return m_left.get_ptr(); }
	ReferencePtr<AbstractSyntaxTreeNode> get_right_expr_node() { return m_right.get_ptr(); }
};
