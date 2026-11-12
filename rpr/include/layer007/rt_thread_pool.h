#ifndef RT_THREAD_POOL_H
#define RT_THREAD_POOL_H

#include "layer000/rt_types.h"

#include "layer004/rt_array.h"
#include "layer006/rt_thread_safe_ring.h"

/**
 * @file
 * Thread pool.
 *
 * <p>
 * Create a thread pool with a specific number of threads and a specific job ring size, then submit jobs to it.
 * </p>
 */

/**
 * Jobs cannot return <tt>RT_FAILED</tt> so errors must be handled differently.
 */
typedef void (*rt_thread_pool_callback_t)(void *parameter);

struct rt_thread_pool {
	struct rt_array threads;
	struct rt_thread_safe_ring thread_safe_ring;
};

/**
 * Create a thread pool.
 *
 * <p>
 * <tt>rt_thread_pool_close</tt> and <tt>rt_thread_pool_free</tt> must not be called if <tt>rt_thread_pool_create</tt> failed.
 * </p>
 *
 * @param ring_capacity Size of the job queue. If full, <tt>rt_thread_pool_submit</tt> blocks.
 */
RT_API rt_s rt_thread_pool_create(struct rt_thread_pool *thread_pool, rt_un threads_count, rt_un ring_capacity, struct rt_heap *heap);

/**
 * Submit a job to the thread pool.
 *
 * <p>
 * Blocks if the ring is full.
 * </p>
 */
RT_API rt_s rt_thread_pool_submit(struct rt_thread_pool *thread_pool, rt_thread_pool_callback_t callback, void *parameter);

/**
 * Close the job ring.
 *
 * <p>
 * Releases blocked calls on <tt>rt_thread_pool_submit</tt>. These calls will return an error.
 * </p>
 *
 * <p>
 * Does not cancel already submitted jobs.
 * </p>
 */
RT_API rt_s rt_thread_pool_close(struct rt_thread_pool *thread_pool);

/**
 * Free the thread pool.
 *
 * <p>
 * Waits for the queued jobs to be executed.
 * </p>
 *
 * <p>
 * Must not be called from inside a job.
 * </p>
 */
RT_API rt_s rt_thread_pool_free(struct rt_thread_pool *thread_pool);

#endif /* RT_THREAD_POOL_H */
