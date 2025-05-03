#ifndef ACTION_HPP
#define ACTION_HPP

enum ActionType {
    PROMOTION,
    OVERTAKING,
    CATCHING, // killing a bandit on your territory
    MOVING,
};

using EventPromotion = std::tuple<ActionType, int, int>;
using EventOvertaking = std::tuple<std::string, double>;

using ReturnType = std::variant<EventPromotion, EventOvertaking,>;

class A {
public:
    virtual ~A() = default;
    virtual ReturnType get_infos() = 0;
};

#endif