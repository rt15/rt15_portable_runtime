#ifndef RT_FILE_MAPPING_H
#define RT_FILE_MAPPING_H

#include "layer000/rt_types.h"

/**
 * @file
 * File mapping.
 *
 * <p>
 * Allows mapping a file into memory.<br>
 * Reading/writing through the resulting pointer reads/writes to the file.<br>
 * The mapping is shared: other processes mapping or reading the same file see the modifications immediately.
 * </p>
 *
 * <p>
 * You first have to call <tt>rt_file_mapping_create</tt> to obtain a <tt>rt_file_mapping</tt>.<br>
 * Then you can call <tt>rt_file_mapping_view_create</tt> with this <tt>rt_file_mapping</tt> to obtain a <tt>rt_file_mapping_view</tt>.<br>
 * Then you can read/write to the file using <tt>rt_file_mapping_view.area</tt>.<br>
 * Finally, free the views with <tt>rt_file_mapping_view_free</tt>, then the mapping with <tt>rt_file_mapping_free</tt>.
 * </p>
 */

struct rt_file_mapping {
#ifdef RT_DEFINE_WINDOWS
	rt_h file_handle;
	rt_h file_mapping_handle;
	rt_un initial_file_size;
	rt_un max_size;
#else
	rt_n32 file_descriptor;
#endif
	/* Current logical size of the file, updated by rt_file_mapping_set_file_size. */
	rt_un file_size;
};

struct rt_file_mapping_view {
	struct rt_file_mapping *file_mapping;
	void *area;
	rt_un view_size;
};

enum rt_file_mapping_right {
	RT_FILE_MAPPING_RIGHT_READ = 1,
	RT_FILE_MAPPING_RIGHT_READ_WRITE,
	RT_FILE_MAPPING_RIGHT_EXECUTE_READ,
	RT_FILE_MAPPING_RIGHT_EXECUTE_READ_WRITE
};

/**
 * Create a file mapping that can then be used as argument for <tt>rt_file_mapping_view_create</tt>.
 *
 * @param file_path The file must exist.
 * @param max_size Can be 0 to map the whole file. Under Windows, if bigger than the file size, the file is (potentially temporarily) extended to match <tt>max_size</tt>. Ignored under Linux.
 */
RT_API rt_s rt_file_mapping_create(struct rt_file_mapping *file_mapping, const rt_char *file_path, enum rt_file_mapping_right file_mapping_right, rt_un max_size);

/**
 * Change the size of the file.
 *
 * <p>
 * Under Linux, the file is truncated or extended instantly.<br>
 * Under Windows, the file size is only applied during <tt>rt_file_mapping_free</tt> call.
 * </p>
 *
 * @param size Must be less or equal to <tt>rt_file_mapping_create</tt> <tt>max_size</tt>.
 */
RT_API rt_s rt_file_mapping_set_file_size(struct rt_file_mapping *file_mapping, rt_un size);

/**
 * <p>
 * Free all corresponding <tt>rt_file_mapping_view</tt> first.
 * </p>
 */
RT_API rt_s rt_file_mapping_free(struct rt_file_mapping *file_mapping);

/**
 * Maps from <tt>offset</tt> to <tt>offset</tt> + <tt>size</tt> and puts the address in <tt>file_mapping_view->area</tt>.
 *
 * <p>
 * To access data at an arbitrary position, round the offset down to allocation granularity, map from there, and add the difference to <tt>area</tt>.
 * </p>
 * @param offset Must be a multiple of <tt>rt_virtual_memory_get_allocation_granularity()</tt>.
 * @param size Can be 0 to map from <tt>offset</tt> to the end of the file.
 */
RT_API rt_s rt_file_mapping_view_create(struct rt_file_mapping_view *file_mapping_view, struct rt_file_mapping *file_mapping, enum rt_file_mapping_right file_mapping_right, rt_un offset, rt_un size);

/**
 * Flush what is in memory into the file and wait for the data to be on disk.
 *
 * <p>
 * You can flush a sub-range of a view.<br>
 * Only flush memory from <tt>area</tt> to <tt>area</tt> + <tt>size</tt>.
 * </p>
 *
 * <p>
 * Calling <tt>rt_file_mapping_view_flush</tt> is not mandatory.<br>
 * It is interesting only if you want the write to be done even if the operating system crashes.
 * </p>
 *
 * <p>
 * Do not flush a read-only mapping.
 * </p>
 *
 * @param area Must be a multiple of <tt>rt_virtual_memory_get_page_size()</tt>.
 */
RT_API rt_s rt_file_mapping_view_flush(struct rt_file_mapping_view *file_mapping_view, void *area, rt_un size);

/**
 * Unmap the view.
 *
 * <p>
 * Modified pages are not lost: they are still written to the file later by the operating system.
 * </p>
 */
RT_API rt_s rt_file_mapping_view_free(struct rt_file_mapping_view *file_mapping_view);

#endif /* RT_FILE_MAPPING_H */
