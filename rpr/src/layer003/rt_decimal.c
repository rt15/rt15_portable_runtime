#include "layer003/rt_decimal.h"

#include "layer001/rt_memory.h"
#include "layer001/rt_large_un.h"
#include "layer002/rt_error.h"

/* Largest power of ten that fits in a rt_un64. */
#define RT_DECIMAL_MAX_UN64_POWER 19

static const rt_un64 rt_decimal_powers_of_ten[RT_DECIMAL_MAX_UN64_POWER + 1] = {
	1ull,
	10ull,
	100ull,
	1000ull,
	10000ull,
	100000ull,
	1000000ull,
	10000000ull,
	100000000ull,
	1000000000ull,
	10000000000ull,
	100000000000ull,
	1000000000000ull,
	10000000000000ull,
	100000000000000ull,
	1000000000000000ull,
	10000000000000000ull,
	100000000000000000ull,
	1000000000000000000ull,
	10000000000000000000ull
};

/**
 * Multiply <tt>magnitude</tt> by 10^<tt>exponent</tt> and store the result in <tt>result</tt>.
 *
 * <p>
 * <tt>result</tt> can safely point to <tt>magnitude</tt>.
 * </p>
 *
 * @return RT_TRUE if the result overflowed 2^256, in which case <tt>result</tt> is meaningless.
 */
static rt_b rt_decimal_multiply_by_power_of_ten(const struct rt_large_un *magnitude, rt_un exponent, struct rt_large_un *result)
{
	rt_un chunk_exponent;
	rt_b ret = RT_FALSE;

	if (magnitude != result)
		RT_MEMORY_COPY(magnitude, result, sizeof(*result));

	while (exponent) {
		chunk_exponent = (exponent > RT_DECIMAL_MAX_UN64_POWER) ? RT_DECIMAL_MAX_UN64_POWER : exponent;
		if (rt_large_un_mul_un64(result, rt_decimal_powers_of_ten[chunk_exponent], result)) {
			ret = RT_TRUE;
			break;
		}
		exponent -= chunk_exponent;
	}

	return ret;
}

/**
 * Divide <tt>magnitude</tt> by 10^<tt>exponent</tt> and store the truncated quotient in <tt>result</tt>.
 *
 * <p>
 * <tt>result</tt> can safely point to <tt>magnitude</tt>.
 * </p>
 *
 * @return RT_TRUE if non-zero digits have been lost, in which case <tt>result</tt> is the truncated quotient.
 */
static rt_b rt_decimal_divide_by_power_of_ten(const struct rt_large_un *magnitude, rt_un exponent, struct rt_large_un *result)
{
	rt_un chunk_exponent;
	rt_b ret = RT_FALSE;

	if (magnitude != result)
		RT_MEMORY_COPY(magnitude, result, sizeof(*result));

	while (exponent) {
		chunk_exponent = (exponent > RT_DECIMAL_MAX_UN64_POWER) ? RT_DECIMAL_MAX_UN64_POWER : exponent;
		if (rt_large_un_div_un64(result, rt_decimal_powers_of_ten[chunk_exponent], result))
			ret = RT_TRUE;
		exponent -= chunk_exponent;
	}

	return ret;
}

rt_s rt_decimal_create(struct rt_decimal *decimal, rt_n64 coefficient, rt_un scale)
{
	rt_large_n_create(&decimal->coefficient, coefficient);
	return rt_decimal_create_from_large_n(decimal, &decimal->coefficient, scale);
}

rt_s rt_decimal_create_from_large_n(struct rt_decimal *decimal, const struct rt_large_n *coefficient, rt_un scale)
{
	rt_s ret = RT_FAILED;

	if (RT_UNLIKELY(scale > RT_DECIMAL_MAX_SCALE)) {
		rt_error_set_last(RT_ERROR_BAD_ARGUMENTS);
		goto end;
	}

	if (coefficient != &decimal->coefficient)
		RT_MEMORY_COPY(coefficient, &decimal->coefficient, sizeof(decimal->coefficient));
	decimal->scale = scale;

	ret = RT_OK;
end:
	return ret;
}

rt_s rt_decimal_set_scale(const struct rt_decimal *decimal, rt_un scale, struct rt_decimal *result)
{
	rt_un existing_scale = decimal->scale;
	struct rt_large_un magnitude;
	rt_s ret = RT_FAILED;

	if (existing_scale == scale) {
		if (decimal != result)
			RT_MEMORY_COPY(decimal, result, sizeof(struct rt_decimal));
	} else {
		if (existing_scale < scale) {
			if (RT_UNLIKELY(scale > RT_DECIMAL_MAX_SCALE)) {
				rt_error_set_last(RT_ERROR_BAD_ARGUMENTS);
				goto end;
			}

			if (rt_decimal_multiply_by_power_of_ten(&decimal->coefficient.magnitude, scale - existing_scale, &magnitude)) {
				rt_error_set_last(RT_ERROR_ARITHMETIC_OVERFLOW);
				goto end;
			}
		} else {
			if (rt_decimal_divide_by_power_of_ten(&decimal->coefficient.magnitude, existing_scale - scale, &magnitude)) {
				rt_error_set_last(RT_ERROR_BAD_ARGUMENTS);
				goto end;
			}
		}

		RT_MEMORY_COPY(&magnitude, &result->coefficient.magnitude, sizeof(struct rt_large_un));
		result->coefficient.negative = decimal->coefficient.negative;
		result->scale = scale;
	}

	ret = RT_OK;
end:
	return ret;
}

