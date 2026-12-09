#ifndef VAOSNUMERICS_TYPECONSTRAINTS_H
#define VAOSNUMERICS_TYPECONSTRAINTS_H

#include <type_traits>

/// @author Corvaos
/// @brief A type-enforcer that allows integers, floats, doubles, and long doubles.
template <typename type>
  // Restrict possible types to the following:
  concept NumericScalar =
    std::is_same_v<type, int> ||
    std::is_same_v<type, float> ||
    std::is_same_v<type, double> ||
    std::is_same_v<type, long double>;

#endif //VAOSNUMERICS_TYPECONSTRAINTS_H
