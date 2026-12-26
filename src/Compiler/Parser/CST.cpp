#include "CST.hpp"

// Constructor

CSTNode::CSTNode(
    CSTNodeType type,
    std::optional<Token> token,
    TOKEN_POSITION position
)
    :   node_classification{type},
        associated_token{token},
        children{},
        source_position{position}
{}

void CSTNode::add_child(std::unique_ptr<CSTNode> addition){
    std::unique_ptr<CSTNode> temp = std::move(addition);
    children.push_back(std::move(temp));
}
CSTNodeType CSTNode::get_type() const{
    return node_classification;
}
const std::optional<Token>& CSTNode::get_token() const{
    return associated_token;
}
TOKEN_POSITION CSTNode::get_position() const{
    return source_position;
}
const std::vector<std::unique_ptr<CSTNode>>& CSTNode::get_children() const{
    return children;
}





