#include "layer003/rt_file_mapping.h"

#include "layer001/rt_os_headers.h"
#include "layer002/rt_error.h"

#ifdef RT_DEFINE_WINDOWS
/* Split a size or an offset into the two DWORDs expected by Windows functions. */
#define RT_FILE_MAPPING_HIGH_DWORD(value) ((DWORD)(((rt_un64)(value)) >> 32))
#define RT_FILE_MAPPING_LOW_DWORD(value) ((DWORD)(value))
#endif

rt_s rt_file_mapping_create(struct rt_file_mapping *file_mapping, const rt_char *file_path, enum rt_file_mapping_right file_mapping_right, RT_LINUX_UNUSED rt_un max_size)
{
#ifdef RT_DEFINE_WINDOWS
	DWORD dwDesiredAccess;
	DWORD flProtect;
	HANDLE file_handle;
	rt_b file_handle_created = RT_FALSE;
	LARGE_INTEGER file_size;
	HANDLE file_mapping_handle;
	rt_b file_mapping_handle_created = RT_FALSE;
#else
	int open_flags;
	int file_descriptor;
	rt_b file_descriptor_created = RT_FALSE;
	struct stat file_stat;
#endif
	rt_s ret = RT_FAILED;

#ifdef RT_DEFINE_WINDOWS
	switch (file_mapping_right) {
	case RT_FILE_MAPPING_RIGHT_READ:
		dwDesiredAccess = GENERIC_READ;
		flProtect = PAGE_READONLY;
		break;
	case RT_FILE_MAPPING_RIGHT_READ_WRITE:
		dwDesiredAccess = GENERIC_READ | GENERIC_WRITE;
		flProtect = PAGE_READWRITE;
		break;
	case RT_FILE_MAPPING_RIGHT_EXECUTE_READ:
		dwDesiredAccess = GENERIC_EXECUTE | GENERIC_READ;
		flProtect = PAGE_EXECUTE_READ;
		break;
	case RT_FILE_MAPPING_RIGHT_EXECUTE_READ_WRITE:
		dwDesiredAccess = GENERIC_EXECUTE | GENERIC_READ | GENERIC_WRITE;
		flProtect = PAGE_EXECUTE_READWRITE;
		break;
	default:
		rt_error_set_last(RT_ERROR_BAD_ARGUMENTS);
		goto end;
	}

	/* Returns INVALID_HANDLE_VALUE and sets last error in case of issue. */
	file_handle = CreateFile(file_path, dwDesiredAccess, FILE_SHARE_READ | FILE_SHARE_WRITE, RT_NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, RT_NULL);
	if (RT_UNLIKELY(file_handle == INVALID_HANDLE_VALUE))
		goto end;
	file_handle_created = RT_TRUE;

	/* GetFileSizeEx returns 0 and sets last error in case of issue. */
	if (RT_UNLIKELY(!GetFileSizeEx(file_handle, &file_size)))
		goto end;
#ifdef RT_DEFINE_32
	/* In 32 bits, rt_un cannot hold sizes of 4 GB or more. */
	if (RT_UNLIKELY((rt_un64)file_size.QuadPart > RT_TYPE_MAX_UN)) {
		rt_error_set_last(RT_ERROR_ARITHMETIC_OVERFLOW);
		goto end;
	}
#endif
	file_mapping->file_size = (rt_un)file_size.QuadPart;

	/* Returns null and sets last error in case of issue. */
	file_mapping_handle = CreateFileMapping(file_handle, RT_NULL, flProtect, RT_FILE_MAPPING_HIGH_DWORD(max_size), RT_FILE_MAPPING_LOW_DWORD(max_size), RT_NULL);
	if (RT_UNLIKELY(!file_mapping_handle))
		goto end;
	file_mapping_handle_created = RT_TRUE;

	file_mapping->file_handle = file_handle;
	file_mapping->file_mapping_handle = file_mapping_handle;
	file_mapping->initial_file_size = file_mapping->file_size;
	/* With a max_size of zero, the mapping has the size of the file. */
	file_mapping->max_size = max_size ? max_size : file_mapping->file_size;
#else
	open_flags = O_CLOEXEC;
	switch (file_mapping_right) {
	case RT_FILE_MAPPING_RIGHT_READ:
	case RT_FILE_MAPPING_RIGHT_EXECUTE_READ:
		open_flags |= O_RDONLY;
		break;
	case RT_FILE_MAPPING_RIGHT_READ_WRITE:
	case RT_FILE_MAPPING_RIGHT_EXECUTE_READ_WRITE:
		open_flags |= O_RDWR;
		break;
	default:
		rt_error_set_last(RT_ERROR_BAD_ARGUMENTS);
		goto end;
	}

	/* open returns -1 and sets errno in case of issue. */
	file_descriptor = open(file_path, open_flags);
	if (RT_UNLIKELY(file_descriptor == -1))
		goto end;
	file_descriptor_created = RT_TRUE;

	/* fstat returns -1 and sets errno in case of issue. */
	if (RT_UNLIKELY(fstat(file_descriptor, &file_stat)))
		goto end;
#ifdef RT_DEFINE_32
	/* In 32 bits, rt_un cannot hold sizes of 4 GB or more. off_t is 64 bits thanks to _FILE_OFFSET_BITS. */
	if (RT_UNLIKELY((rt_un64)file_stat.st_size > RT_TYPE_MAX_UN)) {
		rt_error_set_last(RT_ERROR_ARITHMETIC_OVERFLOW);
		goto end;
	}
#endif
	file_mapping->file_size = (rt_un)file_stat.st_size;

	file_mapping->file_descriptor = file_descriptor;
#endif

	ret = RT_OK;
end:
	if (RT_UNLIKELY(!ret)) {
#ifdef RT_DEFINE_WINDOWS
		if (file_mapping_handle_created) {
			CloseHandle(file_mapping_handle);
		}
		if (file_handle_created) {
			CloseHandle(file_handle);
		}
#else
		if (file_descriptor_created) {
			close(file_descriptor);
		}
#endif
	}

	return ret;
}

