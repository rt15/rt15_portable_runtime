#ifndef RT_SYSTEM_INFO_H
#define RT_SYSTEM_INFO_H

#include "layer000/rt_types.h"

/**
 * Line size of the level 1 data cache, in bytes, for most x86 and ARM processors.
 *
 * <p>
 * Useful to pad data written by different threads to avoid false sharing.<br>
 * It is a compile-time constant so that it can be used in structures declarations.
 * </p>
 */
#define RT_SYSTEM_INFO_CACHE_LINE_SIZE 64

RT_API rt_s rt_system_info_get_logical_cpu_count(rt_un *logical_cpu_count);

/**
 * Retrieve the total amount of physical memory and the amount currently available.
 *
 * <p>
 * Under Windows, available memory includes the standby list (file cache that can be reclaimed).<br>
 * Under Linux, it is the free memory only (<tt>_SC_AVPHYS_PAGES</tt>), which excludes the page cache and is therefore usually much lower than <tt>MemAvailable</tt> from <tt>/proc/meminfo</tt>.
 * </p>
 */
RT_API rt_s rt_system_info_get_physical_memory(rt_un64 *total_bytes, rt_un64 *available_bytes);

#endif /* RT_SYSTEM_INFO_H */
