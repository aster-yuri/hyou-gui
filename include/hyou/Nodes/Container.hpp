#include "Node.hpp"

namespace hyou {
    /**
     * Same as a basic node, but defaults with insets enabled
     */
    class Container : public hyou::Node {
        public:
            static std::shared_ptr<hyou::Container> create();
    };
};