rt_s rt_file_mapping_set_file_size(struct rt_file_mapping *file_mapping, rt_un size)
{
	rt_s ret = RT_FAILED;

#ifdef RT_DEFINE_WINDOWS
	if (RT_UNLIKELY(size > file_mapping->max_size)) {
		rt_error_set_last(RT_ERROR_BAD_ARGUMENTS);
		goto end;
	}
#else
	/* ftruncate returns -1 and sets errno in case of issue. */
	if (RT_UNLIKELY(ftruncate(file_mapping->file_descriptor, size) == -1))
		goto end;
#endif
	file_mapping->file_size = size;

	ret = RT_OK;
end:
	return ret;
}

rt_s rt_file_mapping_free(struct rt_file_mapping *file_mapping)
{
#ifdef RT_DEFINE_WINDOWS
	rt_un disk_file_size;
	LARGE_INTEGER file_pointer;
#endif
	rt_s ret = RT_OK;

#ifdef RT_DEFINE_WINDOWS
	/* CloseHandle returns 0 and sets last error in case of issue. */
	if (RT_UNLIKELY(!CloseHandle(file_mapping->file_mapping_handle)))
		ret = RT_FAILED;

	/* CreateFileMapping has grown the file to max_size if it was bigger than the file. */
	if (file_mapping->max_size > file_mapping->initial_file_size)
		disk_file_size = file_mapping->max_size;
	else
		disk_file_size = file_mapping->initial_file_size;

	if (file_mapping->file_size != disk_file_size) {

		file_pointer.QuadPart = (LONGLONG)file_mapping->file_size;

		/* SetFilePointerEx returns 0 and sets last error in case of issue. */
		if (RT_UNLIKELY(!SetFilePointerEx(file_mapping->file_handle, file_pointer, RT_NULL, FILE_BEGIN)))
			ret = RT_FAILED;

		if (ret) {
			/* SetEndOfFile returns 0 and sets last error in case of issue. */
			if (RT_UNLIKELY(!SetEndOfFile(file_mapping->file_handle)))
				ret = RT_FAILED;
		}
	}

	if (RT_UNLIKELY(!CloseHandle(file_mapping->file_handle)))
		ret = RT_FAILED;
#else
	/* close returns -1 and sets errno in case of error. */
	if (RT_UNLIKELY(close(file_mapping->file_descriptor) == -1))
		ret = RT_FAILED;
#endif

	return ret;
}

