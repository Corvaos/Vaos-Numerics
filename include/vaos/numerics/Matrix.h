#pragma once

#include "vaos/numerics/Vector3.h"
#include "vaos/numerics/TypeConstraints.h"

#include <array>
#include <cmath>

namespace vaos::numerics
{
  template <NumericScalar T, std::size_t Rows, std::size_t Columns>
  class Matrix
  {
    std::array<T, Rows * Columns> data;

  public:
    // -------------------- IDENTITY MATRIX --------------------
    Matrix()
    {
      data.fill(0);
      for (int i = 0; i < Rows; i++)
      {
        data[i * Columns + i] = 1;
      }
    }

    // -------------------- RESULT OPERATORS --------------------
    [[nodiscard]] Matrix operator+(const Matrix& a) const
    {
      Matrix<T, Rows, Columns> output;

      for (int i = 0; i < Rows * Columns; i++)
      {
        output.data[i] = data[i] + a.data[i];
      }

      return output;
    }

    [[nodiscard]] Matrix operator-(const Matrix& a) const
    {
      Matrix<T, Rows, Columns> output;

      for (int i = 0; i < Rows * Columns; i++)
      {
        output.data[i] = data[i] - a.data[i];
      }

      return output;
    }

    [[nodiscard]] Matrix operator*(const T a) const
    {
      Matrix<T, Rows, Columns> output;

      for (int i = 0; i < Rows * Columns; i++)
      {
        output.data[i] = data[i] * a;
      }

      return output;
    }

    [[nodiscard]] Matrix operator/(const T a) const
    {
      Matrix<T, Rows, Columns> output;

      for (int i = 0; i < Rows * Columns; i++)
      {
        output.data[i] = data[i] / a;
      }

      return output;
    }

    // -------------------- IMMEDIATE OPERATORS --------------------
    void operator+=(const Matrix& a)
    {
      for (int i = 0; i < Rows * Columns; i++)
      {
        data[i] += a.data[i];
      }
    }

    void operator-=(const Matrix& a)
    {
      for (int i = 0; i < Rows * Columns; i++)
      {
        data[i] -= a.data[i];
      }
    }

    void operator*=(const T a)
    {
      for (int i = 0; i < Rows * Columns; i++)
      {
        data[i] *= a;
      }
    }

    void operator/=(const T a)
    {
      for (int i = 0; i < Rows * Columns; i++)
      {
        data[i] /= a;
      }
    }

    // -------------------- COMPLEX MATRIX OPERATIONS --------------------
    /// @author Corvaos
    /// @brief Multiplies two matrices of dimensions M x N and N x O
    /// @param a Matrix to be multiplied against
    template <size_t z>
    [[nodiscard]] Matrix<T, Rows, z> operator*(const Matrix<T, Columns, z>& a) const
    {
      Matrix<T, Rows, z> output;

      for (int row = 0; row < Rows; row++)
      {
        for (int column = 0; column < z; column++)
        {
          T sum = 0;

          for (size_t i = 0; i < Columns; i++)
          {
            sum += data[row + i * Rows] * a.data[i + column * Columns];
          }

          output.data[row + column * Rows] = sum;
        }
      }

      return output;
    }

    /// @author Corvaos
    /// @brief Creates a Frobenius-Normalized matrix
    [[nodiscard]] Matrix<T, Rows, Columns> normalize() const
    {
      Matrix<T, Rows, Columns> output = this;

      T squareSum = 0;
      for (int i = 0; i < Rows * Columns; i++)
      {
        squareSum += data[i] ^ 2;
      }

      if (squareSum != 0)
      {
        squareSum = sqrt(squareSum);
        for (int i = 0; i < Rows * Columns; i++)
        {
          output[i] /= squareSum;
        }
      }

      return output;
    }

    // -------------------- TRANSFORMS --------------------

    // Vector Types
    template <NumericScalar VectorType>
    /// @author Corvaos
    /// @brief Creates a new matrix (4x4) with scale
    /// @param a Vector3 as the scale in all dimensions
    [[nodiscard]] static Matrix<T, 4, 4> scale(const Vector3<VectorType>& a)
    {
      Matrix<T, 4, 4> output;
      output.data[0] = a.x;
      output.data[5] = a.y;
      output.data[10] = a.z;
      return output;
    }

    template <NumericScalar VectorType>
    /// @author Corvaos
    /// @brief Creates a new matrix (4x4) with rotation around the x-axis
    /// @param a Vector3 as the rotation in all dimensions
    [[nodiscard]] static Matrix<T, 4, 4> rotateX(const Vector3<VectorType>& a)
    {
      Matrix<T, 4, 4> output;

      const T c = std::cos(a.x);
      const T s = std::sin(a.x);
      output.data[5] = c;
      output.data[6] = s;
      output.data[9] = -s;
      output.data[10] = c;

      return output;
    }

