#ifndef RT_LARGE_N_H
#define RT_LARGE_N_H

#include "layer000/rt_types.h"
#include "layer001/rt_large_un.h"

/**
 * @file
 * Signed large integers.
 *
 * <p>
 * Sign and magnitude, the magnitude being a <tt>rt_large_un</tt>.<br>
 * Range: -(2^256 - 1) to 2^256 - 1, all 77 digit numbers fit.<br>
 * Zero is never negative: <tt>negative</tt> must be RT_FALSE when <tt>magnitude</tt> is zero.<br>
 * All functions ensure this, it must also be ensured if the fields are set manually.
 * </p>
 *
 * <p>
 * When an operation wraps, the magnitude of the result is the true magnitude modulo 2^256 and the sign of the result is the true sign (unless the magnitude wrapped to zero).
 * </p>
 */

struct rt_large_n {
	struct rt_large_un magnitude;
	rt_b negative;
};

/**
 * Initialize <tt>large_n</tt> with <tt>value</tt>.
 */
RT_API void rt_large_n_create(struct rt_large_n *large_n, rt_n64 value);

/**
 * Initialize <tt>large_n</tt> with <tt>magnitude</tt> and <tt>negative</tt>.
 *
 * <p>
 * If <tt>magnitude</tt> is zero, <tt>large_n</tt> is set to zero whatever the value of <tt>negative</tt>.<br>
 * <tt>magnitude</tt> can safely point to <tt>large_n->magnitude</tt>.
 * </p>
 */
RT_API void rt_large_n_create_from_large_un(struct rt_large_n *large_n, const struct rt_large_un *magnitude, rt_b negative);

/**
 * Add <tt>large_n1</tt> and <tt>large_n2</tt> and store the result in <tt>result</tt>.
 *
 * <p>
 * <tt>result</tt> can safely point to an operand.
 * </p>
 *
 * @return RT_TRUE if the magnitude of the result wrapped modulo 2^256.
 */
RT_API rt_b rt_large_n_add(const struct rt_large_n *large_n1, const struct rt_large_n *large_n2, struct rt_large_n *result);

/**
 * Add <tt>large_n1</tt> and <tt>n2</tt> and store the result in <tt>result</tt>.
 *
 * <p>
 * <tt>result</tt> can safely point to <tt>large_n1</tt>.
 * </p>
 *
 * @return RT_TRUE if the magnitude of the result wrapped modulo 2^256.
 */
RT_API rt_b rt_large_n_add_n64(const struct rt_large_n *large_n1, rt_n64 n2, struct rt_large_n *result);

/**
 * Subtract <tt>large_n2</tt> from <tt>large_n1</tt> and store the result in <tt>result</tt>.
 *
 * <p>
 * <tt>result</tt> can safely point to an operand.
 * </p>
 *
 * @return RT_TRUE if the magnitude of the result wrapped modulo 2^256.
 */
RT_API rt_b rt_large_n_sub(const struct rt_large_n *large_n1, const struct rt_large_n *large_n2, struct rt_large_n *result);

/**
 * Subtract <tt>n2</tt> from <tt>large_n1</tt> and store the result in <tt>result</tt>.
 *
 * <p>
 * <tt>result</tt> can safely point to <tt>large_n1</tt>.
 * </p>
 *
 * @return RT_TRUE if the magnitude of the result wrapped modulo 2^256.
 */
RT_API rt_b rt_large_n_sub_n64(const struct rt_large_n *large_n1, rt_n64 n2, struct rt_large_n *result);

/**
 * Multiply <tt>large_n1</tt> by <tt>large_n2</tt> and store the result in <tt>result</tt>.
 *
 * <p>
 * <tt>result</tt> can safely point to an operand.
 * </p>
 *
 * @return RT_TRUE if the magnitude of the result wrapped modulo 2^256.
 */
RT_API rt_b rt_large_n_mul(const struct rt_large_n *large_n1, const struct rt_large_n *large_n2, struct rt_large_n *result);

/**
 * Multiply <tt>large_n1</tt> by <tt>n2</tt> and store the result in <tt>result</tt>.
 *
 * <p>
 * <tt>result</tt> can safely point to <tt>large_n1</tt>.
 * </p>
 *
 * @return RT_TRUE if the magnitude of the result wrapped modulo 2^256.
 */
RT_API rt_b rt_large_n_mul_n64(const struct rt_large_n *large_n1, rt_n64 n2, struct rt_large_n *result);

/**
 * Divide <tt>large_n1</tt> by <tt>n2</tt> and store the quotient in <tt>result</tt>.
 *
 * <p>
 * The quotient is truncated toward zero and the remainder has the sign of <tt>large_n1</tt>, like C99 <tt>/</tt> and <tt>%</tt> operators.<br>
 * <tt>n2</tt> must not be zero.<br>
 * <tt>result</tt> can safely point to <tt>large_n1</tt>.
 * </p>
 *
 * @return The remainder of the division.
 */
RT_API rt_n64 rt_large_n_div_n64(const struct rt_large_n *large_n1, rt_n64 n2, struct rt_large_n *result);

/**
 * Divide <tt>large_n1</tt> by <tt>large_n2</tt>, store the quotient in <tt>quotient</tt> and the remainder in <tt>remainder</tt>.
 *
 * <p>
 * The quotient is truncated toward zero and the remainder has the sign of <tt>large_n1</tt>, like C99 <tt>/</tt> and <tt>%</tt> operators.<br>
 * <tt>large_n2</tt> must not be zero.<br>
 * <tt>quotient</tt> and <tt>remainder</tt> can safely point to operands but must not point to the same structure.<br>
 * <tt>remainder</tt> can be RT_NULL if the remainder is not needed.
 * </p>
 */
RT_API void rt_large_n_div(const struct rt_large_n *large_n1, const struct rt_large_n *large_n2, struct rt_large_n *quotient, struct rt_large_n *remainder);

/**
 * Store the opposite of <tt>large_n</tt> in <tt>result</tt>.
 *
 * <p>
 * <tt>result</tt> can safely point to <tt>large_n</tt>.
 * </p>
 */
RT_API void rt_large_n_negate(const struct rt_large_n *large_n, struct rt_large_n *result);

/**
 * @return RT_TRUE if <tt>large_n</tt> is zero.
 */
RT_API rt_b rt_large_n_is_zero(const struct rt_large_n *large_n);

/**
 * @return RT_TRUE if <tt>large_n</tt> is strictly negative.
 */
RT_API rt_b rt_large_n_is_negative(const struct rt_large_n *large_n);

/**
 * Compare <tt>large_n1</tt> and <tt>large_n2</tt>.
 *
 * @return A negative value if <tt>large_n1</tt> is less than <tt>large_n2</tt>, zero if they are equal, a positive value if <tt>large_n1</tt> is greater than <tt>large_n2</tt>.
 */
RT_API rt_n rt_large_n_compare(const struct rt_large_n *large_n1, const struct rt_large_n *large_n2);

#endif /* RT_LARGE_N_H */
