#include "layer002/rt_system_info.h"

#include "layer001/rt_os_headers.h"

#ifndef RT_DEFINE_WINDOWS

/**
 * Call sysconf and make sure that errno is set in case of failure.
 *
 * <p>
 * sysconf returns -1 in case of issue but sets errno only if <tt>name</tt> is invalid.<br>
 * If there is no definite value, it returns -1 without changing errno.
 * </p>
 */
static rt_s rt_system_info_sysconf(int name, long *value)
{
	rt_s ret = RT_FAILED;

	errno = 0;
	*value = sysconf(name);
	if (RT_UNLIKELY(*value == -1)) {
		if (!errno)
			errno = ENOTSUP;
		goto end;
	}

	ret = RT_OK;
end:
	return ret;
}

#endif

rt_s rt_system_info_get_logical_cpu_count(rt_un *logical_cpu_count)
{
#ifdef RT_DEFINE_WINDOWS
	SYSTEM_INFO system_info;
#else
	long result;
	rt_s ret = RT_FAILED;
#endif

#ifdef RT_DEFINE_WINDOWS

	/* GetSystemInfo cannot fail. */
	GetSystemInfo(&system_info);
	*logical_cpu_count = system_info.dwNumberOfProcessors;
	return RT_OK;

#else

	if (RT_UNLIKELY(!rt_system_info_sysconf(_SC_NPROCESSORS_ONLN, &result)))
		goto end;

	*logical_cpu_count = (rt_un)result;

	ret = RT_OK;
end:
	return ret;
#endif
}

rt_s rt_system_info_get_physical_memory(rt_un64 *total_bytes, rt_un64 *available_bytes)
{
#ifdef RT_DEFINE_WINDOWS
	MEMORYSTATUSEX memory_status;
#else
	long page_size;
	long physical_pages;
	long available_physical_pages;
#endif
	rt_s ret = RT_FAILED;

#ifdef RT_DEFINE_WINDOWS

	memory_status.dwLength = sizeof(memory_status);
	/* Returns 0 and set last error in case of issue. */
	if (RT_UNLIKELY(!GlobalMemoryStatusEx(&memory_status)))
		goto end;

	*total_bytes = memory_status.ullTotalPhys;
	*available_bytes = memory_status.ullAvailPhys;

#else

	if (RT_UNLIKELY(!rt_system_info_sysconf(_SC_PAGESIZE, &page_size)))
		goto end;
	if (RT_UNLIKELY(!rt_system_info_sysconf(_SC_PHYS_PAGES, &physical_pages)))
		goto end;
	if (RT_UNLIKELY(!rt_system_info_sysconf(_SC_AVPHYS_PAGES, &available_physical_pages)))
		goto end;

	/* Cast before multiplying to avoid overflows in 32 bits processes. */
	*total_bytes = (rt_un64)physical_pages * (rt_un64)page_size;
	*available_bytes = (rt_un64)available_physical_pages * (rt_un64)page_size;

#endif

	ret = RT_OK;
end:
	return ret;
}
