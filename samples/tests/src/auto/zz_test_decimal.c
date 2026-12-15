#include <rpr.h>

static rt_s zz_test_decimal_check(struct rt_decimal *decimal, rt_un expected_magnitude, rt_b expected_negative, rt_un expected_scale)
{
	rt_s ret = RT_FAILED;

	if (RT_UNLIKELY(decimal->coefficient.magnitude.limbs[0] != expected_magnitude)) goto end;
	if (RT_UNLIKELY(!RT_MEMORY_XNOR(decimal->coefficient.negative, expected_negative))) goto end;
	if (RT_UNLIKELY(decimal->scale != expected_scale)) goto end;
	
	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_decimal_compare(void)
{
	struct rt_decimal decimal1;
	struct rt_decimal decimal2;
	struct rt_decimal decimal3;
	struct rt_decimal decimal4;
	rt_s ret = RT_FAILED;

	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, 100, 2))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, 10, 1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal3, 10, 0))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal4, 20, 1))) goto end;

	/* 1.00 == 1.0 < 2.0 < 10. */
	if (RT_UNLIKELY(rt_decimal_compare(&decimal1, &decimal1))) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal1, &decimal2))) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal1, &decimal3) >= 0)) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal1, &decimal4) >= 0)) goto end;

	if (RT_UNLIKELY(rt_decimal_compare(&decimal2, &decimal1))) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal2, &decimal2))) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal2, &decimal3) >= 0)) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal2, &decimal4) >= 0)) goto end;

	if (RT_UNLIKELY(rt_decimal_compare(&decimal3, &decimal1) <= 0)) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal3, &decimal2) <= 0)) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal3, &decimal3))) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal3, &decimal4) <= 0)) goto end;

	if (RT_UNLIKELY(rt_decimal_compare(&decimal4, &decimal1) <= 0)) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal4, &decimal2) <= 0)) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal4, &decimal3) >= 0)) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal4, &decimal4))) goto end;

	/* Negative values: -2.0 < -1.00. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, -100, 2))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, -20, 1))) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal1, &decimal2) <= 0)) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal2, &decimal1) >= 0)) goto end;

	/* Negative against zero: -1.00 < 0. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal3, 0, 0))) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal1, &decimal3) >= 0)) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal3, &decimal1) <= 0)) goto end;

	/* Overflow: aligning 10 to scale 77 gives 10^78 which is greater than 2^256. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, 10, 0))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, 1, 77))) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal1, &decimal2) <= 0)) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal2, &decimal1) >= 0)) goto end;

	/* Overflow with negative values: -10 < -1E-77. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, -10, 0))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, -1, 77))) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal1, &decimal2) >= 0)) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&decimal2, &decimal1) <= 0)) goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_decimal_negate(void)
{
	struct rt_decimal decimal;
	struct rt_decimal one;
	struct rt_decimal minus_one;
	struct rt_decimal zero;
	struct rt_decimal result;
	rt_s ret = RT_FAILED;

	if (RT_UNLIKELY(!rt_decimal_create(&decimal, 10, 1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&one, 1, 0))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&minus_one, -1, 0))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&zero, 0, 0))) goto end;

	if (RT_UNLIKELY(rt_decimal_compare(&decimal, &one))) goto end;
	rt_decimal_negate(&decimal, &result);
	if (RT_UNLIKELY(rt_decimal_compare(&decimal, &one))) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&result, &minus_one))) goto end;
	rt_decimal_negate(&result, &result);
	if (RT_UNLIKELY(rt_decimal_compare(&result, &one))) goto end;

	if (RT_UNLIKELY(zero.coefficient.negative)) goto end;
	rt_decimal_negate(&zero, &result);
	if (RT_UNLIKELY(result.coefficient.negative)) goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_decimal_is_zero(void)
{
	struct rt_decimal zero0;
	struct rt_decimal zero2;
	struct rt_decimal one;
	struct rt_decimal minus_one;
	rt_s ret = RT_FAILED;

	if (RT_UNLIKELY(!rt_decimal_create(&zero0, 0, 0))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&zero2, 0, 2))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&one, 1, 0))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&minus_one, -1, 0))) goto end;

	if (RT_UNLIKELY(!rt_decimal_is_zero(&zero0))) goto end;
	if (RT_UNLIKELY(!rt_decimal_is_zero(&zero2))) goto end;
	if (RT_UNLIKELY(rt_decimal_is_zero(&one))) goto end;
	if (RT_UNLIKELY(rt_decimal_is_zero(&minus_one))) goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_decimal_normalize(void)
{
	struct rt_decimal decimal;
	struct rt_decimal result;
	rt_s ret = RT_FAILED;

	if (RT_UNLIKELY(!rt_decimal_create(&decimal, 10, 1))) goto end;
	rt_decimal_normalize(&decimal, &result);
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 1, RT_FALSE, 0))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal, 10, RT_FALSE, 1))) goto end;

	if (RT_UNLIKELY(!rt_decimal_create(&decimal, 10, 1))) goto end;
	rt_decimal_normalize(&decimal, &decimal);
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal, 1, RT_FALSE, 0))) goto end;

	if (RT_UNLIKELY(!rt_decimal_create(&decimal, 0, 10))) goto end;
	rt_decimal_normalize(&decimal, &decimal);
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal, 0, RT_FALSE, 0))) goto end;

	if (RT_UNLIKELY(!rt_decimal_create(&decimal, -10, 1))) goto end;
	rt_decimal_normalize(&decimal, &decimal);
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal, 1, RT_TRUE, 0))) goto end;

	if (RT_UNLIKELY(!rt_decimal_create(&decimal, 1500, 1))) goto end;
	rt_decimal_normalize(&decimal, &decimal);
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal, 150, RT_FALSE, 0))) goto end;

	if (RT_UNLIKELY(!rt_decimal_create(&decimal, 1500, 3))) goto end;
	rt_decimal_normalize(&decimal, &decimal);
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal, 15, RT_FALSE, 1))) goto end;

	if (RT_UNLIKELY(!rt_decimal_create(&decimal, 15, 1))) goto end;
	rt_decimal_normalize(&decimal, &decimal);
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal, 15, RT_FALSE, 1))) goto end;

	ret = RT_OK;
end:
	return ret;
}

rt_s zz_test_decimal(void)
{
	rt_s ret = RT_FAILED;

	if (RT_UNLIKELY(!zz_test_decimal_compare())) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_negate())) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_is_zero())) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_normalize())) goto end;

	ret = RT_OK;
end:
	return ret;
}
