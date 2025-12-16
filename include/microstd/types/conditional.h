#ifndef MICROSTD_TYPES_CONDITIONAL_H
#define MICROSTD_TYPES_CONDITIONAL_H

namespace microstd::types {

/**
 * @brief Compile-time conditional type selection.
 *
 * Selects `TrueType` if `Cond` is true, otherwise `FalseType`.
 *
 * @tparam Cond Condition to evaluate
 * @tparam TrueType Type selected if Cond is true
 * @tparam FalseType Type selected if Cond is false
 */
template <bool Cond, typename TrueType, typename FalseType> struct conditional;

template <bool Cond, typename TrueType, typename FalseType>
    requires(Cond)
struct conditional<Cond, TrueType, FalseType> {
    using type = TrueType;
};

template <bool Cond, typename TrueType, typename FalseType>
    requires(!Cond)
struct conditional<Cond, TrueType, FalseType> {
    using type = FalseType;
};

template <bool Cond, typename TrueType, typename FalseType>
using conditional_t = conditional<Cond, TrueType, FalseType>::type;

}

#endif
