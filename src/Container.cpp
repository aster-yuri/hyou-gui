#include <hyou/Nodes/Container.hpp>

using namespace hyou;

std::shared_ptr<Container> Container::create()
{
    auto ret = std::make_shared<Container>();
    ret->m_useInsetWidth = true;
    ret->m_useInsetHeight = true;
    return ret;
}