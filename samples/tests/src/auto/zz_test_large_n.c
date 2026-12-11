#include <rpr.h>

/**
 * <tt>expected</tt> is in base <tt>base</tt>.<br>
 * The conversion from string is only checked in base 10.
 */
static rt_s zz_test_large_n_check_result(const struct rt_large_n *value, rt_un base, const rt_char *expected)
{
	struct rt_large_n expected_value;
	rt_char buffer[RT_CHAR_QUARTER_BIG_STRING_SIZE];
	rt_un buffer_size;
	rt_un expected_size;
	rt_s ret = RT_FAILED;

	expected_size = rt_char_get_size(expected);

	/* Zero is never negative. */
	if (RT_UNLIKELY(rt_large_n_is_zero(value) && rt_large_n_is_negative(value)))
		goto end;

	if (RT_UNLIKELY(!RT_MEMORY_XNOR(rt_large_n_is_negative(value), expected[0] == _R('-'))))
		goto end;

	if (base == 10) {
		if (RT_UNLIKELY(!rt_char_convert_to_large_n(expected, &expected_value)))
			goto end;

		if (RT_UNLIKELY(rt_large_n_compare(value, &expected_value)))
			goto end;
	}

	/* Without prefix. */
	buffer_size = 0;
	if (RT_UNLIKELY(!rt_char_append_large_n(value, base, buffer, RT_CHAR_QUARTER_BIG_STRING_SIZE, &buffer_size)))
		goto end;
	if (RT_UNLIKELY(buffer[buffer_size]))
		goto end;
	if (RT_UNLIKELY(!rt_char_equals(buffer, buffer_size, expected, expected_size)))
		goto end;

	/* With prefix, which must be kept. */
	buffer[0] = _R('#');
	buffer_size = 1;
	if (RT_UNLIKELY(!rt_char_append_large_n(value, base, buffer, RT_CHAR_QUARTER_BIG_STRING_SIZE, &buffer_size)))
		goto end;
	if (RT_UNLIKELY(buffer[0] != _R('#')))
		goto end;
	if (RT_UNLIKELY(buffer[buffer_size]))
		goto end;
	if (RT_UNLIKELY(!rt_char_equals(&buffer[1], buffer_size - 1, expected, expected_size)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_n_add(const struct rt_large_n *large_n1, const struct rt_large_n *large_n2, rt_b overflow_expected, const rt_char *expected)
{
	struct rt_large_n value;
	rt_b returned;
	rt_s ret = RT_FAILED;

	returned = rt_large_n_add(large_n1, large_n2, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, expected)))
		goto end;

	/* Addition is commutative. */
	returned = rt_large_n_add(large_n2, large_n1, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, expected)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_n_add_n64(const struct rt_large_n *large_n1, rt_n64 n2, rt_b overflow_expected, const rt_char *expected)
{
	struct rt_large_n value;
	struct rt_large_n large_n2;
	rt_b returned;
	rt_s ret = RT_FAILED;

	returned = rt_large_n_add_n64(large_n1, n2, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, expected)))
		goto end;

	/* Must be consistent with rt_large_n_add. */
	rt_large_n_create(&large_n2, n2);
	returned = rt_large_n_add(large_n1, &large_n2, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, expected)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_n_sub(const struct rt_large_n *large_n1, const struct rt_large_n *large_n2, rt_b overflow_expected, const rt_char *expected)
{
	struct rt_large_n value;
	rt_b returned;
	rt_s ret = RT_FAILED;

	returned = rt_large_n_sub(large_n1, large_n2, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, expected)))
		goto end;

	if (!overflow_expected) {
		/* Adding back large_n2 must give large_n1. */
		if (RT_UNLIKELY(rt_large_n_add(&value, large_n2, &value)))
			goto end;

		if (RT_UNLIKELY(rt_large_n_compare(&value, large_n1)))
			goto end;
	}

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_n_sub_n64(const struct rt_large_n *large_n1, rt_n64 n2, rt_b overflow_expected, const rt_char *expected)
{
	struct rt_large_n value;
	struct rt_large_n large_n2;
	rt_b returned;
	rt_s ret = RT_FAILED;

	returned = rt_large_n_sub_n64(large_n1, n2, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, expected)))
		goto end;

	/* Must be consistent with rt_large_n_sub. */
	rt_large_n_create(&large_n2, n2);
	returned = rt_large_n_sub(large_n1, &large_n2, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, expected)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_n_mul(const struct rt_large_n *large_n1, const struct rt_large_n *large_n2, rt_b overflow_expected, const rt_char *expected)
{
	struct rt_large_n value;
	rt_b returned;
	rt_s ret = RT_FAILED;

	returned = rt_large_n_mul(large_n1, large_n2, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, expected)))
		goto end;

	/* Multiplication is commutative. */
	returned = rt_large_n_mul(large_n2, large_n1, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, expected)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_n_mul_n64(const struct rt_large_n *large_n1, rt_n64 n2, rt_b overflow_expected, const rt_char *expected)
{
	struct rt_large_n value;
	struct rt_large_n large_n2;
	rt_b returned;
	rt_s ret = RT_FAILED;

	returned = rt_large_n_mul_n64(large_n1, n2, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, expected)))
		goto end;

	/* Must be consistent with rt_large_n_mul. */
	rt_large_n_create(&large_n2, n2);
	returned = rt_large_n_mul(large_n1, &large_n2, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, expected)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_n_div_n64(const struct rt_large_n *large_n1, rt_n64 n2, rt_n64 expected_remainder, const rt_char *expected)
{
	struct rt_large_n value;
	struct rt_large_n large_n2;
	struct rt_large_n remainder;
	rt_n64 returned;
	rt_s ret = RT_FAILED;

	returned = rt_large_n_div_n64(large_n1, n2, &value);
	if (RT_UNLIKELY(returned != expected_remainder))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, expected)))
		goto end;

	/* Must be consistent with rt_large_n_div. */
	rt_large_n_create(&large_n2, n2);
	rt_large_n_div(large_n1, &large_n2, &value, &remainder);

	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, expected)))
		goto end;

	rt_large_n_create(&large_n2, expected_remainder);
	if (RT_UNLIKELY(rt_large_n_compare(&remainder, &large_n2)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_n_div(const struct rt_large_n *large_n1, const struct rt_large_n *large_n2, const rt_char *expected_quotient, const rt_char *expected_remainder)
{
	struct rt_large_n quotient;
	struct rt_large_n remainder;
	struct rt_large_n value;
	rt_s ret = RT_FAILED;

	rt_large_n_div(large_n1, large_n2, &quotient, &remainder);

	if (RT_UNLIKELY(!zz_test_large_n_check_result(&quotient, 10, expected_quotient)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_n_check_result(&remainder, 10, expected_remainder)))
		goto end;

	/* The magnitude of the remainder must be less than the magnitude of the divisor. */
	if (RT_UNLIKELY(rt_large_un_compare(&remainder.magnitude, &large_n2->magnitude) >= 0))
		goto end;

	/* The remainder is zero or has the sign of the dividend. */
	if (RT_UNLIKELY(!rt_large_n_is_zero(&remainder) && !RT_MEMORY_XNOR(rt_large_n_is_negative(&remainder), rt_large_n_is_negative(large_n1))))
		goto end;

	/* quotient * large_n2 + remainder must give large_n1, without wrapping. */
	if (RT_UNLIKELY(rt_large_n_mul(&quotient, large_n2, &value)))
		goto end;
	if (RT_UNLIKELY(rt_large_n_add(&value, &remainder, &value)))
		goto end;
	if (RT_UNLIKELY(rt_large_n_compare(&value, large_n1)))
		goto end;

	/* Without remainder. */
	rt_large_n_div(large_n1, large_n2, &value, RT_NULL);
	if (RT_UNLIKELY(rt_large_n_compare(&value, &quotient)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_n_create(void)
{
	struct rt_large_n value;
	struct rt_large_un magnitude;
	rt_s ret = RT_FAILED;

	rt_large_n_create(&value, 0);
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("0")))) goto end;
	rt_large_n_create(&value, 1);
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("1")))) goto end;
	rt_large_n_create(&value, -1);
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("-1")))) goto end;
	rt_large_n_create(&value, RT_TYPE_MAX_N64);
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("9223372036854775807")))) goto end;
	rt_large_n_create(&value, RT_TYPE_MIN_N64);
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("-9223372036854775808")))) goto end;
	if (RT_UNLIKELY(value.magnitude.limbs[0] != (rt_un64)1 << 63 || value.magnitude.limbs[1] || value.magnitude.limbs[2] || value.magnitude.limbs[3])) goto end;

	rt_large_un_create(&magnitude, 42);
	rt_large_n_create_from_large_un(&value, &magnitude, RT_TRUE);
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("-42")))) goto end;
	rt_large_n_create_from_large_un(&value, &magnitude, RT_FALSE);
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("42")))) goto end;

	/* Negative zero becomes zero. */
	rt_large_un_create(&magnitude, 0);
	rt_large_n_create_from_large_un(&value, &magnitude, RT_TRUE);
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("0")))) goto end;

	/* Magnitude of the structure itself. */
	rt_large_n_create(&value, -42);
	rt_large_n_create_from_large_un(&value, &value.magnitude, RT_FALSE);
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("42")))) goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_n_negate(const struct rt_large_n *large_n1, const struct rt_large_n *zero)
{
	struct rt_large_n value;
	rt_s ret = RT_FAILED;

	rt_large_n_negate(large_n1, &value);
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("-11111111111111111111111111111111111111111111111111111111111111111111111111111")))) goto end;

	rt_large_n_negate(&value, &value);
	if (RT_UNLIKELY(rt_large_n_compare(&value, large_n1))) goto end;

	rt_large_n_negate(zero, &value);
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("0")))) goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_n_append_failures(const struct rt_large_n *minus_max)
{
	rt_char buffer[RT_CHAR_QUARTER_BIG_STRING_SIZE];
	rt_un buffer_size;
	rt_s ret = RT_FAILED;

	/* Bad bases. */
	buffer_size = 0;
	if (RT_UNLIKELY(rt_char_append_large_n(minus_max, 1, buffer, RT_CHAR_QUARTER_BIG_STRING_SIZE, &buffer_size)))
		goto end;
	if (RT_UNLIKELY(buffer_size || buffer[0]))
		goto end;
	buffer_size = 0;
	if (RT_UNLIKELY(rt_char_append_large_n(minus_max, 37, buffer, RT_CHAR_QUARTER_BIG_STRING_SIZE, &buffer_size)))
		goto end;
	if (RT_UNLIKELY(buffer_size || buffer[0]))
		goto end;

	/* Prefix, minus sign, 78 digits and the zero terminating character do not fit in 80 characters. */
	buffer[0] = _R('#');
	buffer_size = 1;
	if (RT_UNLIKELY(rt_char_append_large_n(minus_max, 10, buffer, 80, &buffer_size)))
		goto end;
	/* The buffer size is not increased, the minus sign is removed. */
	if (RT_UNLIKELY(buffer_size != 1))
		goto end;
	if (RT_UNLIKELY(buffer[0] != _R('#') || buffer[1]))
		goto end;

	/* Not even room for the minus sign. */
	buffer_size = 0;
	if (RT_UNLIKELY(rt_char_append_large_n(minus_max, 10, buffer, 1, &buffer_size)))
		goto end;
	if (RT_UNLIKELY(buffer_size || buffer[0]))
		goto end;

	/* But minus sign, 78 digits and the zero terminating character fit in 80 characters. */
	buffer_size = 0;
	if (RT_UNLIKELY(!rt_char_append_large_n(minus_max, 10, buffer, 80, &buffer_size)))
		goto end;
	if (RT_UNLIKELY(buffer_size != 79))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_n_convert_failures(void)
{
	struct rt_large_n value;
	rt_s ret = RT_FAILED;

	rt_large_n_create(&value, 42);

	/* 2^256 does not fit. */
	if (RT_UNLIKELY(rt_char_convert_to_large_n(_R("-115792089237316195423570985008687907853269984665640564039457584007913129639936"), &value))) goto end;
	if (RT_UNLIKELY(rt_char_convert_to_large_n(_R("115792089237316195423570985008687907853269984665640564039457584007913129639936"), &value))) goto end;
	if (RT_UNLIKELY(rt_char_convert_to_large_n(_R("-"), &value))) goto end;
	if (RT_UNLIKELY(rt_char_convert_to_large_n(_R("--1"), &value))) goto end;
	if (RT_UNLIKELY(rt_char_convert_to_large_n(_R("-1-"), &value))) goto end;
	if (RT_UNLIKELY(rt_char_convert_to_large_n(_R("+1"), &value))) goto end;
	if (RT_UNLIKELY(rt_char_convert_to_large_n(_R(" -1"), &value))) goto end;
	if (RT_UNLIKELY(rt_char_convert_to_large_n(_R("- 1"), &value))) goto end;
	if (RT_UNLIKELY(rt_char_convert_to_large_n(_R("-12a"), &value))) goto end;
	if (RT_UNLIKELY(rt_char_convert_to_large_n_with_size(_R("-123"), 1, &value))) goto end;

	/* The result is not modified if the string is not empty. */
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("42")))) goto end;

	/* The result is set to zero if the string is empty. */
	if (RT_UNLIKELY(rt_char_convert_to_large_n(_R(""), &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("0")))) goto end;
	rt_large_n_create(&value, 42);
	if (RT_UNLIKELY(rt_char_convert_to_large_n_with_size(_R("-123"), 0, &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("0")))) goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_n_convert(void)
{
	struct rt_large_n value;
	rt_s ret = RT_FAILED;

	/* Negative zero gives zero. */
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("-0"), &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("0")))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("-000"), &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("0")))) goto end;

	/* Leading zeros after the minus sign, more than a chunk of 19 digits. */
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("-00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000042"), &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("-42")))) goto end;

	/* Only the 3 first characters. */
	if (RT_UNLIKELY(!rt_char_convert_to_large_n_with_size(_R("-12345"), 3, &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("-12")))) goto end;

	/* Other bases. */
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("-115792089237316195423570985008687907853269984665640564039457584007913129639935"), &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 16, _R("-FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 36, _R("-6DP5QCB22IM238NR3WVP0IC7Q99W035JMY2IW7I6N43D37JTOF")))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("-18446744073709551616"), &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 2, _R("-10000000000000000000000000000000000000000000000000000000000000000")))) goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_n_aliasing(const struct rt_large_n *minus_large_n1)
{
	struct rt_large_n value;
	struct rt_large_n divisor;
	rt_n64 remainder;
	rt_s ret = RT_FAILED;

	RT_MEMORY_COPY(minus_large_n1, &value, sizeof(value));
	if (RT_UNLIKELY(rt_large_n_add(&value, &value, &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("-22222222222222222222222222222222222222222222222222222222222222222222222222222")))) goto end;

	RT_MEMORY_COPY(minus_large_n1, &value, sizeof(value));
	if (RT_UNLIKELY(rt_large_n_mul_n64(&value, -7, &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("77777777777777777777777777777777777777777777777777777777777777777777777777777")))) goto end;

	remainder = rt_large_n_div_n64(&value, -7, &value);
	if (RT_UNLIKELY(remainder)) goto end;
	if (RT_UNLIKELY(rt_large_n_compare(&value, minus_large_n1))) goto end;

	if (RT_UNLIKELY(rt_large_n_add_n64(&value, 1, &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("-11111111111111111111111111111111111111111111111111111111111111111111111111110")))) goto end;

	if (RT_UNLIKELY(rt_large_n_sub_n64(&value, 1, &value))) goto end;
	if (RT_UNLIKELY(rt_large_n_compare(&value, minus_large_n1))) goto end;

	RT_MEMORY_COPY(minus_large_n1, &value, sizeof(value));
	if (RT_UNLIKELY(rt_large_n_sub(&value, &value, &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("0")))) goto end;

	RT_MEMORY_COPY(minus_large_n1, &value, sizeof(value));
	if (RT_UNLIKELY(!rt_large_n_mul(&value, &value, &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("89407712366691512567395281141130726918625900778651451548178064626666756982961")))) goto end;

	/* Quotient in the dividend, remainder in the divisor. */
	if (RT_UNLIKELY(rt_large_n_mul_n64(minus_large_n1, 7, &value))) goto end;
	if (RT_UNLIKELY(rt_large_n_mul_n64(minus_large_n1, -2, &divisor))) goto end;
	rt_large_n_div(&value, &divisor, &value, &divisor);
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("-3")))) goto end;
	if (RT_UNLIKELY(rt_large_n_compare(&divisor, minus_large_n1))) goto end;

	/* Quotient in the divisor, remainder in the dividend. */
	if (RT_UNLIKELY(rt_large_n_mul_n64(minus_large_n1, 7, &value))) goto end;
	if (RT_UNLIKELY(rt_large_n_mul_n64(minus_large_n1, -2, &divisor))) goto end;
	rt_large_n_div(&value, &divisor, &divisor, &value);
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&divisor, 10, _R("-3")))) goto end;
	if (RT_UNLIKELY(rt_large_n_compare(&value, minus_large_n1))) goto end;

	/* Dividend is the divisor. */
	RT_MEMORY_COPY(minus_large_n1, &value, sizeof(value));
	rt_large_n_div(&value, &value, &value, &divisor);
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&value, 10, _R("1")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_check_result(&divisor, 10, _R("0")))) goto end;

	ret = RT_OK;
