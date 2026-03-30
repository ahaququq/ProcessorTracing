#pragma once

#include <array>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <ostream>
#include <stdexcept>

#include "../types.hpp"

template <typename number, u64 N, u64 M>
	requires std::is_arithmetic_v<number>
class basic_matrix_view;

/**
 * Matrix base class
 * Provides basic matrix operations
 * @tparam number Arithmetic type to use for data (integer or float)
 * @tparam N Width
 * @tparam M Height
 */
template <typename number, u64 N, u64 M>
	requires std::is_arithmetic_v<number>
class basic_matrix {
public:
	virtual ~basic_matrix() = default;

	std::array<number, N * M> data;
	basic_matrix() = default;

	basic_matrix(std::initializer_list<number> _data) {
		if (_data.size() > N * M) {
			for (u64 i = 0; i < N * M; i++) {
				data[i] = _data.begin()[i];
			}
		} else {
			u64 i = 0;
			for (; i < _data.size(); i++) {
				data[i] = _data.begin()[i];
			}
			for (; i < N * M; i++) {
				data[i] = 0;
			}
		}
	}

	basic_matrix(const basic_matrix& other) {
		for (u64 i = 0; i < N * M; i++) {
			basic_matrix::operator[](i, 0) = other[i, 0];
		}
	}

	basic_matrix& operator=(const basic_matrix& other) {
		for (u64 i = 0; i < N * M; i++) {
			operator[](i, 0) = other[i, 0];
		}
		return *this;
	}

	basic_matrix& operator=(const basic_matrix_view<number, N, M>& other) {
		for (u64 i = 0; i < N * M; i++) {
			operator[](i, 0) = other[i, 0];
		}
		return *this;
	}

	operator basic_matrix_view<number, N, M>() {
		return basic_matrix_view<number, N, M>(*this);
	}

	virtual const number& operator[](const u64 x, const u64 y) const { return data[x + y * N]; }
	virtual       number& operator[](const u64 x, const u64 y)       { return data[x + y * N]; }

	friend std::ostream & operator<<(std::ostream &os, const basic_matrix &obj) {
		os << "┌";
		for (u64 j = 0; j < N - 1; j++) os << "      ";
		if (N > 0) os << "    ";
		os << "  ";
		os << "┐\n";
		for (u64 i = 0; i < M; i++) {
			os << "│ ";
			for (u64 j = 0; j < N; j++) {
				os << std::setw(4) << obj[j, i];
				if (j < N - 1) os << ", ";
			}
			os << " │\n";
		}
		os << "└";
		for (u64 j = 0; j < N - 1; j++) os << "      ";
		if (N > 0) os << "    ";
		os << "  ";
		os << "┘";
		return os;
	}
};

/**
 * Matrix view baseclass - a window into a matrix
 * @tparam number Arithmetic type to use for data (integer or float)
 * @tparam N Width
 * @tparam M Height
 */
template <typename number, u64 N, u64 M>
	requires std::is_arithmetic_v<number>
class basic_matrix_view: public basic_matrix<number, N, M> {
public:
	std::array<number*, N * M> data;
	basic_matrix_view() = default;
	explicit basic_matrix_view(const std::array<number*, N * M> &_data): data(_data) {}
	basic_matrix_view(basic_matrix<number, N, M>& other) {
		for (u64 i = 0; i < N * M; i++) {
			data[i] = &other[i, 0];
		}
	}

	// basic_matrix_view& operator=(const basic_matrix_view& input) {
	// 	basic_matrix<number, N, M> copy;
	// 	for (u64 i = 0; i < N * M; i++) {
	// 		copy[i, 0] = input[i, 0];
	// 	}
	// 	basic_matrix<number, N, M>::operator=(copy);
	// 	return *this;
	// }

	const number& operator[](const u64 x, const u64 y) const override { return *data[x + y * N]; }
	      number& operator[](const u64 x, const u64 y)       override { return *data[x + y * N]; }
};

