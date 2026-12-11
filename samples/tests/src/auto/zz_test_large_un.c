#include <rpr.h>

/**
 * <tt>expected</tt> is in base <tt>base</tt>.<br>
 * The conversion from string is only checked in base 10.
 */
static rt_s zz_test_large_un_check_result(const struct rt_large_un *value, rt_un base, const rt_char *expected)
{
	struct rt_large_un expected_value;
	rt_char buffer[RT_CHAR_QUARTER_BIG_STRING_SIZE];
	rt_un buffer_size;
	rt_un expected_size;
	rt_s ret = RT_FAILED;

	expected_size = rt_char_get_size(expected);

	if (base == 10) {
		if (RT_UNLIKELY(!rt_char_convert_to_large_un(expected, &expected_value)))
			goto end;

		if (RT_UNLIKELY(rt_large_un_compare(value, &expected_value)))
			goto end;
	}

	/* Without prefix. */
	buffer_size = 0;
	if (RT_UNLIKELY(!rt_char_append_large_un(value, base, buffer, RT_CHAR_QUARTER_BIG_STRING_SIZE, &buffer_size)))
		goto end;
	if (RT_UNLIKELY(buffer[buffer_size]))
		goto end;
	if (RT_UNLIKELY(!rt_char_equals(buffer, buffer_size, expected, expected_size)))
		goto end;

	/* With prefix, which must be kept. */
	buffer[0] = _R('#');
	buffer_size = 1;
	if (RT_UNLIKELY(!rt_char_append_large_un(value, base, buffer, RT_CHAR_QUARTER_BIG_STRING_SIZE, &buffer_size)))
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

static rt_s zz_test_large_un_add(const struct rt_large_un *large_un1, const struct rt_large_un *large_un2, rt_b overflow_expected, const rt_char *expected)
{
	struct rt_large_un value;
	rt_b returned;
	rt_s ret = RT_FAILED;

	returned = rt_large_un_add(large_un1, large_un2, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_un_check_result(&value, 10, expected)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_un_add_un64(const struct rt_large_un *large_un1, rt_un64 un2, rt_b overflow_expected, const rt_char *expected)
{
	struct rt_large_un value;
	rt_b returned;
	rt_s ret = RT_FAILED;

	returned = rt_large_un_add_un64(large_un1, un2, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_un_check_result(&value, 10, expected)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_un_sub(const struct rt_large_un *large_un1, const struct rt_large_un *large_un2, rt_b overflow_expected, const rt_char *expected)
{
	struct rt_large_un value;
	rt_b returned;
	rt_s ret = RT_FAILED;

	returned = rt_large_un_sub(large_un1, large_un2, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_un_check_result(&value, 10, expected)))
		goto end;

	/* Adding back large_un2 must give large_un1, with the same wrapping. */
	returned = rt_large_un_add(&value, large_un2, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(rt_large_un_compare(&value, large_un1)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_un_sub_un64(const struct rt_large_un *large_un1, rt_un64 un2, rt_b overflow_expected, const rt_char *expected)
{
	struct rt_large_un value;
	rt_b returned;
	rt_s ret = RT_FAILED;

	returned = rt_large_un_sub_un64(large_un1, un2, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_un_check_result(&value, 10, expected)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_un_mul(const struct rt_large_un *large_un1, const struct rt_large_un *large_un2, rt_b overflow_expected, const rt_char *expected)
{
	struct rt_large_un value;
	rt_b returned;
	rt_s ret = RT_FAILED;

	returned = rt_large_un_mul(large_un1, large_un2, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_un_check_result(&value, 10, expected)))
		goto end;

	/* Multiplication is commutative. */
	returned = rt_large_un_mul(large_un2, large_un1, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_un_check_result(&value, 10, expected)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_un_mul_un64(const struct rt_large_un *large_un1, rt_un64 un2, rt_b overflow_expected, const rt_char *expected)
{
	struct rt_large_un value;
	rt_b returned;
	rt_s ret = RT_FAILED;

	returned = rt_large_un_mul_un64(large_un1, un2, &value);
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(returned, overflow_expected)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_un_check_result(&value, 10, expected)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_un_div_un64(const struct rt_large_un *large_un1, rt_un64 un2, rt_un64 expected_remainder, const rt_char *expected)
{
	struct rt_large_un value;
	rt_un64 remainder;
	rt_s ret = RT_FAILED;

	remainder = rt_large_un_div_un64(large_un1, un2, &value);
	if (RT_UNLIKELY(remainder != expected_remainder))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_un_check_result(&value, 10, expected)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_un_div(const struct rt_large_un *large_un1, const struct rt_large_un *large_un2, const rt_char *expected_quotient, const rt_char *expected_remainder)
{
	struct rt_large_un quotient;
	struct rt_large_un remainder;
	struct rt_large_un value;
	rt_s ret = RT_FAILED;

	rt_large_un_div(large_un1, large_un2, &quotient, &remainder);

	if (RT_UNLIKELY(!zz_test_large_un_check_result(&quotient, 10, expected_quotient)))
		goto end;

	if (RT_UNLIKELY(!zz_test_large_un_check_result(&remainder, 10, expected_remainder)))
		goto end;

	/* The remainder must be less than the divisor. */
	if (RT_UNLIKELY(rt_large_un_compare(&remainder, large_un2) >= 0))
		goto end;

	/* quotient * large_un2 + remainder must give large_un1, without wrapping. */
	if (RT_UNLIKELY(rt_large_un_mul(&quotient, large_un2, &value)))
		goto end;
	if (RT_UNLIKELY(rt_large_un_add(&value, &remainder, &value)))
		goto end;
	if (RT_UNLIKELY(rt_large_un_compare(&value, large_un1)))
		goto end;

	/* Without remainder. */
	rt_large_un_div(large_un1, large_un2, &value, RT_NULL);
	if (RT_UNLIKELY(rt_large_un_compare(&value, &quotient)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_un_append_failures(const struct rt_large_un *max)
{
	rt_char buffer[RT_CHAR_QUARTER_BIG_STRING_SIZE];
	rt_un buffer_size;
	rt_s ret = RT_FAILED;

	/* Bad bases. */
	buffer_size = 0;
	if (RT_UNLIKELY(rt_char_append_large_un(max, 1, buffer, RT_CHAR_QUARTER_BIG_STRING_SIZE, &buffer_size)))
		goto end;
	buffer_size = 0;
	if (RT_UNLIKELY(rt_char_append_large_un(max, 37, buffer, RT_CHAR_QUARTER_BIG_STRING_SIZE, &buffer_size)))
		goto end;

	/* 78 digits plus the zero terminating character do not fit in 78 characters. */
	buffer_size = 0;
	if (RT_UNLIKELY(rt_char_append_large_un(max, 10, buffer, 78, &buffer_size)))
		goto end;
	if (RT_UNLIKELY(buffer_size >= 78))
		goto end;
	if (RT_UNLIKELY(buffer[buffer_size]))
		goto end;

	/* But they fit in 79 characters. */
	buffer_size = 0;
	if (RT_UNLIKELY(!rt_char_append_large_un(max, 10, buffer, 79, &buffer_size)))
		goto end;
	if (RT_UNLIKELY(buffer_size != 78))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_un_convert_failures(void)
{
	struct rt_large_un value;
	rt_s ret = RT_FAILED;

	/* 2^256 does not fit. */
	if (RT_UNLIKELY(rt_char_convert_to_large_un(_R("115792089237316195423570985008687907853269984665640564039457584007913129639936"), &value))) goto end;
	/* 79 digits. */
	if (RT_UNLIKELY(rt_char_convert_to_large_un(_R("1000000000000000000000000000000000000000000000000000000000000000000000000000000"), &value))) goto end;
	if (RT_UNLIKELY(rt_char_convert_to_large_un(_R(""), &value))) goto end;
	if (RT_UNLIKELY(rt_char_convert_to_large_un(_R("12a"), &value))) goto end;
	if (RT_UNLIKELY(rt_char_convert_to_large_un(_R("-1"), &value))) goto end;
	if (RT_UNLIKELY(rt_char_convert_to_large_un(_R(" 1"), &value))) goto end;
	if (RT_UNLIKELY(rt_char_convert_to_large_un_with_size(_R("123"), 0, &value))) goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_un_convert(void)
{
	struct rt_large_un value;
	rt_s ret = RT_FAILED;

	/* Many leading zeros, more than a chunk of 19 digits. */
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000042"), &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_check_result(&value, 10, _R("42")))) goto end;

	/* Only the 3 first characters. */
	if (RT_UNLIKELY(!rt_char_convert_to_large_un_with_size(_R("12345"), 3, &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_check_result(&value, 10, _R("123")))) goto end;

	/* Exactly 19 and 20 digits, around the chunk boundary. */
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("9999999999999999999"), &value))) goto end;
	if (RT_UNLIKELY(value.limbs[0] != 9999999999999999999ull || value.limbs[1])) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("10000000000000000000"), &value))) goto end;
	if (RT_UNLIKELY(value.limbs[0] != 10000000000000000000ull || value.limbs[1])) goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_large_un_aliasing(const struct rt_large_un *large_un1)
{
	struct rt_large_un value;
	struct rt_large_un divisor;
	rt_un64 remainder;
	rt_s ret = RT_FAILED;

	RT_MEMORY_COPY(large_un1, &value, sizeof(value));
	if (RT_UNLIKELY(rt_large_un_add(&value, &value, &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_check_result(&value, 10, _R("22222222222222222222222222222222222222222222222222222222222222222222222222222")))) goto end;

	RT_MEMORY_COPY(large_un1, &value, sizeof(value));
	if (RT_UNLIKELY(rt_large_un_mul_un64(&value, 7, &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_check_result(&value, 10, _R("77777777777777777777777777777777777777777777777777777777777777777777777777777")))) goto end;

	remainder = rt_large_un_div_un64(&value, 7, &value);
	if (RT_UNLIKELY(remainder)) goto end;
	if (RT_UNLIKELY(rt_large_un_compare(&value, large_un1))) goto end;

	if (RT_UNLIKELY(rt_large_un_add_un64(&value, 1, &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_check_result(&value, 10, _R("11111111111111111111111111111111111111111111111111111111111111111111111111112")))) goto end;

	if (RT_UNLIKELY(rt_large_un_sub_un64(&value, 1, &value))) goto end;
	if (RT_UNLIKELY(rt_large_un_compare(&value, large_un1))) goto end;

	if (RT_UNLIKELY(rt_large_un_add(large_un1, large_un1, &value))) goto end;
	if (RT_UNLIKELY(!rt_large_un_sub(large_un1, &value, &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_check_result(&value, 10, _R("104680978126205084312459873897576796742158873554529452928346472896802018528825")))) goto end;

	RT_MEMORY_COPY(large_un1, &value, sizeof(value));
	if (RT_UNLIKELY(rt_large_un_sub(&value, &value, &value))) goto end;
	if (RT_UNLIKELY(!rt_large_un_is_zero(&value))) goto end;

	RT_MEMORY_COPY(large_un1, &value, sizeof(value));
	if (RT_UNLIKELY(!rt_large_un_mul(&value, &value, &value))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_check_result(&value, 10, _R("89407712366691512567395281141130726918625900778651451548178064626666756982961")))) goto end;

	/* Quotient in the dividend, remainder in the divisor. */
	if (RT_UNLIKELY(rt_large_un_mul_un64(large_un1, 7, &value))) goto end;
	if (RT_UNLIKELY(rt_large_un_add(large_un1, large_un1, &divisor))) goto end;
	rt_large_un_div(&value, &divisor, &value, &divisor);
	if (RT_UNLIKELY(!zz_test_large_un_check_result(&value, 10, _R("3")))) goto end;
	if (RT_UNLIKELY(rt_large_un_compare(&divisor, large_un1))) goto end;

	/* Quotient in the divisor, remainder in the dividend. */
	if (RT_UNLIKELY(rt_large_un_mul_un64(large_un1, 7, &value))) goto end;
	if (RT_UNLIKELY(rt_large_un_add(large_un1, large_un1, &divisor))) goto end;
	rt_large_un_div(&value, &divisor, &divisor, &value);
	if (RT_UNLIKELY(!zz_test_large_un_check_result(&divisor, 10, _R("3")))) goto end;
	if (RT_UNLIKELY(rt_large_un_compare(&value, large_un1))) goto end;

	/* Dividend is the divisor. */
	RT_MEMORY_COPY(large_un1, &value, sizeof(value));
	rt_large_un_div(&value, &value, &value, &divisor);
	if (RT_UNLIKELY(!zz_test_large_un_check_result(&value, 10, _R("1")))) goto end;
	if (RT_UNLIKELY(!rt_large_un_is_zero(&divisor))) goto end;

	ret = RT_OK;
end:
	return ret;
}

rt_s zz_test_large_un(void)
{
	struct rt_large_un large_un1;
	struct rt_large_un large_un2;
	struct rt_large_un large_un3;
	struct rt_large_un large_un4;
	struct rt_large_un large_un5;
	struct rt_large_un large_un6;
	struct rt_large_un large_un7;
	struct rt_large_un large_un8;
	struct rt_large_un large_un9;
	struct rt_large_un large_un10;
	struct rt_large_un large_un11;
	struct rt_large_un large_un12;
	struct rt_large_un large_un13;
	struct rt_large_un zero;
	struct rt_large_un one;
	struct rt_large_un two;
	struct rt_large_un max;
	struct rt_large_un value;
	rt_s ret = RT_FAILED;

	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("11111111111111111111111111111111111111111111111111111111111111111111111111111"), &large_un1))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("22222222222222222222222222222222222222222222222222222222222222222222222222222"), &large_un2))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("18446744073709551616"), &large_un3))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("18446744073709551615"), &large_un4))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("6277101735386680763835789423207666416102355444464034512895"), &large_un5))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("340282366920938463463374607431768211456"), &large_un6))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("57896044618658097711785492504343953926634992332820282019728792003956564819968"), &large_un7))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("340282366920938463463374607431768211455"), &large_un8))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("340282366920938463463374607431768211457"), &large_un9))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("6277101735386680763835789423207666416102355444464034512896"), &large_un10))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("340282366920938463481821351505477763072"), &large_un11))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("91327925080459804979378891330513925781854781609735877990187198567925989501833"), &large_un12))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("340282366920938463460560256648093325386"), &large_un13))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("0"), &zero))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("1"), &one))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("2"), &two))) goto end;
	if (RT_UNLIKELY(!rt_char_convert_to_large_un(_R("115792089237316195423570985008687907853269984665640564039457584007913129639935"), &max))) goto end;

	if (RT_UNLIKELY(rt_large_un_compare(&large_un1, &large_un1))) goto end;
	if (RT_UNLIKELY(rt_large_un_compare(&large_un1, &large_un2) >= 0)) goto end;
	if (RT_UNLIKELY(rt_large_un_compare(&large_un2, &large_un1) <= 0)) goto end;
	if (RT_UNLIKELY(rt_large_un_compare(&large_un4, &large_un3) >= 0)) goto end;
	if (RT_UNLIKELY(rt_large_un_compare(&zero, &one) >= 0)) goto end;
	if (RT_UNLIKELY(rt_large_un_compare(&max, &large_un1) <= 0)) goto end;

	if (RT_UNLIKELY(rt_large_un_is_zero(&one))) goto end;
	if (RT_UNLIKELY(!rt_large_un_is_zero(&zero))) goto end;

	rt_large_un_create(&value, 0);
	if (RT_UNLIKELY(rt_large_un_compare(&value, &zero))) goto end;
	rt_large_un_create(&value, 1);
	if (RT_UNLIKELY(rt_large_un_compare(&value, &one))) goto end;
	rt_large_un_create(&value, RT_TYPE_MAX_UN64);
	if (RT_UNLIKELY(rt_large_un_compare(&value, &large_un4))) goto end;

	if (RT_UNLIKELY(large_un3.limbs[0])) goto end;
	if (RT_UNLIKELY(large_un3.limbs[1] != 1)) goto end;
	if (RT_UNLIKELY(large_un3.limbs[2])) goto end;
	if (RT_UNLIKELY(large_un3.limbs[3])) goto end;

	if (RT_UNLIKELY(large_un4.limbs[0] != RT_TYPE_MAX_UN64)) goto end;
	if (RT_UNLIKELY(large_un4.limbs[1])) goto end;
	if (RT_UNLIKELY(large_un4.limbs[2])) goto end;
	if (RT_UNLIKELY(large_un4.limbs[3])) goto end;

	if (RT_UNLIKELY(max.limbs[0] != RT_TYPE_MAX_UN64)) goto end;
	if (RT_UNLIKELY(max.limbs[1] != RT_TYPE_MAX_UN64)) goto end;
	if (RT_UNLIKELY(max.limbs[2] != RT_TYPE_MAX_UN64)) goto end;
	if (RT_UNLIKELY(max.limbs[3] != RT_TYPE_MAX_UN64)) goto end;

	if (RT_UNLIKELY(!zz_test_large_un_add_un64(&large_un4, 1, RT_FALSE, _R("18446744073709551616")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_add_un64(&max, RT_TYPE_MAX_UN64, RT_TRUE, _R("18446744073709551614")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_add_un64(&zero, 0, RT_FALSE, _R("0")))) goto end;

	if (RT_UNLIKELY(!zz_test_large_un_sub_un64(&large_un6, 1, RT_FALSE, _R("340282366920938463463374607431768211455")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_sub_un64(&large_un3, RT_TYPE_MAX_UN64, RT_FALSE, _R("1")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_sub_un64(&large_un4, RT_TYPE_MAX_UN64, RT_FALSE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_sub_un64(&zero, 1, RT_TRUE, _R("115792089237316195423570985008687907853269984665640564039457584007913129639935")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_sub_un64(&one, 2, RT_TRUE, _R("115792089237316195423570985008687907853269984665640564039457584007913129639935")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_sub_un64(&zero, 0, RT_FALSE, _R("0")))) goto end;

	if (RT_UNLIKELY(!zz_test_large_un_mul_un64(&large_un3, RT_TYPE_MAX_UN64, RT_FALSE, _R("340282366920938463444927863358058659840")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_mul_un64(&max, 2, RT_TRUE, _R("115792089237316195423570985008687907853269984665640564039457584007913129639934")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_mul_un64(&max, 0, RT_FALSE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_mul_un64(&max, 1, RT_FALSE, _R("115792089237316195423570985008687907853269984665640564039457584007913129639935")))) goto end;

	if (RT_UNLIKELY(!zz_test_large_un_div_un64(&max, 10, 5, _R("11579208923731619542357098500868790785326998466564056403945758400791312963993")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_div_un64(&large_un1, RT_TYPE_MAX_UN64, 5777540793985962206ull, _R("602334540269724685592348621339475603793002367046320660247")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_div_un64(&max, 1, 0, _R("115792089237316195423570985008687907853269984665640564039457584007913129639935")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_div_un64(&zero, 7, 0, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_div_un64(&one, 7, 1, _R("0")))) goto end;

	if (RT_UNLIKELY(!zz_test_large_un_add(&large_un1, &large_un2, RT_FALSE, _R("33333333333333333333333333333333333333333333333333333333333333333333333333333")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_add(&zero, &zero, RT_FALSE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_add(&large_un4, &one, RT_FALSE, _R("18446744073709551616")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_add(&max, &zero, RT_FALSE, _R("115792089237316195423570985008687907853269984665640564039457584007913129639935")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_add(&max, &one, RT_TRUE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_add(&large_un5, &one, RT_FALSE, _R("6277101735386680763835789423207666416102355444464034512896")))) goto end;

	if (RT_UNLIKELY(!zz_test_large_un_sub(&large_un2, &large_un1, RT_FALSE, _R("11111111111111111111111111111111111111111111111111111111111111111111111111111")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_sub(&large_un1, &large_un2, RT_TRUE, _R("104680978126205084312459873897576796742158873554529452928346472896802018528825")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_sub(&large_un3, &one, RT_FALSE, _R("18446744073709551615")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_sub(&large_un6, &one, RT_FALSE, _R("340282366920938463463374607431768211455")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_sub(&large_un6, &large_un4, RT_FALSE, _R("340282366920938463444927863358058659841")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_sub(&zero, &one, RT_TRUE, _R("115792089237316195423570985008687907853269984665640564039457584007913129639935")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_sub(&zero, &max, RT_TRUE, _R("1")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_sub(&max, &max, RT_FALSE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_sub(&max, &zero, RT_FALSE, _R("115792089237316195423570985008687907853269984665640564039457584007913129639935")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_sub(&zero, &zero, RT_FALSE, _R("0")))) goto end;

	if (RT_UNLIKELY(!zz_test_large_un_mul(&large_un3, &large_un3, RT_FALSE, _R("340282366920938463463374607431768211456")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_mul(&large_un4, &large_un4, RT_FALSE, _R("340282366920938463426481119284349108225")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_mul(&large_un5, &large_un3, RT_FALSE, _R("115792089237316195423570985008687907853269984665640564039439137263839420088320")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_mul(&large_un5, &large_un5, RT_TRUE, _R("115792089237316195411016781537914546325598405819225231207252873118985060614145")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_mul(&large_un1, &large_un2, RT_TRUE, _R("63023335496066829711219577273573545983981816891662339056898545245420384325986")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_mul(&max, &max, RT_TRUE, _R("1")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_mul(&large_un6, &large_un6, RT_TRUE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_mul(&large_un7, &two, RT_TRUE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_mul(&large_un8, &large_un9, RT_FALSE, _R("115792089237316195423570985008687907853269984665640564039457584007913129639935")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_mul(&max, &one, RT_FALSE, _R("115792089237316195423570985008687907853269984665640564039457584007913129639935")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_mul(&max, &zero, RT_FALSE, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_mul(&zero, &zero, RT_FALSE, _R("0")))) goto end;

	if (RT_UNLIKELY(!zz_test_large_un_div(&large_un2, &large_un1, _R("2"), _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_div(&large_un1, &large_un2, _R("0"), _R("11111111111111111111111111111111111111111111111111111111111111111111111111111")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_div(&max, &large_un1, _R("10"), _R("4680978126205084312459873897576796742158873554529452928346472896802018528825")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_div(&max, &large_un3, _R("6277101735386680763835789423207666416102355444464034512895"), _R("18446744073709551615")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_div(&max, &large_un4, _R("6277101735386680764176071790128604879584176795969512275969"), _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_div(&max, &max, _R("1"), _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_div(&max, &large_un7, _R("1"), _R("57896044618658097711785492504343953926634992332820282019728792003956564819967")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_div(&max, &large_un9, _R("340282366920938463463374607431768211455"), _R("0")))) goto end;
	/* Quotient limb estimate does not fit in 64 bits and is one too large, the divisor must be added back. */
	if (RT_UNLIKELY(!zz_test_large_un_div(&large_un10, &large_un9, _R("18446744073709551615"), _R("340282366920938463444927863358058659841")))) goto end;
	/* Quotient limb estimate does not fit in 64 bits and is corrected using the second limb of the divisor. */
	if (RT_UNLIKELY(!zz_test_large_un_div(&large_un10, &large_un11, _R("18446744073709551615"), _R("18446744073709551616")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_div(&large_un12, &large_un13, _R("268388650011004020196541040723183271805"), _R("160467204561241100645723560296044960103")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_div(&large_un1, &large_un8, _R("32652620856174652999131570478395713272"), _R("284703142347024693531231169920665180351")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_div(&large_un6, &large_un8, _R("1"), _R("1")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_div(&zero, &max, _R("0"), _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_div(&one, &two, _R("0"), _R("1")))) goto end;

	if (RT_UNLIKELY(!zz_test_large_un_check_result(&zero, 10, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_check_result(&zero, 2, _R("0")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_check_result(&max, 16, _R("FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_check_result(&large_un3, 2, _R("10000000000000000000000000000000000000000000000000000000000000000")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_check_result(&large_un3, 16, _R("10000000000000000")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_check_result(&max, 36, _R("6DP5QCB22IM238NR3WVP0IC7Q99W035JMY2IW7I6N43D37JTOF")))) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_append_failures(&max))) goto end;

	if (RT_UNLIKELY(!zz_test_large_un_convert())) goto end;
	if (RT_UNLIKELY(!zz_test_large_un_convert_failures())) goto end;

	if (RT_UNLIKELY(!zz_test_large_un_aliasing(&large_un1))) goto end;

	ret = RT_OK;
end:
	return ret;
}
