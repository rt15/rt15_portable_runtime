#include <rpr.h>

static void zz_test_thread_pool_callback(void *parameter)
{
	rt_n *counter = (rt_n*)parameter;

	rt_sleep_sleep(10);

	RT_ATOMIC_INCREMENT_AND_GET(*counter);
}

static rt_s zz_test_thread_pool_do(struct rt_heap *heap)
{
	struct rt_thread_pool thread_pool;
	rt_b thread_pool_created = RT_FALSE;
	rt_n counter = 0;
	rt_un i;
	rt_s ret = RT_FAILED;

	if (RT_UNLIKELY(!rt_thread_pool_create(&thread_pool, 3, 5, heap)))
		goto end;
	thread_pool_created = RT_TRUE;

	for (i = 0; i < 10; i++) {
		if (RT_UNLIKELY(!rt_thread_pool_submit(&thread_pool, &zz_test_thread_pool_callback, &counter)))
			goto end;
	}

	if (RT_UNLIKELY(!rt_thread_pool_close(&thread_pool)))
		goto end;

	/* Should fail as the thread pool is closed. */
	if (RT_UNLIKELY(rt_thread_pool_submit(&thread_pool, &zz_test_thread_pool_callback, &counter)))
		goto end;

	ret = RT_OK;
end:
	if (thread_pool_created) {
		if (RT_UNLIKELY(!rt_thread_pool_free(&thread_pool)))
			ret = RT_FAILED;
	}

	if (RT_UNLIKELY(counter != 10))
		ret = RT_FAILED;

	return ret;
}

rt_s zz_test_thread_pool(void)
{
	struct rt_runtime_heap runtime_heap;
	rt_b runtime_heap_created = RT_FALSE;
	rt_s ret = RT_FAILED;

	if (RT_UNLIKELY(!rt_runtime_heap_create(&runtime_heap)))
		goto end;
	runtime_heap_created = RT_TRUE;

	if (RT_UNLIKELY(!zz_test_thread_pool_do(&runtime_heap.heap))) goto end;

	ret = RT_OK;
end:
	if (runtime_heap_created) {
		if (RT_UNLIKELY(!runtime_heap.heap.close(&runtime_heap.heap)))
			ret = RT_FAILED;
	}

	return ret;
}