end:
	return ret;
}

rt_s zz_test_large_n(void)
{
	struct rt_large_n large_n1;
	struct rt_large_n minus_large_n1;
	struct rt_large_n large_n2;
	struct rt_large_n minus_large_n2;
	struct rt_large_n two_64;
	struct rt_large_n two_128;
	struct rt_large_n minus_two_128;
	struct rt_large_n two_128_minus_one;
	struct rt_large_n minus_two_128_plus_one;
	struct rt_large_n max;
	struct rt_large_n minus_max;
	struct rt_large_n zero;
	struct rt_large_n one;
	struct rt_large_n minus_one;
	struct rt_large_n two;
	struct rt_large_n minus_two;
	rt_s ret = RT_FAILED;

	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("11111111111111111111111111111111111111111111111111111111111111111111111111111"), &large_n1))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("-11111111111111111111111111111111111111111111111111111111111111111111111111111"), &minus_large_n1))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("22222222222222222222222222222222222222222222222222222222222222222222222222222"), &large_n2))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("-22222222222222222222222222222222222222222222222222222222222222222222222222222"), &minus_large_n2))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("18446744073709551616"), &two_64))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("340282366920938463463374607431768211456"), &two_128))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("-340282366920938463463374607431768211456"), &minus_two_128))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("340282366920938463463374607431768211455"), &two_128_minus_one))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("-340282366920938463463374607431768211457"), &minus_two_128_plus_one))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("115792089237316195423570985008687907853269984665640564039457584007913129639935"), &max))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("-115792089237316195423570985008687907853269984665640564039457584007913129639935"), &minus_max))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("0"), &zero))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("1"), &one))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("-1"), &minus_one))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("2"), &two))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_n(_R("-2"), &minus_two))) goto end;

	/* -max < -large_n2 < -large_n1 < -1 < 0 < 1 < large_n1 < large_n2 < max. */
	if (RT_UNLIKELY(rt_large_n_compare(&minus_large_n1, &minus_large_n1))) goto end;
	if (RT_UNLIKELY(rt_large_n_compare(&minus_max, &minus_large_n2) >= 0)) goto end;
	if (RT_UNLIKELY(rt_large_n_compare(&minus_large_n2, &minus_large_n1) >= 0)) goto end;
	if (RT_UNLIKELY(rt_large_n_compare(&minus_large_n1, &minus_one) >= 0)) goto end;
	if (RT_UNLIKELY(rt_large_n_compare(&minus_one, &zero) >= 0)) goto end;
	if (RT_UNLIKELY(rt_large_n_compare(&zero, &one) >= 0)) goto end;
	if (RT_UNLIKELY(rt_large_n_compare(&one, &large_n1) >= 0)) goto end;
	if (RT_UNLIKELY(rt_large_n_compare(&large_n1, &large_n2) >= 0)) goto end;
	if (RT_UNLIKELY(rt_large_n_compare(&large_n2, &max) >= 0)) goto end;
	if (RT_UNLIKELY(rt_large_n_compare(&max, &minus_max) <= 0)) goto end;
	if (RT_UNLIKELY(rt_large_n_compare(&minus_large_n1, &minus_large_n2) <= 0)) goto end;
	if (RT_UNLIKELY(rt_large_n_compare(&zero, &minus_one) <= 0)) goto end;

	if (RT_UNLIKELY(!rt_large_n_is_zero(&zero))) goto end;
	if (RT_UNLIKELY(rt_large_n_is_zero(&minus_one))) goto end;
	if (RT_UNLIKELY(rt_large_n_is_negative(&zero))) goto end;
	if (RT_UNLIKELY(rt_large_n_is_negative(&one))) goto end;
	if (RT_UNLIKELY(!rt_large_n_is_negative(&minus_one))) goto end;
	if (RT_UNLIKELY(!rt_large_n_is_negative(&minus_max))) goto end;

	if (RT_UNLIKELY(!zz_test_large_n_create())) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_negate(&large_n1, &zero))) goto end;

	if (RT_UNLIKELY(!zz_test_large_n_add_n64(&minus_one, 1, RT_FALSE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add_n64(&zero, RT_TYPE_MIN_N64, RT_FALSE, _R("-9223372036854775808")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add_n64(&zero, RT_TYPE_MAX_N64, RT_FALSE, _R("9223372036854775807")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add_n64(&two_64, RT_TYPE_MIN_N64, RT_FALSE, _R("9223372036854775808")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add_n64(&minus_large_n1, RT_TYPE_MIN_N64, RT_FALSE, _R("-11111111111111111111111111111111111111111111111111111111120334483147965886919")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add_n64(&minus_max, -1, RT_TRUE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add_n64(&max, 1, RT_TRUE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add_n64(&max, RT_TYPE_MIN_N64, RT_FALSE, _R("115792089237316195423570985008687907853269984665640564039448360635876274864127")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add_n64(&minus_max, RT_TYPE_MAX_N64, RT_FALSE, _R("-115792089237316195423570985008687907853269984665640564039448360635876274864128")))) goto end;

	if (RT_UNLIKELY(!zz_test_large_n_sub_n64(&zero, RT_TYPE_MIN_N64, RT_FALSE, _R("9223372036854775808")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub_n64(&minus_one, RT_TYPE_MAX_N64, RT_FALSE, _R("-9223372036854775808")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub_n64(&one, 1, RT_FALSE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub_n64(&minus_one, -1, RT_FALSE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub_n64(&two_64, RT_TYPE_MIN_N64, RT_FALSE, _R("27670116110564327424")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub_n64(&minus_max, 1, RT_TRUE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub_n64(&max, -1, RT_TRUE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub_n64(&max, RT_TYPE_MIN_N64, RT_TRUE, _R("9223372036854775807")))) goto end;

	if (RT_UNLIKELY(!zz_test_large_n_mul_n64(&minus_large_n1, -7, RT_FALSE, _R("77777777777777777777777777777777777777777777777777777777777777777777777777777")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_mul_n64(&large_n1, RT_TYPE_MIN_N64, RT_TRUE, _R("-1857845330848929355504796862523436905857478732666754629530495071606064283648")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_mul_n64(&minus_large_n1, 0, RT_FALSE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_mul_n64(&max, -1, RT_FALSE, _R("-115792089237316195423570985008687907853269984665640564039457584007913129639935")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_mul_n64(&minus_max, -1, RT_FALSE, _R("115792089237316195423570985008687907853269984665640564039457584007913129639935")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_mul_n64(&max, -2, RT_TRUE, _R("-115792089237316195423570985008687907853269984665640564039457584007913129639934")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_mul_n64(&two_128, RT_TYPE_MIN_N64, RT_FALSE, _R("-3138550867693340381917894711603833208051177722232017256448")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_mul_n64(&minus_two_128, RT_TYPE_MAX_N64, RT_FALSE, _R("-3138550867693340381577612344682894744587803114800249044992")))) goto end;

	if (RT_UNLIKELY(!zz_test_large_n_div_n64(&large_n1, 7, 2, _R("1587301587301587301587301587301587301587301587301587301587301587301587301587")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div_n64(&large_n1, -7, 2, _R("-1587301587301587301587301587301587301587301587301587301587301587301587301587")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div_n64(&minus_large_n1, 7, -2, _R("-1587301587301587301587301587301587301587301587301587301587301587301587301587")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div_n64(&minus_large_n1, -7, -2, _R("1587301587301587301587301587301587301587301587301587301587301587301587301587")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div_n64(&minus_one, 7, -1, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div_n64(&one, -7, 1, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div_n64(&zero, -7, 0, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div_n64(&max, RT_TYPE_MIN_N64, RT_TYPE_MAX_N64, _R("-12554203470773361527671578846415332832204710888928069025791")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div_n64(&minus_max, RT_TYPE_MIN_N64, -9223372036854775807ll, _R("12554203470773361527671578846415332832204710888928069025791")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div_n64(&minus_max, RT_TYPE_MAX_N64, -15, _R("-12554203470773361529032708314099086686205783271244818284560")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div_n64(&minus_max, -1, 0, _R("115792089237316195423570985008687907853269984665640564039457584007913129639935")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div_n64(&two_64, RT_TYPE_MIN_N64, 0, _R("-2")))) goto end;

	if (RT_UNLIKELY(!zz_test_large_n_add(&large_n1, &large_n2, RT_FALSE, _R("33333333333333333333333333333333333333333333333333333333333333333333333333333")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add(&large_n1, &minus_large_n2, RT_FALSE, _R("-11111111111111111111111111111111111111111111111111111111111111111111111111111")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add(&minus_large_n1, &large_n2, RT_FALSE, _R("11111111111111111111111111111111111111111111111111111111111111111111111111111")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add(&minus_large_n1, &minus_large_n2, RT_FALSE, _R("-33333333333333333333333333333333333333333333333333333333333333333333333333333")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add(&large_n1, &minus_large_n1, RT_FALSE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add(&zero, &zero, RT_FALSE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add(&max, &minus_max, RT_FALSE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add(&minus_one, &one, RT_FALSE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add(&max, &one, RT_TRUE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add(&minus_max, &minus_one, RT_TRUE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add(&minus_max, &minus_two, RT_TRUE, _R("-1")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add(&max, &max, RT_TRUE, _R("115792089237316195423570985008687907853269984665640564039457584007913129639934")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_add(&minus_two_128, &two_64, RT_FALSE, _R("-340282366920938463444927863358058659840")))) goto end;

	if (RT_UNLIKELY(!zz_test_large_n_sub(&large_n2, &large_n1, RT_FALSE, _R("11111111111111111111111111111111111111111111111111111111111111111111111111111")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub(&large_n1, &large_n2, RT_FALSE, _R("-11111111111111111111111111111111111111111111111111111111111111111111111111111")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub(&large_n1, &minus_large_n2, RT_FALSE, _R("33333333333333333333333333333333333333333333333333333333333333333333333333333")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub(&minus_large_n1, &large_n2, RT_FALSE, _R("-33333333333333333333333333333333333333333333333333333333333333333333333333333")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub(&minus_large_n1, &minus_large_n2, RT_FALSE, _R("11111111111111111111111111111111111111111111111111111111111111111111111111111")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub(&minus_large_n2, &minus_large_n1, RT_FALSE, _R("-11111111111111111111111111111111111111111111111111111111111111111111111111111")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub(&zero, &zero, RT_FALSE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub(&minus_one, &minus_one, RT_FALSE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub(&zero, &max, RT_FALSE, _R("-115792089237316195423570985008687907853269984665640564039457584007913129639935")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub(&zero, &minus_max, RT_FALSE, _R("115792089237316195423570985008687907853269984665640564039457584007913129639935")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub(&max, &minus_one, RT_TRUE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub(&minus_max, &one, RT_TRUE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub(&minus_max, &two, RT_TRUE, _R("-1")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_sub(&minus_max, &max, RT_TRUE, _R("-115792089237316195423570985008687907853269984665640564039457584007913129639934")))) goto end;

	if (RT_UNLIKELY(!zz_test_large_n_mul(&large_n1, &minus_one, RT_FALSE, _R("-11111111111111111111111111111111111111111111111111111111111111111111111111111")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_mul(&minus_large_n1, &minus_one, RT_FALSE, _R("11111111111111111111111111111111111111111111111111111111111111111111111111111")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_mul(&minus_large_n1, &zero, RT_FALSE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_mul(&zero, &minus_max, RT_FALSE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_mul(&large_n1, &large_n2, RT_TRUE, _R("63023335496066829711219577273573545983981816891662339056898545245420384325986")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_mul(&minus_large_n1, &large_n2, RT_TRUE, _R("-63023335496066829711219577273573545983981816891662339056898545245420384325986")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_mul(&minus_large_n1, &minus_large_n2, RT_TRUE, _R("63023335496066829711219577273573545983981816891662339056898545245420384325986")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_mul(&minus_two_128, &two_128, RT_TRUE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_mul(&minus_two_128, &minus_two_128, RT_TRUE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_mul(&two_128_minus_one, &minus_two_128_plus_one, RT_FALSE, _R("-115792089237316195423570985008687907853269984665640564039457584007913129639935")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_mul(&minus_max, &minus_max, RT_TRUE, _R("1")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_mul(&max, &minus_two, RT_TRUE, _R("-115792089237316195423570985008687907853269984665640564039457584007913129639934")))) goto end;

	if (RT_UNLIKELY(!zz_test_large_n_div(&large_n2, &large_n1, _R("2"), _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div(&minus_large_n2, &large_n1, _R("-2"), _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div(&large_n2, &minus_large_n1, _R("-2"), _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div(&minus_large_n2, &minus_large_n1, _R("2"), _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div(&large_n1, &minus_large_n2, _R("0"), _R("11111111111111111111111111111111111111111111111111111111111111111111111111111")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div(&minus_large_n1, &large_n2, _R("0"), _R("-11111111111111111111111111111111111111111111111111111111111111111111111111111")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div(&minus_max, &large_n1, _R("-10"), _R("-4680978126205084312459873897576796742158873554529452928346472896802018528825")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div(&max, &minus_large_n1, _R("-10"), _R("4680978126205084312459873897576796742158873554529452928346472896802018528825")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div(&minus_max, &minus_large_n1, _R("10"), _R("-4680978126205084312459873897576796742158873554529452928346472896802018528825")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div(&minus_max, &two_64, _R("-6277101735386680763835789423207666416102355444464034512895"), _R("-18446744073709551615")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div(&minus_max, &minus_two_128_plus_one, _R("340282366920938463463374607431768211455"), _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div(&minus_max, &minus_max, _R("1"), _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div(&minus_one, &two, _R("0"), _R("-1")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div(&one, &minus_two, _R("0"), _R("1")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_div(&zero, &minus_max, _R("0"), _R("0")))) goto end;

	if (RT_UNLIKELY(!zz_test_large_n_append_failures(&minus_max))) goto end;

	if (RT_UNLIKELY(!zz_test_large_n_convert())) goto end;
	if (RT_UNLIKELY(!zz_test_large_n_convert_failures())) goto end;

	if (RT_UNLIKELY(!zz_test_large_n_aliasing(&minus_large_n1))) goto end;

	ret = RT_OK;
end:
	return ret;
}
