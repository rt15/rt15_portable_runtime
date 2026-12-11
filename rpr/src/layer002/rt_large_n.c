#include "layer002/rt_large_n.h"

#include "layer001/rt_memory.h"

/**
 * Compute the magnitude of a 64 bits signed value.
 *
 * <p>
 * Works with RT_TYPE_MIN_N64 whose magnitude does not fit in a rt_n64.
 * </p>
 */
static rt_un64 rt_large_n_get_n64_magnitude(rt_n64 value)
{
	rt_un64 ret;

	ret = (value < 0) ? (rt_un64)0 - (rt_un64)value : (rt_un64)value;
	return ret;
}

/**
 * Ensure that zero is not negative.
 */
static void rt_large_n_normalize(struct rt_large_n *large_n)
{
	if (large_n->negative && rt_large_un_is_zero(&large_n->magnitude))
		large_n->negative = RT_FALSE;
}

/**
 * Add two signed values given as magnitudes and signs.
 *
 * <p>
 * Signs are given by value so that <tt>result</tt> can point to an operand.
 * </p>
 *
 * @return RT_TRUE if the magnitude of the result wrapped modulo 2^256.
 */
static rt_b rt_large_n_add_magnitudes(const struct rt_large_un *magnitude1, rt_b negative1, const struct rt_large_un *magnitude2, rt_b negative2, struct rt_large_n *result)
{
	rt_b ret;

	if (RT_MEMORY_XNOR(negative1, negative2)) {
		/* Same signs, magnitudes are added. */
		ret = rt_large_un_add(magnitude1, magnitude2, &result->magnitude);
		result->negative = negative1 ? RT_TRUE : RT_FALSE;
	} else if (rt_large_un_compare(magnitude1, magnitude2) >= 0) {
		/* Different signs, the smaller magnitude is subtracted from the larger one, which cannot wrap. */
		rt_large_un_sub(magnitude1, magnitude2, &result->magnitude);
		result->negative = negative1 ? RT_TRUE : RT_FALSE;
		ret = RT_FALSE;
	} else {
		rt_large_un_sub(magnitude2, magnitude1, &result->magnitude);
		result->negative = negative2 ? RT_TRUE : RT_FALSE;
		ret = RT_FALSE;
	}

	rt_large_n_normalize(result);
	return ret;
}

void rt_large_n_create(struct rt_large_n *large_n, rt_n64 value)
{
	rt_large_un_create(&large_n->magnitude, rt_large_n_get_n64_magnitude(value));
	large_n->negative = (value < 0) ? RT_TRUE : RT_FALSE;
}

void rt_large_n_create_from_large_un(struct rt_large_n *large_n, const struct rt_large_un *magnitude, rt_b negative)
{
	if (magnitude != &large_n->magnitude)
		RT_MEMORY_COPY(magnitude, &large_n->magnitude, sizeof(large_n->magnitude));
	large_n->negative = negative ? RT_TRUE : RT_FALSE;
	rt_large_n_normalize(large_n);
}

rt_b rt_large_n_add(const struct rt_large_n *large_n1, const struct rt_large_n *large_n2, struct rt_large_n *result)
{
	return rt_large_n_add_magnitudes(&large_n1->magnitude, large_n1->negative, &large_n2->magnitude, large_n2->negative, result);
}

rt_b rt_large_n_add_n64(const struct rt_large_n *large_n1, rt_n64 n2, struct rt_large_n *result)
{
	struct rt_large_un magnitude2;

	rt_large_un_create(&magnitude2, rt_large_n_get_n64_magnitude(n2));
	return rt_large_n_add_magnitudes(&large_n1->magnitude, large_n1->negative, &magnitude2, n2 < 0, result);
}

rt_b rt_large_n_sub(const struct rt_large_n *large_n1, const struct rt_large_n *large_n2, struct rt_large_n *result)
{
	/* large_n1 + (-large_n2). */
	return rt_large_n_add_magnitudes(&large_n1->magnitude, large_n1->negative, &large_n2->magnitude, !large_n2->negative, result);
}

rt_b rt_large_n_sub_n64(const struct rt_large_n *large_n1, rt_n64 n2, struct rt_large_n *result)
{
	struct rt_large_un magnitude2;

	/* large_n1 + (-n2), the opposite of n2 is negative if n2 is positive. */
	rt_large_un_create(&magnitude2, rt_large_n_get_n64_magnitude(n2));
	return rt_large_n_add_magnitudes(&large_n1->magnitude, large_n1->negative, &magnitude2, n2 > 0, result);
}

