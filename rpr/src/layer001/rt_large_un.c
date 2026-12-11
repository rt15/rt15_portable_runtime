#include "layer001/rt_large_un.h"

/**
 * Multiply two 64 bits values into a 128 bits value.
 *
 * @param high Receives the most significant 64 bits of the product.
 * @return The least significant 64 bits of the product.
 */
static rt_un64 rt_large_un_mul_limbs(rt_un64 limb1, rt_un64 limb2, rt_un64 *high)
{
#if defined(RT_DEFINE_VC) && defined(RT_DEFINE_64)
	return _umul128(limb1, limb2, high);
#elif defined(RT_DEFINE_GCC) && defined(RT_DEFINE_64)
	/* __extension__ prevents -Wpedantic warning about non-ISO __int128. */
	__extension__ typedef unsigned __int128 rt_un128;
	rt_un128 product;

	product = (rt_un128)limb1 * limb2;
	*high = (rt_un64)(product >> 64);
	return (rt_un64)product;
#else
	rt_un64 limb1_low = limb1 & 0xFFFFFFFF;
	rt_un64 limb1_high = limb1 >> 32;
	rt_un64 limb2_low = limb2 & 0xFFFFFFFF;
	rt_un64 limb2_high = limb2 >> 32;
	rt_un64 low_low;
	rt_un64 high_low;
	rt_un64 low_high;
	rt_un64 cross;

	low_low = limb1_low * limb2_low;
	high_low = limb1_high * limb2_low;
	low_high = limb1_low * limb2_high;

	/* At most 2 * (2^32 - 1) + (2^32 - 1)^2 = 2^64 - 1, cannot overflow. */
	cross = (low_low >> 32) + (high_low & 0xFFFFFFFF) + low_high;

	*high = limb1_high * limb2_high + (high_low >> 32) + (cross >> 32);
	return (cross << 32) | (low_low & 0xFFFFFFFF);
#endif
}

/**
 * Divide the 128 bits value <tt>high</tt>:<tt>low</tt> by <tt>divisor</tt>.
 *
 * <p>
 * <tt>high</tt> must be less than <tt>divisor</tt> so that the quotient fits in 64 bits.<br>
 * As a result, <tt>divisor</tt> cannot be zero.
 * </p>
 *
 * <p>
 * The portable version is algorithm divlu from Hacker's Delight (Knuth algorithm D with 32 bits digits).
 * </p>
 *
 * @param remainder Receives the remainder of the division.
 * @return The quotient of the division.
 */
static rt_un64 rt_large_un_div_limbs(rt_un64 high, rt_un64 low, rt_un64 divisor, rt_un64 *remainder)
{
#if defined(RT_DEFINE_VC) && defined(RT_DEFINE_64) && _MSC_VER >= 1920
	return _udiv128(high, low, divisor, remainder);
#elif defined(RT_DEFINE_GCC) && defined(RT_DEFINE_64)
	rt_un64 quotient;

	/* No overflow exception as high < divisor. */
	__asm__(
		"divq %4"
		: "=a"(quotient), "=d"(*remainder)
		: "a"(low), "d"(high), "rm"(divisor)
		: "cc"
	);
	return quotient;
#else
	rt_un64 base = (rt_un64)1 << 32;
	rt_un64 shift = 0;
	rt_un64 divisor_high;
	rt_un64 divisor_low;
	rt_un64 dividend_32;
	rt_un64 dividend_10;
	rt_un64 dividend_1;
	rt_un64 dividend_0;
	rt_un64 dividend_21;
	rt_un64 quotient_1;
	rt_un64 quotient_0;
	rt_un64 remainder_hat;

	/* Normalize so that the most significant bit of the divisor is set. */
	while (!(divisor & ((rt_un64)1 << 63))) {
		divisor <<= 1;
		shift++;
	}
	divisor_high = divisor >> 32;
	divisor_low = divisor & 0xFFFFFFFF;

	dividend_32 = shift ? (high << shift) | (low >> (64 - shift)) : high;
	dividend_10 = low << shift;
	dividend_1 = dividend_10 >> 32;
	dividend_0 = dividend_10 & 0xFFFFFFFF;

	/* Compute the most significant 32 bits digit of the quotient. */
	quotient_1 = dividend_32 / divisor_high;
	remainder_hat = dividend_32 - quotient_1 * divisor_high;
	while (quotient_1 >= base || quotient_1 * divisor_low > (remainder_hat << 32) + dividend_1) {
		quotient_1--;
		remainder_hat += divisor_high;
		if (remainder_hat >= base)
			break;
	}

	/* Wraps modulo 2^64 but the true value fits. */
	dividend_21 = (dividend_32 << 32) + dividend_1 - quotient_1 * divisor;

	/* Compute the least significant 32 bits digit of the quotient. */
	quotient_0 = dividend_21 / divisor_high;
	remainder_hat = dividend_21 - quotient_0 * divisor_high;
	while (quotient_0 >= base || quotient_0 * divisor_low > (remainder_hat << 32) + dividend_0) {
		quotient_0--;
		remainder_hat += divisor_high;
		if (remainder_hat >= base)
			break;
	}

	/* Denormalize the remainder. */
	*remainder = ((dividend_21 << 32) + dividend_0 - quotient_0 * divisor) >> shift;
	return (quotient_1 << 32) + quotient_0;
#endif
}