rt_s rt_file_mapping_view_create(struct rt_file_mapping_view *file_mapping_view, struct rt_file_mapping *file_mapping, enum rt_file_mapping_right file_mapping_right, rt_un offset, rt_un size)
{
#ifdef RT_DEFINE_WINDOWS
	DWORD dwDesiredAccess;
#else
	int prot;
#endif
	rt_un view_size;
	void *area;
	rt_s ret = RT_FAILED;

	if (size)
		view_size = size;
	else
		view_size = file_mapping->file_size - offset;

#ifdef RT_DEFINE_WINDOWS

	switch (file_mapping_right) {
	case RT_FILE_MAPPING_RIGHT_READ:
		dwDesiredAccess = FILE_MAP_READ;
		break;
	case RT_FILE_MAPPING_RIGHT_READ_WRITE:
		dwDesiredAccess = FILE_MAP_ALL_ACCESS;
		break;
	case RT_FILE_MAPPING_RIGHT_EXECUTE_READ:
		dwDesiredAccess = FILE_MAP_READ | FILE_MAP_EXECUTE;
		break;
	case RT_FILE_MAPPING_RIGHT_EXECUTE_READ_WRITE:
		dwDesiredAccess = FILE_MAP_ALL_ACCESS | FILE_MAP_EXECUTE;
		break;
	default:
		rt_error_set_last(RT_ERROR_BAD_ARGUMENTS);
		goto end;
	}

	/* Returns null and sets last error in case of issue. */
	area = MapViewOfFile(file_mapping->file_mapping_handle, dwDesiredAccess, RT_FILE_MAPPING_HIGH_DWORD(offset), RT_FILE_MAPPING_LOW_DWORD(offset), view_size);
	if (RT_UNLIKELY(!area))
		goto end;

#else
	switch (file_mapping_right) {
	case RT_FILE_MAPPING_RIGHT_READ:
		prot = PROT_READ;
		break;
	case RT_FILE_MAPPING_RIGHT_READ_WRITE:
		prot = PROT_READ | PROT_WRITE;
		break;
	case RT_FILE_MAPPING_RIGHT_EXECUTE_READ:
		prot = PROT_EXEC | PROT_READ;
		break;
	case RT_FILE_MAPPING_RIGHT_EXECUTE_READ_WRITE:
		prot = PROT_EXEC | PROT_READ | PROT_WRITE;
		break;
	default:
		rt_error_set_last(RT_ERROR_BAD_ARGUMENTS);
		goto end;
	}

	/* mmap returns MAP_FAILED and sets errno in case of issue. */
	area = mmap(RT_NULL, view_size, prot, MAP_SHARED, file_mapping->file_descriptor, offset);
	if (RT_UNLIKELY(area == MAP_FAILED))
		goto end;
#endif

	file_mapping_view->file_mapping = file_mapping;
	file_mapping_view->area = area;
	file_mapping_view->view_size = view_size;

	ret = RT_OK;
end:
	return ret;
}

rt_s rt_file_mapping_view_flush(RT_LINUX_UNUSED struct rt_file_mapping_view *file_mapping_view, void *area, rt_un size)
{
	rt_s ret = RT_FAILED;

#ifdef RT_DEFINE_WINDOWS
	/* FlushViewOfFile returns 0 and sets last error in case of issue. */
	if (RT_UNLIKELY(!FlushViewOfFile(area, size)))
		goto end;

	/* FlushFileBuffers returns 0 and sets last error in case of issue. */
	if (RT_UNLIKELY(!FlushFileBuffers(file_mapping_view->file_mapping->file_handle)))
		goto end;
#else
	/* msync returns -1 and sets errno in case of issue. */
	if (RT_UNLIKELY(msync(area, size, MS_SYNC) == -1))
		goto end;
#endif

	ret = RT_OK;
end:
	return ret;
}

rt_s rt_file_mapping_view_free(struct rt_file_mapping_view *file_mapping_view)
{
	rt_s ret = RT_OK;

#ifdef RT_DEFINE_WINDOWS
	/* UnmapViewOfFile returns 0 and sets last error in case of issue. */
	if (RT_UNLIKELY(!UnmapViewOfFile(file_mapping_view->area)))
		ret = RT_FAILED;
#else
	/* munmap returns -1 and sets errno in case of issue. */
	if (RT_UNLIKELY(munmap(file_mapping_view->area, file_mapping_view->view_size) == -1))
		ret = RT_FAILED;
#endif

	return ret;
}