rt_s rt_decimal_add(const struct rt_decimal *decimal1, const struct rt_decimal *decimal2, struct rt_decimal *result)
{
	const struct rt_decimal *adjusted_decimal1;
	const struct rt_decimal *adjusted_decimal2;
	struct rt_decimal adjusted_decimal;
	rt_s ret = RT_FAILED;

	if (decimal1->scale == decimal2->scale) {
		adjusted_decimal.scale = decimal1->scale;
		adjusted_decimal1 = decimal1;
		adjusted_decimal2 = decimal2;
	} else if (decimal1->scale > decimal2->scale) {
		if (RT_UNLIKELY(!rt_decimal_set_scale(decimal2, decimal1->scale, &adjusted_decimal)))
			goto end;
		adjusted_decimal1 = decimal1;
		adjusted_decimal2 = &adjusted_decimal;
	} else {
		if (RT_UNLIKELY(!rt_decimal_set_scale(decimal1, decimal2->scale, &adjusted_decimal)))
			goto end;
		adjusted_decimal1 = &adjusted_decimal;
		adjusted_decimal2 = decimal2;
	}

	if (RT_UNLIKELY(rt_large_n_add(&adjusted_decimal1->coefficient, &adjusted_decimal2->coefficient, &adjusted_decimal.coefficient))) {
		rt_error_set_last(RT_ERROR_ARITHMETIC_OVERFLOW);
		goto end;
	}

	RT_MEMORY_COPY(&adjusted_decimal, result, sizeof(*result));

	ret = RT_OK;
end:
	return ret;
}

rt_s rt_decimal_sub(const struct rt_decimal *decimal1, const struct rt_decimal *decimal2, struct rt_decimal *result)
{
	struct rt_decimal decimal2_opposite;
	rt_s ret = RT_FAILED;

	rt_decimal_negate(decimal2, &decimal2_opposite);

	if (RT_UNLIKELY(!rt_decimal_add(decimal1, &decimal2_opposite, result)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

rt_s rt_decimal_mul(const struct rt_decimal *decimal1, const struct rt_decimal *decimal2, struct rt_decimal *result)
{
	rt_un scale;
	struct rt_large_n product;
	rt_s ret = RT_FAILED;

	scale = decimal1->scale + decimal2->scale;
	if (RT_UNLIKELY(scale > RT_DECIMAL_MAX_SCALE)) {
		rt_error_set_last(RT_ERROR_ARITHMETIC_OVERFLOW);
		goto end;
	}

	if (RT_UNLIKELY(rt_large_n_mul(&decimal1->coefficient, &decimal2->coefficient, &product))) {
		rt_error_set_last(RT_ERROR_ARITHMETIC_OVERFLOW);
		goto end;
	}

	RT_MEMORY_COPY(&product, &result->coefficient, sizeof(product));
	result->scale = scale;

	ret = RT_OK;
end:
	return ret;
}

void rt_decimal_negate(const struct rt_decimal *decimal, struct rt_decimal *result)
{
	result->scale = decimal->scale;
	rt_large_n_negate(&decimal->coefficient, &result->coefficient);
}

rt_b rt_decimal_is_zero(const struct rt_decimal *decimal)
{
	return rt_large_n_is_zero(&decimal->coefficient);
}

rt_n rt_decimal_compare(const struct rt_decimal *decimal1, const struct rt_decimal *decimal2)
{
	const struct rt_large_n *coefficient1 = &decimal1->coefficient;
	const struct rt_large_n *coefficient2 = &decimal2->coefficient;
	struct rt_large_un aligned_magnitude;
	rt_n ret;

	if (!RT_MEMORY_XNOR(coefficient1->negative, coefficient2->negative)) {
		/* Different signs, zero being positive. */
		ret = coefficient1->negative ? -1 : 1;
	} else {
		/* Align the operand with the smaller scale. If it overflows, its magnitude is greater than 2^256 so greater than the other one. */
		if (decimal1->scale < decimal2->scale) {
			if (rt_decimal_multiply_by_power_of_ten(&coefficient1->magnitude, decimal2->scale - decimal1->scale, &aligned_magnitude))
				ret = 1;
			else
				ret = rt_large_un_compare(&aligned_magnitude, &coefficient2->magnitude);
		} else if (decimal1->scale > decimal2->scale) {
			if (rt_decimal_multiply_by_power_of_ten(&coefficient2->magnitude, decimal1->scale - decimal2->scale, &aligned_magnitude))
				ret = -1;
			else
				ret = rt_large_un_compare(&coefficient1->magnitude, &aligned_magnitude);
		} else {
			ret = rt_large_un_compare(&coefficient1->magnitude, &coefficient2->magnitude);
		}
		/* The larger the magnitude, the smaller the negative value. */
		if (coefficient1->negative)
			ret = -ret;
	}

	return ret;
}

void rt_decimal_normalize(const struct rt_decimal *decimal, struct rt_decimal *result)
{
	struct rt_large_un quotient;

	if (decimal != result)
		RT_MEMORY_COPY(decimal, result, sizeof(*result));

	while (result->scale) {
		if (rt_large_un_div_un64(&result->coefficient.magnitude, 10, &quotient))
			break;
		RT_MEMORY_COPY(&quotient, &result->coefficient.magnitude, sizeof(quotient));
		result->scale--;
	}
}
