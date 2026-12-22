#ifndef RT_DECIMAL_H
#define RT_DECIMAL_H

#include "layer000/rt_types.h"
#include "layer002/rt_large_n.h"

/**
 * @file
 * Fixed-point decimal.
 *
 * <p>
 * The value is <tt>coefficient * 10^-scale</tt>.<br>
 * The scale is preserved: 1.0 and 1.00 have different representations but are considered to be equal.<br>
 * Scale must be less or equal to RT_DECIMAL_MAX_SCALE.
 * </p>
 *
 * <p>
 * The coefficient magnitude must be less than 2^256 (about 1.158 * 10^77).<br>
 * Any number with up to 77 significant digits fits, whatever the scale.
 * </p>
 */

#define RT_DECIMAL_MAX_SCALE 77

struct rt_decimal {
	struct rt_large_n coefficient;
	rt_un scale;
};

/**
 * Initialize <tt>decimal</tt> with <tt>coefficient</tt> and <tt>scale</tt>.
 *
 * @param coefficient If <tt>coefficient</tt> is 100 and <tt>scale</tt> is 2 then the decimal is 1.00.
 */
RT_API rt_s rt_decimal_create(struct rt_decimal *decimal, rt_n64 coefficient, rt_un scale);

/**
 * Initialize <tt>decimal</tt> with <tt>coefficient</tt> and <tt>scale</tt>.
 *
 * <p>
 * <tt>coefficient</tt> can safely point to <tt>decimal->coefficient</tt>.
 * </p>
 */
RT_API rt_s rt_decimal_create_from_large_n(struct rt_decimal *decimal, const struct rt_large_n *coefficient, rt_un scale);

/**
 * Change the scale of a decimal without changing its value.
 *
 * <p>
 * 150 at scale 1 becomes 1500 at scale 2.<br>
 * 125 at scale 2 cannot be changed to scale 1 as it would lose a digit.
 * </p>
 *
 * <p>
 * <tt>result</tt> can safely point to <tt>decimal</tt>.
 * </p>
 *
 * <p>
 * <tt>result</tt> is left unchanged in case of error.
 * </p>
 */
RT_API rt_s rt_decimal_set_scale(const struct rt_decimal *decimal, rt_un scale, struct rt_decimal *result);

/**
 * Add <tt>decimal1</tt> and <tt>decimal2</tt> and store the result in <tt>result</tt>.
 *
 * <p>
 * The scale of the result is the maximum of the scales of <tt>decimal1</tt> and <tt>decimal2</tt>.
 * </p>
 *
 * <p>
 * <tt>result</tt> can safely point to <tt>decimal1</tt> or <tt>decimal2</tt>.
 * </p>
 *
 * <p>
 * <tt>result</tt> is left unchanged in case of error.
 * </p>
 */
RT_API rt_s rt_decimal_add(const struct rt_decimal *decimal1, const struct rt_decimal *decimal2, struct rt_decimal *result);

/**
 * Subtract <tt>decimal2</tt> from <tt>decimal1</tt> and store the result in <tt>result</tt>.
 *
 * <p>
 * The scale of the result is the maximum of the scales of <tt>decimal1</tt> and <tt>decimal2</tt>.
 * </p>
 *
 * <p>
 * <tt>result</tt> can safely point to <tt>decimal1</tt> or <tt>decimal2</tt>.
 * </p>
 *
 * <p>
 * <tt>result</tt> is left unchanged in case of error.
 * </p>
 */
RT_API rt_s rt_decimal_sub(const struct rt_decimal *decimal1, const struct rt_decimal *decimal2, struct rt_decimal *result);

/**
 * Multiply <tt>decimal1</tt> by <tt>decimal2</tt> and store the result in <tt>result</tt>.
 *
 * <p>
 * The scale of the result is the sum of the scales of <tt>decimal1</tt> and <tt>decimal2</tt>.<br>
 * The function fails if the sum is more than <tt>RT_DECIMAL_MAX_SCALE</tt>.<br>
 * If the operands may have useless trailing zeros, consider calling <tt>rt_decimal_normalize</tt> on them first.<br>
 * It reduces the scale and the coefficient of the result, avoiding failures such as 0.5 at scale 40 multiplied by 2.0 at scale 40.
 * </p>
 *
 * <p>
 * <tt>result</tt> can safely point to <tt>decimal1</tt> or <tt>decimal2</tt>.
 * </p>
 *
 * <p>
 * <tt>result</tt> is left unchanged in case of error.
 * </p>
 */
RT_API rt_s rt_decimal_mul(const struct rt_decimal *decimal1, const struct rt_decimal *decimal2, struct rt_decimal *result);

/**
 * Store the opposite of <tt>decimal</tt> in <tt>result</tt>.
 *
 * <p>
 * <tt>result</tt> can safely point to <tt>decimal</tt>.
 * </p>
 */
RT_API void rt_decimal_negate(const struct rt_decimal *decimal, struct rt_decimal *result);

/**
 * @return RT_TRUE if <tt>decimal</tt> is zero.
 */
RT_API rt_b rt_decimal_is_zero(const struct rt_decimal *decimal);

/**
 * Compare <tt>decimal1</tt> and <tt>decimal2</tt>.
 *
 * <p>
 * 1.0 is considered to be equal to 1.00.
 * </p>
 *
 * @return A negative value if <tt>decimal1</tt> is less than <tt>decimal2</tt>, zero if they are equal, a positive value if <tt>decimal1</tt> is greater than <tt>decimal2</tt>.
 */
RT_API rt_n rt_decimal_compare(const struct rt_decimal *decimal1, const struct rt_decimal *decimal2);

/**
 * Adjust the scale to get rid of trailing zeros.
 *
 * <p>
 * 1.500 becomes 15 at scale 1.<br>
 * 1500 at scale 0 is left unchanged.<br>
 * 0.000 becomes 0 at scale 0.
 * </p>
 *
 * <p>
 * <tt>result</tt> can safely point to <tt>decimal</tt>.
 * </p>
 */
RT_API void rt_decimal_normalize(const struct rt_decimal *decimal, struct rt_decimal *result);

#endif /* RT_DECIMAL_H */
