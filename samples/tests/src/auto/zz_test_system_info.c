#include <rpr.h>

rt_s zz_test_system_info(void)
{
	rt_un logical_cpu_count;
	rt_un64 total_bytes;
	rt_un64 available_bytes;
	rt_s ret = RT_FAILED;

	if (RT_UNLIKELY(!rt_system_info_get_logical_cpu_count(&logical_cpu_count))) goto end;
	if (RT_UNLIKELY(!logical_cpu_count)) goto end;

	if (RT_UNLIKELY(!rt_system_info_get_physical_memory(&total_bytes, &available_bytes))) goto end;
	if (RT_UNLIKELY(!total_bytes || available_bytes > total_bytes)) goto end;

	ret = RT_OK;
end:
	return ret;
}
