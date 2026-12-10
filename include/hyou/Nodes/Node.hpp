#pragma once
#include <memory>
#include <vector>
#include "../Utils.hpp"
#include "../Types.hpp"
#include <stdint.h>

namespace hyou {
    class Layout;

    /**
     * Base class for all UI elements.
     * Inset's make the node inherit from it's parents size
     * Adding padding to each side
     */
    class Node : public std::enable_shared_from_this<Node> {
        protected:
            std::shared_ptr<Node> m_parent;
            std::vector<std::shared_ptr<Node>> m_children;
            std::shared_ptr<Layout> m_layout;
            Vec2 m_position;
            Vec2 m_size;
            Vec2 m_scale;
            Vec2 m_anchorPoint;
            Insets m_insets;
            int32_t m_zOrder;
            float m_rotation;
            bool m_visible;
            bool m_useInsetWidth;
            bool m_useInsetHeight;
            bool m_layoutDirty;
            bool m_transformDirty;

        public:
            static std::shared_ptr<Node> create();

            /**
             * Children management
             */
            CHAIN_FUNC(setParent, std::shared_ptr<Node>, parent);
            std::shared_ptr<Node> getParent();

            CHAIN_FUNC(addChild, std::shared_ptr<Node>, child);
            CHAIN_FUNC(removeChild, std::shared_ptr<Node>, child);
            CHAIN_FUNC(removeAllChildren);
            CHAIN_FUNC(removeFromParent);
            const std::vector<std::shared_ptr<Node>>& getChildren();
            uint32_t getChildrenCount();

            /**
             * Position, Scale, Anchor, Size, Rotation
             */
            CHAIN_FUNC(setInsets, const Insets&, insets);
            const Insets& getInsets();

            CHAIN_FUNC(setInsetsWidth, const HInsets&, insets);
            HInsets getInsetsWidth();
            CHAIN_FUNC(setInsetsHeight, const VInsets&, insets);
            VInsets getInsetsHeight();

            CHAIN_FUNC(setPosition, const Vec2&, pos);
            const Vec2& getPosition();

            CHAIN_FUNC(setScale, float, scale);
            float getScale();
            
            CHAIN_FUNC(setScaleX, float, scaleX);
            float getScaleX();
            CHAIN_FUNC(setScaleY, float, scaleY);
            float getScaleY();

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

            CHAIN_FUNC(setRotation, float, rotation);
            float getRotation();

            /**
             * Visual controls
             */
            CHAIN_FUNC(setZOrder, int, order);
            int getZOrder();

            CHAIN_FUNC(setVisible, bool, visible);
            bool isVisible();

            /**
             * Misc
             */
            CHAIN_FUNC(setLayout, std::shared_ptr<Layout>, layout);
            std::shared_ptr<Layout> getLayout();

            CHAIN_FUNC(recurseDirtify, bool, transform, bool, layout);
    };
};