rt_b rt_large_n_mul(const struct rt_large_n *large_n1, const struct rt_large_n *large_n2, struct rt_large_n *result)
{
	rt_b negative;
	rt_b ret;

	/* Computed before writing result as it can point to an operand. */
	negative = RT_MEMORY_XNOR(large_n1->negative, large_n2->negative) ? RT_FALSE : RT_TRUE;

	ret = rt_large_un_mul(&large_n1->magnitude, &large_n2->magnitude, &result->magnitude);
	result->negative = negative;
	rt_large_n_normalize(result);

	return ret;
}

rt_b rt_large_n_mul_n64(const struct rt_large_n *large_n1, rt_n64 n2, struct rt_large_n *result)
{
	rt_b negative;
	rt_b ret;

	negative = RT_MEMORY_XNOR(large_n1->negative, n2 < 0) ? RT_FALSE : RT_TRUE;

	ret = rt_large_un_mul_un64(&large_n1->magnitude, rt_large_n_get_n64_magnitude(n2), &result->magnitude);
	result->negative = negative;
	rt_large_n_normalize(result);

	return ret;
}

rt_n64 rt_large_n_div_n64(const struct rt_large_n *large_n1, rt_n64 n2, struct rt_large_n *result)
{
	rt_b negative1;
	rt_b negative;
	rt_un64 remainder;
	rt_n64 ret;

	negative1 = large_n1->negative;
	negative = RT_MEMORY_XNOR(negative1, n2 < 0) ? RT_FALSE : RT_TRUE;

	remainder = rt_large_un_div_un64(&large_n1->magnitude, rt_large_n_get_n64_magnitude(n2), &result->magnitude);
	result->negative = negative;
	rt_large_n_normalize(result);

	/* The remainder is less than the magnitude of n2, which is at most 2^63, so it fits in a rt_n64. */
	ret = negative1 ? -(rt_n64)remainder : (rt_n64)remainder;
	return ret;
}

void rt_large_n_div(const struct rt_large_n *large_n1, const struct rt_large_n *large_n2, struct rt_large_n *quotient, struct rt_large_n *remainder)
{
	rt_b negative1;
	rt_b negative;

	/* Computed before writing quotient and remainder as they can point to operands. */
	negative1 = large_n1->negative;
	negative = RT_MEMORY_XNOR(negative1, large_n2->negative) ? RT_FALSE : RT_TRUE;

	rt_large_un_div(&large_n1->magnitude, &large_n2->magnitude, &quotient->magnitude, remainder ? &remainder->magnitude : RT_NULL);

	quotient->negative = negative;
	rt_large_n_normalize(quotient);

	if (remainder) {
		remainder->negative = negative1;
		rt_large_n_normalize(remainder);
	}
}

void rt_large_n_negate(const struct rt_large_n *large_n, struct rt_large_n *result)
{
	rt_b negative;

	negative = large_n->negative ? RT_FALSE : RT_TRUE;

	if (result != large_n)
		RT_MEMORY_COPY(&large_n->magnitude, &result->magnitude, sizeof(result->magnitude));
	result->negative = negative;
	rt_large_n_normalize(result);
}

rt_b rt_large_n_is_zero(const struct rt_large_n *large_n)
{
	return rt_large_un_is_zero(&large_n->magnitude);
}

rt_b rt_large_n_is_negative(const struct rt_large_n *large_n)
{
	rt_b ret;

	ret = large_n->negative ? RT_TRUE : RT_FALSE;
	return ret;
}

rt_n rt_large_n_compare(const struct rt_large_n *large_n1, const struct rt_large_n *large_n2)
{
	rt_n ret;

	if (!RT_MEMORY_XNOR(large_n1->negative, large_n2->negative)) {
		/* Different signs, zero being positive. */
		ret = large_n1->negative ? -1 : 1;
	} else {
		ret = rt_large_un_compare(&large_n1->magnitude, &large_n2->magnitude);
		/* The larger the magnitude, the smaller the negative value. */
		if (large_n1->negative)
			ret = -ret;
	}

	return ret;
}
