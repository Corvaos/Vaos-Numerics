#include <iostream>

#include "vaos/numerics/Matrix.h"
#include "vaos/numerics/Units.h"
#include "vaos/numerics/Random.h"
#include "vaos/numerics/Transform.h"

using namespace vaos::numerics;

int main()
{
  // Random::seed(191);

  const Unit<long, 0, -1, 1> velocity = 10 + Random::random(-100, 100);
  const Unit<long, 1, -2, 1> force = 10 + Random::random(100);

  std::cout << velocity << " " << force << std::endl;
  std::cout << velocity * force << std::endl;

  const Vector3<double> a = {2,3,4};
  const Vector3<double> b = {5,6,7};
  const Transform c = {{0,1,2}, {4,5,6}, {7,8,9}};
  std::cout << a.cross(b) << std::endl;
  std::cout << c << std::endl;
  return 0;
}
