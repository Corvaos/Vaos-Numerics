#pragma once

#include "vaos/numerics/Matrix.h"
#include "vaos/numerics/Vector3.h"

namespace vaos::numerics
{
  /// @author Corvaos
  /// @brief Transformations for an object (translation, rotation, and scale)
  struct Transform
  {
    Vector3<double> translation{};
    Vector3<double> rotation{};
    Vector3<double> scale{};

    Transform()
      : translation(Vector3(0.0, 0.0, 0.0)),
        rotation(Vector3(0.0, 0.0, 0.0)),
        scale(Vector3(1.0, 1.0, 1.0))
    {
    }

    explicit Transform(const Vector3<double>& translation)
      : translation(translation),
        rotation(Vector3(0.0, 0.0, 0.0)),
        scale(Vector3(1.0, 1.0, 1.0))
    {
    }


    Transform(const Vector3<double>& translation, const double rot, const double scale)
      : translation(translation),
        rotation(Vector3(rot, rot, rot)),
        scale(Vector3(scale, scale, scale))
    {
    }

    Transform(const Vector3<double>& translation, const Vector3<double>& rotation, const double scale)
      : translation(translation),
        rotation(rotation),
        scale(Vector3(scale, scale, scale))
    {
    }

    Transform(const Vector3<double>& translation, const Vector3<double>& rotation, const Vector3<double>& scale)
      : translation(translation),
        rotation(rotation),
        scale(scale)
    {
    }

    [[nodiscard]] Transform operator+(const Transform& a) const
    {
      return {translation + a.translation, rotation + a.rotation, scale + a.scale};
    }

    [[nodiscard]] Transform operator-(const Transform& a) const
    {
      return {translation - a.translation, rotation - a.rotation, scale - a.scale};
    }

    [[nodiscard]] Transform operator*(const double& a) const
    {
      return {translation * a, rotation * a, scale * a};
    }

    [[nodiscard]] Transform operator/(const double& a) const
    {
      return {translation / a, rotation / a, scale / a};
    }

    void operator+=(const Transform& a)
    {
      translation += a.translation;
      rotation += a.rotation;
      scale += a.scale;
    }

    void operator-=(const Transform& a)
    {
      translation -= a.translation;
      rotation -= a.rotation;
      scale -= a.scale;
    }

    void operator*=(const double& a)
    {
      translation *= a;
      rotation *= a;
      scale *= a;
    }

    void operator/=(const double& a)
    {
      translation /= a;
      rotation /= a;
      scale /= a;
    }

    /// @author Corvaos
    /// @brief Outputs the translation as a long double matrix (4x4) object
    [[nodiscard]] Matrix4ld matrixLongDouble() const
    {
      return Matrix4ld::translate(translation)
        * Matrix4ld::rotate(rotation)
        * Matrix4ld::scale(scale);
    }

    /// @author Corvaos
    /// @brief Outputs the translation as a double matrix (4x4) object
    [[nodiscard]] Matrix4d matrixDouble() const
    {
      return Matrix4d::translate(translation)
        * Matrix4d::rotate(rotation)
        * Matrix4d::scale(scale);
    }

    /// @author Corvaos
    /// @brief Outputs the translation as a float matrix (4x4) object
    [[nodiscard]] Matrix4f matrixFloat() const
    {
      return Matrix4f::translate(translation)
        * Matrix4f::rotate(rotation)
        * Matrix4f::scale(scale);
    }

    /// @brief Outputs the translation as an int matrix (4x4) object
    [[nodiscard]] Matrix4i matrixInt() const
    {
      return Matrix4i::translate(translation)
        * Matrix4i::rotate(rotation)
        * Matrix4i::scale(scale);
    }

    [[nodiscard]] std::string toString() const
    {
      return
        "Translation: " + translation.toString() + "\n" +
        "Rotation: " + rotation.toString() + "\n" +
        "Scale: " + scale.toString() + "\n";
    }

    friend std::ostream& operator<<(std::ostream& os, const Transform& a)
    {
      os << a.toString();
      return os;
    }
  };
} // namespace vaos::numerics
