/* 7-Zip asks sysinfo() for the amount of RAM to size its buffers; Emscripten
   declares it but has no implementation.  Report a modest machine. */
#include <string.h>
#include <sys/sysinfo.h>

int sysinfo (struct sysinfo *info)
{
	memset (info, 0, sizeof (*info));
	info->totalram = 2048ul << 20;
	info->freeram = 1024ul << 20;
	info->mem_unit = 1;
	info->procs = 1;
	return 0;
}
