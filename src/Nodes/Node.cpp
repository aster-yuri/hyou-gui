#include <hyou/Nodes/Node.hpp>

using namespace hyou;

std::shared_ptr<Node> Node::create()
{
    auto ret = std::make_shared<Node>();
    return ret;
}

const Vec2& Node::getSize()
{
    return m_size;
}

void Node::setInsetsImpl(const Insets& insets)
{
    
}

void Node::setWidthImpl(float width)
{

}

void Node::setHeightImpl(float height)
{

}