    template <NumericScalar VectorType>
    /// @author Corvaos
    /// @brief Creates a new matrix (4x4) with rotation around the y-axis
    /// @param a Vector3 as the rotation in all dimensions
    [[nodiscard]] static Matrix<T, 4, 4> rotateY(const Vector3<VectorType>& a)
    {
      Matrix<T, 4, 4> output;

      const T c = std::cos(a.y);
      const T s = std::sin(a.y);
      output.data[0] = c;
      output.data[2] = -s;
      output.data[8] = s;
      output.data[10] = c;

      return output;
    }

    template <NumericScalar VectorType>
    /// @author Corvaos
    /// @brief Creates a new matrix (4x4) with rotation around the z-axis
    /// @param a Vector3 as the rotation in all dimensions
    [[nodiscard]] static Matrix<T, 4, 4> rotateZ(const Vector3<VectorType>& a)
    {
      Matrix<T, 4, 4> output;

      const T c = std::cos(a.z);
      const T s = std::sin(a.z);
      output.data[0] = c;
      output.data[1] = s;
      output.data[4] = -s;
      output.data[5] = c;

      return output;
    }

    template <NumericScalar VectorType>
    /// @author Corvaos
    /// @brief Creates a new matrix (4x4) with rotation around all axes
    /// @param a Vector3 as the rotation in all dimensions
    [[nodiscard]] static Matrix<T, 4, 4> rotate(const Vector3<VectorType>& a)
    {
      return rotateZ(a) * rotateY(a) * rotateX(a);
    }

    template <NumericScalar VectorType>
    /// @author Corvaos
    /// @brief Creates a new matrix (4x4) with translation around the origin
    /// @param a Vector3 as the translation in all dimensions
    [[nodiscard]] static Matrix<T, 4, 4> translate(const Vector3<VectorType>& a)
    {
      Matrix<T, 4, 4> output;
      output.data[12] = a.x;
      output.data[13] = a.y;
      output.data[14] = a.z;
      return output;
    }

    [[nodiscard]] static Matrix<T, 4, 4> perspective(const float fov, const float near, const float far, const float aspectRatio)
    {
      Matrix<T, 4, 4> output;
      if (fov == 0) { throw std::invalid_argument("Cotangent is invalid for this angle (0 degrees)"); }
      float S = 1.0f / tanf(fov * std::numbers::pi / 360);

      output.valueAt(0, 0) = S / aspectRatio;
      output.valueAt(1, 1) = S;

      output.valueAt(2, 2) = -far / (far - near);
      output.valueAt(2, 3) = -far * near / (far - near);

      output.valueAt(3, 2) = -1;

      return output;
    }

    [[nodiscard]] static Matrix<T, 4, 4> orthographic(
      const T right,
      const T left,
      const T bottom,
      const T top,
      const T near,
      const T far
    )
    {
      Matrix<T, 4, 4> output;
      output.valueAt(0, 0) = 2.0f / (right - left);
      output.valueAt(1, 1) = 2.0f / (top - bottom);
      output.valueAt(2, 2) = 2.0f / (far - near);

      output.valueAt(0, 3) = -(right + left) / (right - left);
      output.valueAt(1, 3) = -(top + bottom) / (top - bottom);
      output.valueAt(2, 3) = -(far + near) / (far - near);

      return output;
    }

    // -------------------- CONVERSION --------------------

    /// @author Corvaos
    /// @brief Outputs the matrix as a std::string
    [[nodiscard]] std::string toString() const
    {
      std::string output;
      for (int i = 0; i < Rows; i++)
      {
        output += "[ ";
        for (int j = 0; j < Columns; j++)
        {
          output += data[i + j * Columns];
          output += ' ';
        }
        output += "] \n";
      }
      return output;
    }

    friend std::ostream& operator<<(std::ostream& os, const Matrix<T, Rows, Columns>& a)
    {
      os << a.toString();
      return os;
    }

    // -------------------- GETTERS --------------------
    [[nodiscard]] T& valueAt(const int row, const int column)
    {
      return data[row + Columns * column];
    }

    [[nodiscard]] T& valueAt(const int id)
    {
      return data[id];
    }

    [[nodiscard]] std::array<T, Rows * Columns> getData() const
    {
      return data;
    }
  };

  // Quick references
  using Matrix2ld = Matrix<long double, 2, 2>;
  using Matrix3ld = Matrix<long double, 3, 3>;
  using Matrix4ld = Matrix<long double, 4, 4>;

  using Matrix2d = Matrix<double, 2, 2>;
  using Matrix3d = Matrix<double, 3, 3>;
  using Matrix4d = Matrix<double, 4, 4>;

  using Matrix2f = Matrix<float, 2, 2>;
  using Matrix3f = Matrix<float, 3, 3>;
  using Matrix4f = Matrix<float, 4, 4>;

  using Matrix2i = Matrix<int, 2, 2>;
  using Matrix3i = Matrix<int, 3, 3>;
  using Matrix4i = Matrix<int, 4, 4>;
} // namespace vaos::numerics
