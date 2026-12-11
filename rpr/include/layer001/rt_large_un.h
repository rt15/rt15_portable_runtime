#ifndef RT_LARGE_UN_H
#define RT_LARGE_UN_H

#include "layer000/rt_types.h"

/**
 * @file
 * Unsigned large integers.
 *
 * <p>
 * Base 2^64.<br>
 * Maximum value: 2^256 - 1, all 77 digit numbers fit.<br>
 * limbs[0] is the least significant limb.
 * </p>
 */

#define RT_LARGE_UN_LIMBS_COUNT 4

struct rt_large_un {
	rt_un64 limbs[RT_LARGE_UN_LIMBS_COUNT];
};

/**
 * Initialize <tt>large_un</tt> with <tt>value</tt>.
 */
RT_API void rt_large_un_create(struct rt_large_un *large_un, rt_un64 value);

/**
 * Add <tt>large_un1</tt> and <tt>large_un2</tt> and store the result in <tt>result</tt>.
 *
 * <p>
 * <tt>result</tt> can safely point to an operand.
 * </p>
 *
 * @return RT_TRUE if the result wrapped modulo 2^256.
 */
RT_API rt_b rt_large_un_add(const struct rt_large_un *large_un1, const struct rt_large_un *large_un2, struct rt_large_un *result);

/**
 * Add <tt>large_un1</tt> and <tt>un2</tt> and store the result in <tt>result</tt>.
 *
 * <p>
 * <tt>result</tt> can safely point to <tt>large_un1</tt>.
 * </p>
 *
 * @return RT_TRUE if the result wrapped modulo 2^256.
 */
RT_API rt_b rt_large_un_add_un64(const struct rt_large_un *large_un1, rt_un64 un2, struct rt_large_un *result);

/**
 * Subtract <tt>large_un2</tt> from <tt>large_un1</tt> and store the result in <tt>result</tt>.
 *
 * <p>
 * <tt>result</tt> can safely point to an operand.
 * </p>
 *
 * @return RT_TRUE if the result wrapped modulo 2^256 (<tt>large_un1</tt> was less than <tt>large_un2</tt>).
 */
RT_API rt_b rt_large_un_sub(const struct rt_large_un *large_un1, const struct rt_large_un *large_un2, struct rt_large_un *result);

/**
 * Subtract <tt>un2</tt> from <tt>large_un1</tt> and store the result in <tt>result</tt>.
 *
 * <p>
 * <tt>result</tt> can safely point to <tt>large_un1</tt>.
 * </p>
 *
 * @return RT_TRUE if the result wrapped modulo 2^256 (<tt>large_un1</tt> was less than <tt>un2</tt>).
 */
RT_API rt_b rt_large_un_sub_un64(const struct rt_large_un *large_un1, rt_un64 un2, struct rt_large_un *result);

/**
 * Multiply <tt>large_un1</tt> by <tt>large_un2</tt> and store the result in <tt>result</tt>.
 *
 * <p>
 * <tt>result</tt> can safely point to an operand.
 * </p>
 *
 * @return RT_TRUE if the result wrapped modulo 2^256.
 */
RT_API rt_b rt_large_un_mul(const struct rt_large_un *large_un1, const struct rt_large_un *large_un2, struct rt_large_un *result);

/**
 * Multiply <tt>large_un1</tt> by <tt>un2</tt> and store the result in <tt>result</tt>.
 *
 * <p>
 * <tt>result</tt> can safely point to <tt>large_un1</tt>.
 * </p>
 *
 * @return RT_TRUE if the result wrapped modulo 2^256.
 */
RT_API rt_b rt_large_un_mul_un64(const struct rt_large_un *large_un1, rt_un64 un2, struct rt_large_un *result);

/**
 * Divide <tt>large_un1</tt> by <tt>un2</tt> and store the quotient in <tt>result</tt>.
 *
 * <p>
 * <tt>un2</tt> must not be zero.<br>
 * <tt>result</tt> can safely point to <tt>large_un1</tt>.
 * </p>
 *
 * @return The remainder of the division.
 */
RT_API rt_un64 rt_large_un_div_un64(const struct rt_large_un *large_un1, rt_un64 un2, struct rt_large_un *result);

/**
 * Divide <tt>large_un1</tt> by <tt>large_un2</tt>, store the quotient in <tt>quotient</tt> and the remainder in <tt>remainder</tt>.
 *
 * <p>
 * <tt>large_un2</tt> must not be zero.<br>
 * <tt>quotient</tt> and <tt>remainder</tt> can safely point to operands but must not point to the same structure.<br>
 * <tt>remainder</tt> can be RT_NULL if the remainder is not needed.
 * </p>
 */
RT_API void rt_large_un_div(const struct rt_large_un *large_un1, const struct rt_large_un *large_un2, struct rt_large_un *quotient, struct rt_large_un *remainder);

/**
 * @return RT_TRUE if <tt>large_un</tt> is zero.
 */
RT_API rt_b rt_large_un_is_zero(const struct rt_large_un *large_un);

/**
 * Compare <tt>large_un1</tt> and <tt>large_un2</tt>.
 *
 * @return A negative value if <tt>large_un1</tt> is less than <tt>large_un2</tt>, zero if they are equal, a positive value if <tt>large_un1</tt> is greater than <tt>large_un2</tt>.
 */
RT_API rt_n rt_large_un_compare(const struct rt_large_un *large_un1, const struct rt_large_un *large_un2);

#endif /* RT_LARGE_UN_H */