template <typename number, u64 N, u64 M>
	requires std::is_arithmetic_v<number>
class matrix_view: public basic_matrix_view<number, N, M> {
public:
	matrix_view() = default;
	matrix_view(const std::array<number*, N * M> &_data)
		: basic_matrix_view<number, N, M>(_data) {}
	matrix_view(basic_matrix<number, N, M> &other)
		: basic_matrix_view<number, N, M>(other) {}
};

/**
 * Arbitrary size matrix
 * @tparam number Arithmetic type to use for data (integer or float)
 * @tparam N Width
 * @tparam M Height
 */
template <typename number, u64 N, u64 M>
	requires std::is_arithmetic_v<number>
class matrix: public basic_matrix<number, N, M> {
public:
	matrix() = default;
	matrix(const std::initializer_list<number> &_data)
		: basic_matrix<number, N, M>(_data) {}
};

/**
 * Vector base class
 * Provides vector operations
 * @tparam number Arithmetic type to use for data (integer or float)
 * @tparam N Size
 */
template <typename number, u64 N>
	requires std::is_arithmetic_v<number>
class basic_vector: public basic_matrix<number, 1, N> {
public:
	basic_vector() = default;
	basic_vector(const std::initializer_list<number> &_data)
		: basic_matrix<number, 1, N>(_data) {}
	basic_vector(const basic_matrix<number, 1, N> &other)
		: basic_matrix<number, 1, N>(other) {}

	virtual const number& operator[](const u64 x) const { return basic_matrix<number, 1, N>::operator[](0, x); }
	virtual       number& operator[](const u64 x)       { return basic_matrix<number, 1, N>::operator[](0, x); }

	number lengthSquared() const {
		number value = 0;
		for (auto field : basic_matrix<number, 1, N>::data) {
			value += field * field;
		}
		return value;
	}

	number length() const {
		return std::sqrt(lengthSquared());
	}

	bool in(basic_vector min, basic_vector max) const {
		for (u64 i = 0; i < N; i++) {
			if (operator[](i) < min[i] || operator[](i) >= max[i]) {
				return false;
			}
		}
		return true;
	}
};

/**
 * Vector view base class - a window into a vector
 * Provides vector operations
 * @tparam number Arithmetic type to use for data (integer or float)
 * @tparam N Size
 */
template <typename number, u64 N>
	requires std::is_arithmetic_v<number>
class basic_vector_view: public basic_matrix_view<number, 1, N> {
public:
	basic_vector_view() = default;
	basic_vector_view(const std::array<number*, N> &_data)
		: basic_matrix_view<number, 1, N>(_data) {}
	basic_vector_view(basic_matrix<number, 1, N> &other)
		: basic_matrix_view<number, 1, N>(other) {}

	virtual const number& operator[](const u64 x) const { return basic_matrix<number, 1, N>::operator[](0, x); }
	virtual       number& operator[](const u64 x)       { return basic_matrix<number, 1, N>::operator[](0, x); }

	number lengthSquared() const {
		number value = 0;
		for (auto field : basic_matrix<number, 1, N>::data) {
			value += field * field;
		}
		return value;
	}

	number length() const {
		return std::sqrt(lengthSquared());
	}
};

/**
 * Arbitrary size vector
 * @tparam number Arithmetic type to use for data (integer or float)
 * @tparam N Size of the vector
 */
template <typename number, u64 N>
	requires std::is_arithmetic_v<number>
class matrix<number, 1, N>: public basic_vector<number, N> {
	matrix() = default;
	matrix(const std::initializer_list<number> &_data)
		: basic_vector<number, N>(_data) {}
	matrix(const basic_matrix<number, 1, N> &other)
		: basic_vector<number, N>(other) {}
};

/**
 * Arbitrary size vector view
 * @tparam number Arithmetic type to use for data (integer or float)
 * @tparam N Size of the vector
 */
template <typename number, u64 N>
	requires std::is_arithmetic_v<number>
