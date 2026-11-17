#include <rpr.h>

rt_s zz_manual_test_system_info(void)
{
	rt_char buffer[RT_CHAR_HALF_BIG_STRING_SIZE];
	rt_un buffer_size;
	rt_un logical_cpu_count;
	rt_un64 total_bytes;
	rt_un64 available_bytes;
	rt_s ret = RT_FAILED;

	if (RT_UNLIKELY(!rt_system_info_get_logical_cpu_count(&logical_cpu_count))) goto end;

	buffer_size = 20;
	if (RT_UNLIKELY(!rt_char_copy(_R("Logical CPU count = "), buffer_size, buffer, RT_CHAR_HALF_BIG_STRING_SIZE))) goto end;
	if (RT_UNLIKELY(!rt_char_append_un(logical_cpu_count, 10, buffer, RT_CHAR_HALF_BIG_STRING_SIZE, &buffer_size))) goto end;
	if (RT_UNLIKELY(!rt_char_append_char(_R('\n'), buffer, RT_CHAR_HALF_BIG_STRING_SIZE, &buffer_size))) goto end;
	if (RT_UNLIKELY(!rt_console_write_str_with_size(buffer, buffer_size))) goto end;

	if (RT_UNLIKELY(!rt_system_info_get_physical_memory(&total_bytes, &available_bytes))) goto end;
	if (RT_UNLIKELY(!total_bytes || available_bytes > total_bytes)) goto end;

	buffer_size = 29;
	if (RT_UNLIKELY(!rt_char_copy(_R("Total physical memory (MB) = "), buffer_size, buffer, RT_CHAR_HALF_BIG_STRING_SIZE))) goto end;
	if (RT_UNLIKELY(!rt_char_append_un((rt_un)(total_bytes / (1024 * 1024)), 10, buffer, RT_CHAR_HALF_BIG_STRING_SIZE, &buffer_size))) goto end;
	if (RT_UNLIKELY(!rt_char_append_char(_R('\n'), buffer, RT_CHAR_HALF_BIG_STRING_SIZE, &buffer_size))) goto end;
	if (RT_UNLIKELY(!rt_console_write_str_with_size(buffer, buffer_size))) goto end;

	buffer_size = 33;
	if (RT_UNLIKELY(!rt_char_copy(_R("Available physical memory (MB) = "), buffer_size, buffer, RT_CHAR_HALF_BIG_STRING_SIZE))) goto end;
	if (RT_UNLIKELY(!rt_char_append_un((rt_un)(available_bytes / (1024 * 1024)), 10, buffer, RT_CHAR_HALF_BIG_STRING_SIZE, &buffer_size))) goto end;
	if (RT_UNLIKELY(!rt_char_append_char(_R('\n'), buffer, RT_CHAR_HALF_BIG_STRING_SIZE, &buffer_size))) goto end;
	if (RT_UNLIKELY(!rt_console_write_str_with_size(buffer, buffer_size))) goto end;

	ret = RT_OK;
end:
	return ret;
}
