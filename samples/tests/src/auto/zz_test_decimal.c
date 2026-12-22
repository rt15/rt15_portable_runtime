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

static rt_s zz_test_decimal_set_scale(void)
{
	struct rt_decimal decimal;
	struct rt_decimal one;
	struct rt_decimal result;
	rt_s ret = RT_FAILED;

	if (RT_UNLIKELY(!rt_decimal_create(&decimal, 15, 1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_set_scale(&decimal, 2, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 150, RT_FALSE, 2))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal, 15, RT_FALSE, 1))) goto end;

	/* In place. */
	if (RT_UNLIKELY(!rt_decimal_set_scale(&decimal, 3, &decimal))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal, 1500, RT_FALSE, 3))) goto end;
	if (RT_UNLIKELY(!rt_decimal_set_scale(&decimal, 1, &decimal))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal, 15, RT_FALSE, 1))) goto end;

	/* Same scale. */
	if (RT_UNLIKELY(!rt_decimal_set_scale(&decimal, 1, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 15, RT_FALSE, 1))) goto end;

	/* Negative values. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal, -15, 1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_set_scale(&decimal, 4, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 15000, RT_TRUE, 4))) goto end;
	if (RT_UNLIKELY(!rt_decimal_set_scale(&result, 2, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 150, RT_TRUE, 2))) goto end;

	/* Lowering the scale would lose a digit: -1.5 to scale 0. Result is left unchanged. */
	if (RT_UNLIKELY(rt_decimal_set_scale(&decimal, 0, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 150, RT_TRUE, 2))) goto end;
	if (RT_UNLIKELY(rt_decimal_set_scale(&decimal, 0, &decimal))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal, 15, RT_TRUE, 1))) goto end;

	/* Zero. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal, 0, 10))) goto end;
	if (RT_UNLIKELY(!rt_decimal_set_scale(&decimal, 0, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 0, RT_FALSE, 0))) goto end;
	if (RT_UNLIKELY(!rt_decimal_set_scale(&decimal, RT_DECIMAL_MAX_SCALE, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 0, RT_FALSE, RT_DECIMAL_MAX_SCALE))) goto end;

	/* Scale greater than RT_DECIMAL_MAX_SCALE. */
	if (RT_UNLIKELY(rt_decimal_set_scale(&decimal, RT_DECIMAL_MAX_SCALE + 1, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 0, RT_FALSE, RT_DECIMAL_MAX_SCALE))) goto end;

	/* Several chunks: 1 becomes 10^77 at scale 77 then back to 1. */
	if (RT_UNLIKELY(!rt_decimal_create(&one, 1, 0))) goto end;
	if (RT_UNLIKELY(!rt_decimal_set_scale(&one, RT_DECIMAL_MAX_SCALE, &result))) goto end;
	if (RT_UNLIKELY(result.scale != RT_DECIMAL_MAX_SCALE)) goto end;
	if (RT_UNLIKELY(rt_decimal_compare(&result, &one))) goto end;
	if (RT_UNLIKELY(!rt_decimal_set_scale(&result, 0, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 1, RT_FALSE, 0))) goto end;

	/* Overflow: 10 at scale 77 would be 10^78 which is greater than 2^256. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal, 10, 0))) goto end;
	if (RT_UNLIKELY(rt_decimal_set_scale(&decimal, RT_DECIMAL_MAX_SCALE, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 1, RT_FALSE, 0))) goto end;

	/* Digit lost in a later chunk: 10^25 at scale 50 to scale 20 drops 30 digits, the first 19 are zeros but not the next 11. */
	if (RT_UNLIKELY(!rt_decimal_set_scale(&one, 25, &decimal))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create_from_large_n(&decimal, &decimal.coefficient, 50))) goto end;
	if (RT_UNLIKELY(rt_decimal_set_scale(&decimal, 20, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 1, RT_FALSE, 0))) goto end;
	if (RT_UNLIKELY(!rt_decimal_set_scale(&decimal, 25, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 1, RT_FALSE, 25))) goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_decimal_add(void)
{
	struct rt_decimal decimal1;
	struct rt_decimal decimal2;
	struct rt_decimal result;
	rt_s ret = RT_FAILED;

	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, 15, 1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, 250, 2))) goto end;
	if (RT_UNLIKELY(!rt_decimal_add(&decimal1, &decimal2, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 400, RT_FALSE, 2))) goto end;

	/* Operands in the other order. */
	if (RT_UNLIKELY(!rt_decimal_add(&decimal2, &decimal1, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 400, RT_FALSE, 2))) goto end;

	/* Same scale: 1.5 + 2.5. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, 25, 1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_add(&decimal1, &decimal2, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 40, RT_FALSE, 1))) goto end;

	/* Both negative: -1.5 + -2.50. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, -15, 1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, -250, 2))) goto end;
	if (RT_UNLIKELY(!rt_decimal_add(&decimal1, &decimal2, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 400, RT_TRUE, 2))) goto end;

	/* Opposite signs: 1.5 + -2.50 and -1.5 + 2.50. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, 15, 1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_add(&decimal1, &decimal2, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 100, RT_TRUE, 2))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, -15, 1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, 250, 2))) goto end;
	if (RT_UNLIKELY(!rt_decimal_add(&decimal1, &decimal2, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 100, RT_FALSE, 2))) goto end;

	/* Zero is not negative: -1.5 + 1.50. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, 150, 2))) goto end;
	if (RT_UNLIKELY(!rt_decimal_add(&decimal1, &decimal2, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 0, RT_FALSE, 2))) goto end;

	/* Result pointing to the first operand: 1.5 + 2.50. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, 15, 1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, 250, 2))) goto end;
	if (RT_UNLIKELY(!rt_decimal_add(&decimal1, &decimal2, &decimal1))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal1, 400, RT_FALSE, 2))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal2, 250, RT_FALSE, 2))) goto end;

	/* Result pointing to the second operand: 1.5 + 2.50. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, 15, 1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_add(&decimal1, &decimal2, &decimal2))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal2, 400, RT_FALSE, 2))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal1, 15, RT_FALSE, 1))) goto end;

	/* Both operands and result are the same: 1.5 + 1.5. */
	if (RT_UNLIKELY(!rt_decimal_add(&decimal1, &decimal1, &decimal1))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal1, 30, RT_FALSE, 1))) goto end;

	/* Overflow of the sum: 1 at scale 77 is 10^77, 10^77 + 10^77 is greater than 2^256. Result is left unchanged. */
	if (RT_UNLIKELY(!rt_decimal_create(&result, 42, 3))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, 1, 0))) goto end;
	if (RT_UNLIKELY(!rt_decimal_set_scale(&decimal1, RT_DECIMAL_MAX_SCALE, &decimal1))) goto end;
	if (RT_UNLIKELY(rt_decimal_add(&decimal1, &decimal1, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 42, RT_FALSE, 3))) goto end;

	/* Overflow while aligning the scales: 10 at scale 77 would be 10^78. Result is left unchanged. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, 10, 0))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, 1, RT_DECIMAL_MAX_SCALE))) goto end;
	if (RT_UNLIKELY(rt_decimal_add(&decimal1, &decimal2, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 42, RT_FALSE, 3))) goto end;
	if (RT_UNLIKELY(rt_decimal_add(&decimal2, &decimal1, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 42, RT_FALSE, 3))) goto end;

	/* Known limitation: 2 + -1.1 at scale 77 is 0.9 which fits, but aligning 2 to scale 77 overflows. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, 2, 0))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, -11, 1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_set_scale(&decimal2, RT_DECIMAL_MAX_SCALE, &decimal2))) goto end;
	if (RT_UNLIKELY(rt_decimal_add(&decimal1, &decimal2, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 42, RT_FALSE, 3))) goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_decimal_sub(void)
{
	struct rt_decimal decimal1;
	struct rt_decimal decimal2;
	struct rt_decimal result;
	rt_s ret = RT_FAILED;

	/* 1.5 - 2.50. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, 15, 1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, 250, 2))) goto end;
	if (RT_UNLIKELY(!rt_decimal_sub(&decimal1, &decimal2, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 100, RT_TRUE, 2))) goto end;

	/* 2.50 - 1.5. */
	if (RT_UNLIKELY(!rt_decimal_sub(&decimal2, &decimal1, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 100, RT_FALSE, 2))) goto end;

	/* Result pointing to the second operand: 1.5 - 2.50. */
	if (RT_UNLIKELY(!rt_decimal_sub(&decimal1, &decimal2, &decimal2))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal2, 100, RT_TRUE, 2))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal1, 15, RT_FALSE, 1))) goto end;

	/* Zero is not negative: 1.5 - 1.5. */
	if (RT_UNLIKELY(!rt_decimal_sub(&decimal1, &decimal1, &decimal1))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal1, 0, RT_FALSE, 1))) goto end;

	ret = RT_OK;
