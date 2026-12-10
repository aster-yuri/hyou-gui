#pragma once
#include <memory>
#include <vector>
#include "../Utils.hpp"
#include "../Types.hpp"

namespace hyou {
    class Node : public std::enable_shared_from_this<Node> {
        protected:
            std::shared_ptr<Node> m_parent;
            std::vector<std::shared_ptr<Node>> m_children;
            Vec2 m_position;
            Vec2 m_size;
            Vec2 m_scale;
            Vec2 m_anchorPoint;
            Insets m_insets;
            bool m_useInsetWidth;
            bool m_useInsetHeight;

        public:
            static std::shared_ptr<Node> create();

            CHAIN_FUNC(setInsets, const Insets&, insets);
            const Insets& getInsets();

            CHAIN_FUNC(setParent, std::shared_ptr<Node>, parent);
            std::shared_ptr<Node> getParent();

            CHAIN_FUNC(setInsetsWidth, const HInsets&, insets);
            CHAIN_FUNC(setInsetsHeight, const VInsets&, insets);

            CHAIN_FUNC(setPosition, const Vec2&, pos);
            const Vec2& getPosition();

            CHAIN_FUNC(setScale, const Vec2&, scale);
            const Vec2& getScale();

            CHAIN_FUNC(setAnchorPoint, const Vec2&, anchor);
            const Vec2& getAnchorPoint();

            CHAIN_FUNC(setPositionX, float, posX);
            float getPositionX();
            CHAIN_FUNC(setPositionY, float, posY);
            float getPositionY();

            CHAIN_FUNC(setSize, const Vec2&, size);
            const Vec2& getSize();

            CHAIN_FUNC(setWidth, float, width);
            float getWidth();

            CHAIN_FUNC(setHeight, float, height);
            float getHeight();
    };
};