void rt_large_un_create(struct rt_large_un *large_un, rt_un64 value)
{
	rt_un i;

	large_un->limbs[0] = value;
	for (i = 1; i < RT_LARGE_UN_LIMBS_COUNT; i++)
		large_un->limbs[i] = 0;
}

rt_b rt_large_un_add(const struct rt_large_un *large_un1, const struct rt_large_un *large_un2, struct rt_large_un *result)
{
	rt_un64 carry = 0;
	rt_un64 sum;
	rt_un i;
	rt_b ret;

	for (i = 0; i < RT_LARGE_UN_LIMBS_COUNT; i++) {
		sum = large_un1->limbs[i] + carry;
		carry = sum < carry;
		sum += large_un2->limbs[i];
		carry += sum < large_un2->limbs[i];
		result->limbs[i] = sum;
	}

	ret = carry ? RT_TRUE : RT_FALSE;
	return ret;
}

rt_b rt_large_un_add_un64(const struct rt_large_un *large_un1, rt_un64 un2, struct rt_large_un *result)
{
	rt_un64 carry = un2;
	rt_un64 sum;
	rt_un i;
	rt_b ret;

	for (i = 0; i < RT_LARGE_UN_LIMBS_COUNT; i++) {
		sum = large_un1->limbs[i] + carry;
		carry = sum < carry;
		result->limbs[i] = sum;
	}

	ret = carry ? RT_TRUE : RT_FALSE;
	return ret;
}

rt_b rt_large_un_sub(const struct rt_large_un *large_un1, const struct rt_large_un *large_un2, struct rt_large_un *result)
{
	rt_un64 borrow = 0;
	rt_un64 difference;
	rt_un i;
	rt_b ret;

	for (i = 0; i < RT_LARGE_UN_LIMBS_COUNT; i++) {
		difference = large_un1->limbs[i] - borrow;
		borrow = difference > large_un1->limbs[i];
		/* If the previous line borrowed, difference is 2^64 - 1 and cannot borrow again, so borrow stays at most 1. */
		borrow += difference < large_un2->limbs[i];
		result->limbs[i] = difference - large_un2->limbs[i];
	}

	ret = borrow ? RT_TRUE : RT_FALSE;
	return ret;
}

rt_b rt_large_un_sub_un64(const struct rt_large_un *large_un1, rt_un64 un2, struct rt_large_un *result)
{
	rt_un64 borrow = un2;
	rt_un64 difference;
	rt_un i;
	rt_b ret;

	for (i = 0; i < RT_LARGE_UN_LIMBS_COUNT; i++) {
		difference = large_un1->limbs[i] - borrow;
		borrow = difference > large_un1->limbs[i];
		result->limbs[i] = difference;
	}

	ret = borrow ? RT_TRUE : RT_FALSE;
	return ret;
}

rt_b rt_large_un_mul(const struct rt_large_un *large_un1, const struct rt_large_un *large_un2, struct rt_large_un *result)
{
	/* Product accumulated locally as result can point to an operand. */
	rt_un64 product[RT_LARGE_UN_LIMBS_COUNT];
	rt_un64 carry;
	rt_un64 low;
	rt_un64 high;
	rt_un i, j;
	rt_b ret = RT_FALSE;

	for (i = 0; i < RT_LARGE_UN_LIMBS_COUNT; i++)
		product[i] = 0;

	/* Schoolbook multiplication, truncated to RT_LARGE_UN_LIMBS_COUNT limbs. */
	for (i = 0; i < RT_LARGE_UN_LIMBS_COUNT; i++) {
		if (!large_un1->limbs[i])
			continue;
		carry = 0;
		for (j = 0; j < RT_LARGE_UN_LIMBS_COUNT; j++) {
			if (i + j < RT_LARGE_UN_LIMBS_COUNT) {
				low = rt_large_un_mul_limbs(large_un1->limbs[i], large_un2->limbs[j], &high);
				/* At most (2^64 - 1)^2 + 2 * (2^64 - 1) = 2^128 - 1, high cannot overflow. */
				low += carry;
				high += low < carry;
				low += product[i + j];
				high += low < product[i + j];
				product[i + j] = low;
				carry = high;
			} else if (large_un2->limbs[j]) {
				/* Non-zero product of weight 2^(64 * (i + j)) with i + j >= RT_LARGE_UN_LIMBS_COUNT. */
				ret = RT_TRUE;
			}
		}
		/* Carry out of the most significant limb. */
		if (carry)
			ret = RT_TRUE;
	}

	for (i = 0; i < RT_LARGE_UN_LIMBS_COUNT; i++)
		result->limbs[i] = product[i];

	return ret;
}