end:
	return ret;
}

static rt_s zz_test_decimal_mul(void)
{
	struct rt_decimal decimal1;
	struct rt_decimal decimal2;
	struct rt_decimal result;
	rt_s ret = RT_FAILED;

	/* 1.5 * 2.25. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, 15, 1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, 225, 2))) goto end;
	if (RT_UNLIKELY(!rt_decimal_mul(&decimal1, &decimal2, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 3375, RT_FALSE, 3))) goto end;

	/* -1.5 * 2.25. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, -15, 1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_mul(&decimal1, &decimal2, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 3375, RT_TRUE, 3))) goto end;

	/* 2.25 * -1.5. */
	if (RT_UNLIKELY(!rt_decimal_mul(&decimal2, &decimal1, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 3375, RT_TRUE, 3))) goto end;

	/* -1.5 * -2.25. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, -225, 2))) goto end;
	if (RT_UNLIKELY(!rt_decimal_mul(&decimal1, &decimal2, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 3375, RT_FALSE, 3))) goto end;

	/* Zero is not negative: -1.5 * 0.00. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, 0, 2))) goto end;
	if (RT_UNLIKELY(!rt_decimal_mul(&decimal1, &decimal2, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 0, RT_FALSE, 3))) goto end;

	/* Result pointing to the first operand: 1.5 * 2.25. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, 15, 1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, 225, 2))) goto end;
	if (RT_UNLIKELY(!rt_decimal_mul(&decimal1, &decimal2, &decimal1))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal1, 3375, RT_FALSE, 3))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal2, 225, RT_FALSE, 2))) goto end;

	/* Result pointing to the second operand: 1.5 * 2.25. */
	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, 15, 1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_mul(&decimal1, &decimal2, &decimal2))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal2, 3375, RT_FALSE, 3))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal1, 15, RT_FALSE, 1))) goto end;

	/* Both operands and result are the same: 1.5 * 1.5. */
	if (RT_UNLIKELY(!rt_decimal_mul(&decimal1, &decimal1, &decimal1))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&decimal1, 225, RT_FALSE, 2))) goto end;

	/* Scale overflow: 0.5 at scale 40 * 2 at scale 38 would be at scale 78. Result is left unchanged. */
	if (RT_UNLIKELY(!rt_decimal_create(&result, 42, 3))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, 5, 1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_set_scale(&decimal1, 40, &decimal1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, 2, 0))) goto end;
	if (RT_UNLIKELY(!rt_decimal_set_scale(&decimal2, 38, &decimal2))) goto end;
	if (RT_UNLIKELY(rt_decimal_mul(&decimal1, &decimal2, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 42, RT_FALSE, 3))) goto end;

	/* Normalizing the operands fixes it: 0.5 * 2 = 1.0. */
	rt_decimal_normalize(&decimal1, &decimal1);
	rt_decimal_normalize(&decimal2, &decimal2);
	if (RT_UNLIKELY(!rt_decimal_mul(&decimal1, &decimal2, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 10, RT_FALSE, 1))) goto end;

	/* Coefficient overflow: 1 at scale 77 is 10^77, multiplied by 10 gives 10^78 which is greater than 2^256. Result is left unchanged. */
	if (RT_UNLIKELY(!rt_decimal_create(&result, 42, 3))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal1, 1, 0))) goto end;
	if (RT_UNLIKELY(!rt_decimal_set_scale(&decimal1, RT_DECIMAL_MAX_SCALE, &decimal1))) goto end;
	if (RT_UNLIKELY(!rt_decimal_create(&decimal2, 10, 0))) goto end;
	if (RT_UNLIKELY(rt_decimal_mul(&decimal1, &decimal2, &result))) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_check(&result, 42, RT_FALSE, 3))) goto end;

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
	if (RT_UNLIKELY(!zz_test_decimal_set_scale())) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_add())) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_sub())) goto end;
	if (RT_UNLIKELY(!zz_test_decimal_mul())) goto end;

	ret = RT_OK;
end:
	return ret;
}
