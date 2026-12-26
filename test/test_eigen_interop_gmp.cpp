///////////////////////////////////////////////////////////////////////////////
//  Copyright 2018 John Maddock. Distributed under the Boost
//  Software License, Version 1.0. (See accompanying file
//  LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)

#include <boost/multiprecision/gmp.hpp>

#include "eigen.hpp"
#include <sstream>

int main()
{
   using namespace boost::multiprecision;
   test_integer_type<boost::multiprecision::mpz_int>();
   test_integer_type<boost::multiprecision::mpq_rational>();

   // A variable precision type has no finite type-wide max_digits10.
   // Matrix formatting should retain the configured default precision.
   const auto previous_precision = mpf_float::thread_default_precision();
   mpf_float::thread_default_precision(35);
   Eigen::Matrix<mpf_float, 1, 1> value;
   value(0, 0) = mpf_float("1.234567890123456789012345678901234");
   std::ostringstream out;
   out << value.format(Eigen::IOFormat(Eigen::FullPrecision));
   BOOST_CHECK_EQUAL(Eigen::NumTraits<mpf_float>::max_digits10(), 35);
   BOOST_CHECK(out.str().size() > 30);
   mpf_float::thread_default_precision(previous_precision);
   return 0;
}
