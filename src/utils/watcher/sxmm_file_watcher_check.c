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

//#############
//### Check ###
//#############

SXMMStateFile_t sxmm_file_watcher_check(SXMMFileWatcher_t* watcher) {

	char buffer[BUFFER_LENGTH];
	struct pollfd pfd = {
	
		.fd     = watcher -> fd,
		.events = POLLIN
	};

	int ret = poll(&pfd, 1, 0); // timeout equal zero (non block)
	
	if (ret < 0) {
		if (errno == EINTR) return SXMM_ST_WATCHER_SUCCESS;
		perror("poll");
		return SXMM_ST_WATCHER_ERROR;
	}
	
	if (ret == 0 || !(pfd.revents & POLLIN))
		return SXMM_ST_WATCHER_NO_CHANGES;

	ssize_t len = read(watcher->fd, buffer, BUFFER_LENGTH);
	
	if (len < 0) {
		if (errno == EAGAIN) return SXMM_ST_WATCHER_SUCCESS;
		perror("read");
		return SXMM_ST_WATCHER_ERROR;
	}

	int changed = 0;
	
	for (ssize_t i = 0; i < len;) {
		
		struct inotify_event *event = (struct inotify_event *) &buffer[i];

		if (event -> mask & (IN_MODIFY | IN_CLOSE_WRITE))
			changed = 1;

		i += EVENT_SIZE + event -> len;
	}

	return changed ? SXMM_ST_WATCHER_CHANGE : SXMM_ST_WATCHER_NO_CHANGES;
}