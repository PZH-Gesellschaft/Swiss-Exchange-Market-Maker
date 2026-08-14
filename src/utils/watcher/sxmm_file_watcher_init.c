//################################
//### Author: Reymon Dev       ###
//### Date:   13. August. 2026 ###
//### Update: 13. August. 2026 ###
//### License: AGPL-3-or-later ###
//################################

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <sys/inotify.h>
#include <poll.h>
#include <TwsClient.h>

//#################
//### Constants ###
//#################

#define EVENT_SIZE    (sizeof(struct inotify_event))
#define BUFFER_LENGTH (0x400 * (EVENT_SIZE + 16))

//###############
//### Watcher ###
//###############

SXMMStateFile_t sxmm_file_watcher_init(SXMMFileWatcher_t* watcher, const char* file) {

	watcher -> fd = inotify_init1(IN_NONBLOCK);
	
	if (watcher -> fd < 0) {
		perror("inotify_init1");
		return SXMM_ST_WATCHER_ERROR;
	}

	watcher -> wd = inotify_add_watch(watcher -> fd, file, IN_MODIFY | IN_CLOSE_WRITE);

	if (watcher -> wd < 0) {
		perror("inotify_add_watch");
		close(watcher -> fd);
		return SXMM_ST_WATCHER_ERROR;
	}

	return SXMM_ST_WATCHER_SUCCESS;
}