class matrix_view<number, 1, N>: public basic_vector_view<number, N> {
public:
	matrix_view() = default;
	matrix_view(const std::array<number*, N> &_data)
		: basic_vector_view<number, N>(_data) {}
	matrix_view(basic_matrix<number, 1, N> &other)
		: basic_vector_view<number, N>(other) {}
};

template <typename number, u64 N>
	requires std::is_arithmetic_v<number>
using vector = matrix<number, 1, N>;

template <typename number, u64 N>
	requires std::is_arithmetic_v<number>
using vector_view = matrix_view<number, 1, N>;


/**
 * 2 component vector, xy/uv
 * @tparam number Arithmetic type to use for data (integer or float)
 */
template <typename number>
	requires std::is_arithmetic_v<number>
class matrix<number, 1, 2>: public basic_vector<number, 2> {
public:
	matrix() = default;
	matrix(const std::initializer_list<number> &_data)
		: basic_vector<number, 2>(_data) {}

	number& x() { return basic_vector<number, 2>::operator[](0); }
	number& y() { return basic_vector<number, 2>::operator[](1); }
	number& u() { return basic_vector<number, 2>::operator[](0); }
	number& v() { return basic_vector<number, 2>::operator[](1); }

	const number& x() const { return basic_vector<number, 2>::operator[](0); }
	const number& y() const { return basic_vector<number, 2>::operator[](1); }
	const number& u() const { return basic_vector<number, 2>::operator[](0); }
	const number& v() const { return basic_vector<number, 2>::operator[](1); }

	vector_view<number, 2> xx() { return vector_view<number, 2>{std::array<number*, 2>{&x(), &x()}}; }
	vector_view<number, 2> xy() { return vector_view<number, 2>{std::array<number*, 2>{&x(), &y()}}; }
	vector_view<number, 2> yx() { return vector_view<number, 2>{std::array<number*, 2>{&y(), &x()}}; }
	vector_view<number, 2> yy() { return vector_view<number, 2>{std::array<number*, 2>{&y(), &y()}}; }
	vector_view<number, 2> uu() { return vector_view<number, 2>{std::array<number*, 2>{&u(), &u()}}; }
	vector_view<number, 2> uv() { return vector_view<number, 2>{std::array<number*, 2>{&u(), &v()}}; }
	vector_view<number, 2> vu() { return vector_view<number, 2>{std::array<number*, 2>{&v(), &u()}}; }
	vector_view<number, 2> vv() { return vector_view<number, 2>{std::array<number*, 2>{&v(), &v()}}; }
};

template <typename number>
	requires std::is_arithmetic_v<number>
using vec2 = vector<number, 2>;


/**
 * 3 component vector, xyz/uv/rgb
 * @tparam number Arithmetic type to use for data (integer or float)
 */
template <typename number>
	requires std::is_arithmetic_v<number>
class matrix<number, 1, 3>: public basic_vector<number, 3> {
public:
	matrix() = default;
	matrix(const std::initializer_list<number> &_data)
		: basic_vector<number, 3>(_data) {}

	number& x() { return basic_vector<number, 3>::operator[](0); }
	number& y() { return basic_vector<number, 3>::operator[](1); }
	number& z() { return basic_vector<number, 3>::operator[](2); }
	number& u() { return basic_vector<number, 3>::operator[](0); }
	number& v() { return basic_vector<number, 3>::operator[](1); }
	number& r() { return basic_vector<number, 3>::operator[](0); }
	number& g() { return basic_vector<number, 3>::operator[](1); }
	number& b() { return basic_vector<number, 3>::operator[](2); }

	const number& x() const { return basic_vector<number, 3>::operator[](0); }
	const number& y() const { return basic_vector<number, 3>::operator[](1); }
	const number& z() const { return basic_vector<number, 3>::operator[](2); }
	const number& u() const { return basic_vector<number, 3>::operator[](0); }
	const number& v() const { return basic_vector<number, 3>::operator[](1); }
	const number& r() const { return basic_vector<number, 3>::operator[](0); }
	const number& g() const { return basic_vector<number, 3>::operator[](1); }
	const number& b() const { return basic_vector<number, 3>::operator[](2); }
};

