#include <hyou/Nodes/Node.hpp>
#include <hyou/Layouts/Layout.hpp>
#include <algorithm>

using namespace hyou;

std::shared_ptr<Node> Node::create() {
    auto ret = std::make_shared<Node>();
    return ret;
}

/**
 * Children management
 */
void Node::setParentImpl(std::shared_ptr<Node> parent) {
    if (m_parent) {
        m_parent->removeChildImpl(shared_from_this());
    }

    m_parent = parent;
}

std::shared_ptr<Node> Node::getParent() {
    return m_parent;
}

void Node::addChildImpl(std::shared_ptr<Node> child) {
    if (!std::ranges::contains(m_children, child)) {
        child->m_parent = shared_from_this();
        m_children.push_back(child);
        recurseDirtifyImpl(false, true);
    }
}

void Node::removeChildImpl(std::shared_ptr<Node> child) {
    if (child->m_parent == shared_from_this()) {
        std::erase(m_children, child);
        child->m_parent = nullptr;
        recurseDirtifyImpl(false, true);
    }
}

void Node::removeAllChildrenImpl() {
    m_children.clear();
    recurseDirtifyImpl(false, true);
}

void Node::removeFromParentImpl() {
    if (m_parent) {
        m_parent->removeChildImpl(shared_from_this());
    }
}

const std::vector<std::shared_ptr<Node>>& Node::getChildren() {
    return m_children;
}

uint32_t Node::getChildrenCount() {
    return m_children.size();
}

/**
 * Position, Scale, Anchor, Size, Rotation
 */
void Node::setInsetsImpl(const Insets& insets) {
    m_insets = insets;
}

const Insets& Node::getInsets() {
    return m_insets;
}

void Node::setInsetsWidthImpl(const HInsets& insets) {
    m_useInsetWidth = true;
    m_insets.left = insets.left;
    m_insets.right = insets.right;
}

HInsets Node::getInsetsWidth() {
    return {m_insets.left, m_insets.right};
}

void Node::setInsetsHeightImpl(const VInsets& insets) {
    m_useInsetHeight = true;
    m_insets.top = insets.top;
    m_insets.bottom = insets.bottom;
}

VInsets Node::getInsetsHeight() {
    return {m_insets.top, m_insets.bottom};
}

void Node::setPositionImpl(const Vec2& pos) {
    m_position = pos;
    recurseDirtifyImpl(true, false);
}

const Vec2& Node::getPosition() {
    return m_position;
}

void Node::setScaleImpl(float scale) {
    m_scale = {scale, scale};
    recurseDirtifyImpl(true, false);
}

float Node::getScale() {
    return std::max<float>(m_scale.x, m_scale.y);
}

void Node::setScaleXImpl(float scaleX) {
    m_scale.x = scaleX;
    recurseDirtifyImpl(true, false);
}

float Node::getScaleX() {
    return m_scale.x;
}

void Node::setScaleYImpl(float scaleY) {
    m_scale.y = scaleY;
    recurseDirtifyImpl(true, false);
}

float Node::getScaleY() {
    return m_scale.y;
}

void Node::setAnchorPointImpl(const Vec2& anchor) {
    m_anchorPoint = anchor;
    recurseDirtifyImpl(true, false);
}

const Vec2& Node::getAnchorPoint() {
    return m_anchorPoint;
}

void Node::setPositionXImpl(float posX) {
    m_position.x = posX;
    recurseDirtifyImpl(true, false);
}

float Node::getPositionX() {
    return m_position.x;
}

void Node::setPositionYImpl(float posY) {
    m_position.y = posY;
    recurseDirtifyImpl(true, false);
}

float Node::getPositionY() {
    return m_position.y;
}

void Node::setSizeImpl(const Vec2& size) {
    m_useInsetWidth = false;
    m_useInsetHeight = false;
    m_size = size;
    m_layoutDirty = true;
    recurseDirtifyImpl(true, false);
}

const Vec2& Node::getSize() {
    return m_size;
}

void Node::setWidthImpl(float width) {
    m_useInsetWidth = false;
    m_size.x = width;
    m_layoutDirty = true;
    recurseDirtifyImpl(true, false);
}

float Node::getWidth() {
    return m_size.x;
}

void Node::setHeightImpl(float height) {
    m_useInsetHeight = false;
    m_size.y = height;
    m_layoutDirty = true;
    recurseDirtifyImpl(true, false);
}

float Node::getHeight() {
    return m_size.y;
}

void Node::setRotationImpl(float rotation) {
    m_rotation = rotation;
    recurseDirtifyImpl(true, false);
}

float Node::getRotation() {
    return m_rotation;
}

/**
 * Visual controls
 */
void Node::setZOrderImpl(int order) {
    m_zOrder = order;
}

int Node::getZOrder() {
    return m_zOrder;
}

void Node::setVisibleImpl(bool visible) {
    m_visible = visible;
}

bool Node::isVisible() {
    return m_visible;
}

/**
 * Misc
 */
void Node::setLayoutImpl(std::shared_ptr<Layout> layout) {
    m_layout = layout;
    m_layoutDirty = true;
}

std::shared_ptr<Layout> Node::getLayout() {
    return m_layout;
}

void Node::recurseDirtifyImpl(bool transform, bool layout) {
    m_transformDirty = m_transformDirty || transform;
    m_layoutDirty = m_layoutDirty || layout;

    for (auto& child : m_children) {
        child->recurseDirtifyImpl(transform, layout);
    }
}