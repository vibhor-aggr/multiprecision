///////////////////////////////////////////////////////////////////////////////
//  Copyright 2018 John Maddock. Distributed under the Boost
//  Software License, Version 1.0. (See accompanying file
//  LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)

#include <boost/multiprecision/cpp_bin_float.hpp>

#include "eigen.hpp"
#include <sstream>

int main()
{
   using namespace boost::multiprecision;
   test_float_type<double>();
   test_float_type<boost::multiprecision::cpp_bin_float_50>();
   // FullPrecision must preserve a value which needs more than digits10 digits.
   using scalar_type = cpp_bin_float_50;
   BOOST_CHECK_EQUAL(Eigen::NumTraits<scalar_type>::max_digits10(), std::numeric_limits<scalar_type>::max_digits10);
#if EIGEN_VERSION_AT_LEAST(5, 0, 0)
   Eigen::Matrix<scalar_type, 1, 1> value;
   value(0, 0) = scalar_type(1) + std::numeric_limits<scalar_type>::epsilon();
   std::ostringstream out;
   out << value.format(Eigen::IOFormat(Eigen::FullPrecision));
   BOOST_CHECK_EQUAL(scalar_type(out.str()), value(0, 0));
#endif
   return 0;
}