template <typename number>
	requires std::is_arithmetic_v<number>
using vec3 = vector<number, 3>;


/**
 * 4 component vector, xyzw/uv/rgba
 * @tparam number Arithmetic type to use for data (integer or float)
 */
template <typename number>
	requires std::is_arithmetic_v<number>
class matrix<number, 1, 4>: public basic_vector<number, 4> {
public:
	matrix() = default;
	matrix(const std::initializer_list<number> &_data)
		: basic_vector<number, 4>(_data) {}

	number& x() { return basic_vector<number, 4>::operator[](0); }
	number& y() { return basic_vector<number, 4>::operator[](1); }
	number& z() { return basic_vector<number, 4>::operator[](2); }
	number& w() { return basic_vector<number, 4>::operator[](3); }
	number& u() { return basic_vector<number, 4>::operator[](0); }
	number& v() { return basic_vector<number, 4>::operator[](1); }
	number& r() { return basic_vector<number, 4>::operator[](0); }
	number& g() { return basic_vector<number, 4>::operator[](1); }
	number& b() { return basic_vector<number, 4>::operator[](2); }
	number& a() { return basic_vector<number, 4>::operator[](3); }

	const number& x() const { return basic_vector<number, 4>::operator[](0); }
	const number& y() const { return basic_vector<number, 4>::operator[](1); }
	const number& z() const { return basic_vector<number, 4>::operator[](2); }
	const number& w() const { return basic_vector<number, 4>::operator[](3); }
	const number& u() const { return basic_vector<number, 4>::operator[](0); }
	const number& v() const { return basic_vector<number, 4>::operator[](1); }
	const number& r() const { return basic_vector<number, 4>::operator[](0); }
	const number& g() const { return basic_vector<number, 4>::operator[](1); }
	const number& b() const { return basic_vector<number, 4>::operator[](2); }
	const number& a() const { return basic_vector<number, 4>::operator[](3); }
};

template <typename number>
	requires std::is_arithmetic_v<number>
using vec4 = vector<number, 4>;

typedef vec2<u8>   u8x2;   typedef vec3<u8>   u8x3;   typedef vec4<u8>   u8x4;
typedef vec2<u16>  u16x2;  typedef vec3<u16>  u16x3;  typedef vec4<u16>  u16x4;
typedef vec2<u32>  u32x2;  typedef vec3<u32>  u32x3;  typedef vec4<u32>  u32x4;
typedef vec2<u64>  u64x2;  typedef vec3<u64>  u64x3;  typedef vec4<u64>  u64x4;
typedef vec2<u128> u128x2; typedef vec3<u128> u128x3; typedef vec4<u128> u128x4;

typedef vec2<i8>   i8x2;   typedef vec3<i8>   i8x3;   typedef vec4<i8>   i8x4;
typedef vec2<i16>  i16x2;  typedef vec3<i16>  i16x3;  typedef vec4<i16>  i16x4;
typedef vec2<i32>  i32x2;  typedef vec3<i32>  i32x3;  typedef vec4<i32>  i32x4;
typedef vec2<i64>  i64x2;  typedef vec3<i64>  i64x3;  typedef vec4<i64>  i64x4;
typedef vec2<i128> i128x2; typedef vec3<i128> i128x3; typedef vec4<i128> i128x4;

typedef vec2<f16>  f16x2;  typedef vec3<f16>  f16x3;  typedef vec4<f16>  f16x4;
typedef vec2<f32>  f32x2;  typedef vec3<f32>  f32x3;  typedef vec4<f32>  f32x4;
typedef vec2<f64>  f64x2;  typedef vec3<f64>  f64x3;  typedef vec4<f64>  f64x4;
typedef vec2<f128> f128x2; typedef vec3<f128> f128x3; typedef vec4<f128> f128x4;