#include "layer002/rt_system_info.h"

#include "layer001/rt_os_headers.h"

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

	/* sysconf returns -1 and sets errno in case of issue. */
	result = sysconf(_SC_NPROCESSORS_ONLN);
	if (RT_UNLIKELY(result == -1))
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

	/* sysconf returns -1 and sets errno in case of issue. */
	page_size = sysconf(_SC_PAGESIZE);
	if (RT_UNLIKELY(page_size == -1))
		goto end;

	physical_pages = sysconf(_SC_PHYS_PAGES);
	if (RT_UNLIKELY(physical_pages == -1))
		goto end;

	available_physical_pages = sysconf(_SC_AVPHYS_PAGES);
	if (RT_UNLIKELY(available_physical_pages == -1))
		goto end;

	/* Cast before multiplying to avoid overflows in 32 bits processes. */
	*total_bytes = (rt_un64)physical_pages * (rt_un64)page_size;
	*available_bytes = (rt_un64)available_physical_pages * (rt_un64)page_size;

#endif

	ret = RT_OK;
end:
	return ret;
}