rt_b rt_large_un_mul_un64(const struct rt_large_un *large_un1, rt_un64 un2, struct rt_large_un *result)
{
	rt_un64 carry = 0;
	rt_un64 low;
	rt_un64 high;
	rt_un i;
	rt_b ret;

	for (i = 0; i < RT_LARGE_UN_LIMBS_COUNT; i++) {
		low = rt_large_un_mul_limbs(large_un1->limbs[i], un2, &high);
		low += carry;
		/* high is at most 2^64 - 2, cannot overflow. */
		high += low < carry;
		result->limbs[i] = low;
		carry = high;
	}

	ret = carry ? RT_TRUE : RT_FALSE;
	return ret;
}

rt_un64 rt_large_un_div_un64(const struct rt_large_un *large_un1, rt_un64 un2, struct rt_large_un *result)
{
	rt_un64 remainder = 0;
	rt_un i;

	/* From the most significant limb, the remainder of a limb becomes the high part of the next dividend. */
	i = RT_LARGE_UN_LIMBS_COUNT;
	while (i--)
		result->limbs[i] = rt_large_un_div_limbs(remainder, large_un1->limbs[i], un2, &remainder);

	return remainder;
}

void rt_large_un_div(const struct rt_large_un *large_un1, const struct rt_large_un *large_un2, struct rt_large_un *quotient, struct rt_large_un *remainder)
{
	/* Normalized dividend, with an additional limb for the bits shifted out. Becomes the normalized remainder. */
	rt_un64 dividend[RT_LARGE_UN_LIMBS_COUNT + 1];
	rt_un64 divisor[RT_LARGE_UN_LIMBS_COUNT];
	/* Quotient computed locally as quotient can point to an operand. */
	rt_un64 local_quotient[RT_LARGE_UN_LIMBS_COUNT];
	rt_un64 local_remainder;
	rt_un64 quotient_hat;
	rt_un64 remainder_hat;
	rt_un64 carry;
	rt_un64 low;
	rt_un64 high;
	rt_un64 difference;
	rt_un64 sum;
	rt_un divisor_size;
	rt_un shift;
	rt_un i, j;
	rt_b remainder_hat_overflow;

	/* Number of significant limbs of the divisor, at least 1 as the divisor is not zero. */
	divisor_size = RT_LARGE_UN_LIMBS_COUNT;
	while (divisor_size > 1 && !large_un2->limbs[divisor_size - 1])
		divisor_size--;

	if (divisor_size == 1) {
		local_remainder = rt_large_un_div_un64(large_un1, large_un2->limbs[0], quotient);
		if (remainder)
			rt_large_un_create(remainder, local_remainder);
		return;
	}

	/* Knuth algorithm D with 64 bits digits. */

	/* Normalize so that the most significant bit of the divisor is set. */
	shift = 0;
	while (!((large_un2->limbs[divisor_size - 1] << shift) & ((rt_un64)1 << 63)))
		shift++;

	for (i = divisor_size - 1; i > 0; i--)
		divisor[i] = shift ? (large_un2->limbs[i] << shift) | (large_un2->limbs[i - 1] >> (64 - shift)) : large_un2->limbs[i];
	divisor[0] = large_un2->limbs[0] << shift;

	dividend[RT_LARGE_UN_LIMBS_COUNT] = shift ? large_un1->limbs[RT_LARGE_UN_LIMBS_COUNT - 1] >> (64 - shift) : 0;
	for (i = RT_LARGE_UN_LIMBS_COUNT - 1; i > 0; i--)
		dividend[i] = shift ? (large_un1->limbs[i] << shift) | (large_un1->limbs[i - 1] >> (64 - shift)) : large_un1->limbs[i];
	dividend[0] = large_un1->limbs[0] << shift;

	for (i = 0; i < RT_LARGE_UN_LIMBS_COUNT; i++)
		local_quotient[i] = 0;

	j = RT_LARGE_UN_LIMBS_COUNT - divisor_size + 1;
	while (j--) {
		/* Estimate the quotient limb from the two most significant limbs of the current dividend. */
		/* The current dividend is less than divisor * 2^64 so dividend[j + divisor_size] cannot be greater than divisor[divisor_size - 1]. */
		if (dividend[j + divisor_size] == divisor[divisor_size - 1]) {
			/* The estimate would not fit in 64 bits, use 2^64 - 1, remainder_hat is computed accordingly. */
			quotient_hat = RT_TYPE_MAX_UN64;
			remainder_hat = dividend[j + divisor_size - 1] + divisor[divisor_size - 1];
			remainder_hat_overflow = remainder_hat < divisor[divisor_size - 1];
		} else {
			quotient_hat = rt_large_un_div_limbs(dividend[j + divisor_size], dividend[j + divisor_size - 1], divisor[divisor_size - 1], &remainder_hat);
			remainder_hat_overflow = RT_FALSE;
		}

		/* Using the second most significant limb of the divisor, the estimate becomes exact or one too large. */
		while (!remainder_hat_overflow) {
			low = rt_large_un_mul_limbs(quotient_hat, divisor[divisor_size - 2], &high);
			if (high < remainder_hat || (high == remainder_hat && low <= dividend[j + divisor_size - 2]))
				break;
			quotient_hat--;
			remainder_hat += divisor[divisor_size - 1];
			remainder_hat_overflow = remainder_hat < divisor[divisor_size - 1];
		}

		/* Subtract quotient_hat * divisor from the current dividend. */
		carry = 0;
		for (i = 0; i < divisor_size; i++) {
			low = rt_large_un_mul_limbs(quotient_hat, divisor[i], &high);
			/* At most (2^64 - 1)^2 + 2^64 - 1 = 2^64 * (2^64 - 1), high cannot overflow. */
			low += carry;
			high += low < carry;
			difference = dividend[i + j] - low;
			/* If high is 2^64 - 1 then low is zero and there is no borrow, high cannot overflow. */
			high += difference > dividend[i + j];
			dividend[i + j] = difference;
			carry = high;
		}
		difference = dividend[j + divisor_size] - carry;
		if (difference > dividend[j + divisor_size]) {
			/* Rare case where the estimate was one too large, add the divisor back. */
			quotient_hat--;
			carry = 0;
			for (i = 0; i < divisor_size; i++) {
				sum = dividend[i + j] + carry;
				carry = sum < carry;
				sum += divisor[i];
				carry += sum < divisor[i];
				dividend[i + j] = sum;
			}
			/* Wraps modulo 2^64 back to the true value. */
			difference += carry;
		}
		dividend[j + divisor_size] = difference;

		local_quotient[j] = quotient_hat;
	}

	/* Operands are no more read, quotient and remainder can be written. */
	if (remainder) {
		/* Denormalize the remainder, which fits in divisor_size limbs. */
		for (i = 0; i < divisor_size - 1; i++)
			remainder->limbs[i] = shift ? (dividend[i] >> shift) | (dividend[i + 1] << (64 - shift)) : dividend[i];
		remainder->limbs[divisor_size - 1] = dividend[divisor_size - 1] >> shift;
		for (i = divisor_size; i < RT_LARGE_UN_LIMBS_COUNT; i++)
			remainder->limbs[i] = 0;
	}

	for (i = 0; i < RT_LARGE_UN_LIMBS_COUNT; i++)
		quotient->limbs[i] = local_quotient[i];
}

rt_b rt_large_un_is_zero(const struct rt_large_un *large_un)
{
	rt_un64 bits = 0;
	rt_un i;
	rt_b ret;

	for (i = 0; i < RT_LARGE_UN_LIMBS_COUNT; i++)
		bits |= large_un->limbs[i];

	ret = bits ? RT_FALSE : RT_TRUE;
	return ret;
}

rt_n rt_large_un_compare(const struct rt_large_un *large_un1, const struct rt_large_un *large_un2)
{
	rt_un i;
	rt_n ret = 0;

	i = RT_LARGE_UN_LIMBS_COUNT;
	while (i--) {
		if (large_un1->limbs[i] != large_un2->limbs[i]) {
			ret = (large_un1->limbs[i] > large_un2->limbs[i]) ? 1 : -1;
			break;
		}
	}

	return ret;
}
