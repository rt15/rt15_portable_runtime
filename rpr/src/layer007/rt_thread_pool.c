#include "layer007/rt_thread_pool.h"

#include "layer002/rt_error.h"
#include "layer003/rt_thread.h"

struct rt_thread_pool_job {
	rt_thread_pool_callback_t callback;
	void *parameter;
};

static rt_un32 RT_STDCALL rt_thread_pool_thread_callback(void *parameter)
{
	struct rt_thread_pool *thread_pool = (struct rt_thread_pool*)parameter;
	struct rt_thread_safe_ring *thread_safe_ring = &thread_pool->thread_safe_ring;
	struct rt_thread_pool_job thread_pool_job;
	rt_b closed;
	rt_s ret = RT_FAILED;

	while (RT_TRUE) {
		if (RT_UNLIKELY(!rt_thread_safe_ring_pop(thread_safe_ring, &thread_pool_job, &closed)))
			goto end;

		if (closed)
			break;

		thread_pool_job.callback(thread_pool_job.parameter);
	}

	ret = RT_OK;
end:
	return ret;
}

rt_s rt_thread_pool_create(struct rt_thread_pool *thread_pool, rt_un threads_count, rt_un ring_capacity, struct rt_heap *heap)
{
	rt_b threads_array_created = RT_FALSE;
	struct rt_thread *threads = RT_NULL;
	rt_un created_threads_count = 0;
	rt_b thread_safe_ring_created = RT_FALSE;
	rt_un i;
	rt_s ret = RT_FAILED;

	if (RT_UNLIKELY(!threads_count)) {
		rt_error_set_last(RT_ERROR_BAD_ARGUMENTS);
		goto end;
	}

	/* Create the array of threads. */
	if (RT_UNLIKELY(!rt_array_create(&thread_pool->threads, threads_count, sizeof(struct rt_thread), heap)))
		goto end;
	threads_array_created = RT_TRUE;

	threads = (struct rt_thread*)thread_pool->threads.items;

	if (RT_UNLIKELY(!rt_thread_safe_ring_create(&thread_pool->thread_safe_ring, ring_capacity, sizeof(struct rt_thread_pool_job), heap)))
		goto end;
	thread_safe_ring_created = RT_TRUE;

	/* Create the threads. */
	for (i = 0; i < threads_count; i++) {
		if (RT_UNLIKELY(!rt_thread_create(&threads[i], &rt_thread_pool_thread_callback, thread_pool)))
			goto end;
		created_threads_count++;
	}

	ret = RT_OK;
end:
	if (RT_UNLIKELY(!ret)) {
		if (thread_safe_ring_created)
			rt_thread_safe_ring_close(&thread_pool->thread_safe_ring);

		for (i = 0; i < created_threads_count; i++)
			rt_thread_join(&threads[i]);

		for (i = 0; i < created_threads_count; i++)
			rt_thread_free(&threads[i]);

		if (threads_array_created)
			rt_array_free(&thread_pool->threads);

		if (thread_safe_ring_created)
			rt_thread_safe_ring_free(&thread_pool->thread_safe_ring);
	}
	return ret;
}

rt_s rt_thread_pool_submit(struct rt_thread_pool *thread_pool, rt_thread_pool_callback_t callback, void *parameter)
{
	struct rt_thread_safe_ring *thread_safe_ring = &thread_pool->thread_safe_ring;
	struct rt_thread_pool_job thread_pool_job;
	rt_s ret = RT_FAILED;

	thread_pool_job.callback = callback;
	thread_pool_job.parameter = parameter;

	if (RT_UNLIKELY(!rt_thread_safe_ring_push(thread_safe_ring, &thread_pool_job)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

rt_s rt_thread_pool_close(struct rt_thread_pool *thread_pool)
{
	struct rt_thread_safe_ring *thread_safe_ring = &thread_pool->thread_safe_ring;
	rt_s ret = RT_FAILED;

	if (RT_UNLIKELY(!rt_thread_safe_ring_close(thread_safe_ring)))
		goto end;

	ret = RT_OK;
end:
	return ret;
}

rt_s rt_thread_pool_free(struct rt_thread_pool *thread_pool)
{
	struct rt_thread_safe_ring *thread_safe_ring = &thread_pool->thread_safe_ring;
	struct rt_thread *threads = (struct rt_thread*)thread_pool->threads.items;
	rt_un threads_count = thread_pool->threads.size;
	rt_un i;
	rt_s ret = RT_OK;

	if (RT_UNLIKELY(!rt_thread_safe_ring_close(thread_safe_ring)))
		ret = RT_FAILED;

	/* Attempt to free the rest only if rt_thread_safe_ring_close succeeded. */
	if (ret) {
		for (i = 0; i < threads_count; i++) {
			if (RT_UNLIKELY(!rt_thread_join_and_check(&threads[i])))
				ret = RT_FAILED;
		}

		for (i = 0; i < threads_count; i++) {
			if (RT_UNLIKELY(!rt_thread_free(&threads[i])))
				ret = RT_FAILED;
		}

		if (RT_UNLIKELY(!rt_array_free(&thread_pool->threads)))
			ret = RT_FAILED;

		if (RT_UNLIKELY(!rt_thread_safe_ring_free(thread_safe_ring)))
			ret = RT_FAILED;
	}

	return ret;
}
